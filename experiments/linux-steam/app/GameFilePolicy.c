/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "GameFilePolicy.h"
#include "GameFiles.h"
#include "LaunchProtocol.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <string.h>
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static int root=-1,shared=-1;
static pid_t native_owner;
static struct ideck_game_file_observation last={.status=-EAGAIN,.library=-1,.compat_prefix_status=-EAGAIN};
static struct ideck_play_sdk_receipt last_sdk;
static uint64_t last_sdk_sequence;
static struct ideck_launch_request pending;
static uint64_t pending_sequence;
static int pending_library=-1;
static enum {
    SDK_WAITER_UNBOUND,
    SDK_WAITER_AWAITING_RECEIPT,
    SDK_WAITER_REPORTED,
    SDK_WAITER_RETIRED,
} pending_sdk_waiter;
static struct ideck_play_sdk_receipt pending_sdk_receipt;
#if IDECK_LAB_PLAY_PREFIX
#include "TitlePrefixBinding.h"
static struct ideck_game_files *pending_files;
static int pending_prefix_status;
#endif
static int pending_compat_prefix=-1;
#if IDECK_LAB_CAPTURE_LAUNCH
static uint64_t capture_reservation;
#endif
static int copy_directory(int descriptor) {
    int copy=fcntl(descriptor,F_DUPFD_CLOEXEC,3);if(copy<0)return -errno;
    struct stat st;if(fstat(copy,&st)){int e=-errno;close(copy);return e;}
    if(!S_ISDIR(st.st_mode)||st.st_uid!=geteuid()){close(copy);return -EPERM;}
    return copy;
}
int ideck_game_file_policy_start_shared(int descriptor,int shared_descriptor) {
    pthread_mutex_lock(&lock);int result=0;
    if(root>=0){result=-EBUSY;goto done;}
    int copy=copy_directory(descriptor);if(copy<0){result=copy;goto done;}
    int shared_copy=-1;
    if(shared_descriptor>=0){shared_copy=copy_directory(shared_descriptor);if(shared_copy<0){close(copy);result=shared_copy;goto done;}}
    root=copy;shared=shared_copy;native_owner=getpid();
done:
    pthread_mutex_unlock(&lock);return result;
}
int ideck_game_file_policy_start(int descriptor) {return ideck_game_file_policy_start_shared(descriptor,-1);}
void ideck_game_file_policy_inspect_with_receipt(const struct ideck_launch_request *request,
                                               bool shared_capture_only,
                                               struct ideck_game_file_observation *receipt) {
#if !IDECK_LAB_CAPTURE_LAUNCH
    (void)shared_capture_only;
#endif
    if(!request){
        if(receipt)*receipt=(struct ideck_game_file_observation){.status=-EINVAL,.library=-1,.compat_prefix_status=-EAGAIN};
        return;
    }
    struct ideck_launch_request owned=*request;
    pthread_mutex_lock(&lock);uint64_t sequence=++last.submitted;int descriptor=-1,shared_descriptor=-1;
    int error=root<0?-ENODEV:native_owner!=getpid()?-EXDEV:0;
#if IDECK_LAB_CAPTURE_LAUNCH
    if(!error){
        if(pending_sequence||capture_reservation)error=-EBUSY;
        else capture_reservation=sequence;
    }
#endif
    if(!error){descriptor=fcntl(root,F_DUPFD_CLOEXEC,3);if(descriptor<0)error=-errno;}
    if(!error&&shared>=0){shared_descriptor=fcntl(shared,F_DUPFD_CLOEXEC,3);if(shared_descriptor<0)error=-errno;}
    pthread_mutex_unlock(&lock);
    struct ideck_game_files *files=NULL;
    if(!error)error=ideck_game_files_from_roots(descriptor,shared_descriptor,&owned,sizeof owned,&files);
    struct ideck_game_file_observation observation={.completed_sequence=sequence,.appid=owned.appid,
        .status=error,.library=-1,.compat_prefix_status=-EAGAIN};
    int prefix=-1;
    if(!error){
        observation.machine=ideck_game_files_machine(files);
        observation.library=(int)ideck_game_files_library(files);
        prefix=ideck_game_files_open_compat_prefix(descriptor,shared_descriptor,&owned);
        observation.compat_prefix_status=prefix<0?prefix:0;
    }
    if(descriptor>=0)close(descriptor);if(shared_descriptor>=0)close(shared_descriptor);
    pthread_mutex_lock(&lock);
#if IDECK_LAB_CAPTURE_LAUNCH
    if(capture_reservation==sequence){
        capture_reservation=0;
        if(!error && (!shared_capture_only ||
                    (shared_descriptor>=0 && observation.library==IDECK_LIBRARY_SHARED))){
            pending=owned;
            pending_sequence=sequence;
            pending_library=observation.library;
#if IDECK_LAB_PLAY_PREFIX
            if (pending_library == IDECK_LIBRARY_SHARED) {
                pending_files = files;
                pending_prefix_status = observation.compat_prefix_status;
                files = NULL;
            }
#endif
            if(pending_library==IDECK_LIBRARY_SHARED&&prefix>=0){
                pending_compat_prefix=prefix;
                prefix=-1;
            }
        }
    }
#endif
    if(receipt){
        *receipt=observation;
        receipt->submitted=sequence;
        if(pending_sequence==sequence&&pending_library==IDECK_LIBRARY_SHARED)
            receipt->pending_shared_sequence=sequence;
    }
    if(sequence>last.completed_sequence){observation.submitted=last.submitted;last=observation;}
    pthread_mutex_unlock(&lock);
    ideck_game_files_close(files);
    if(prefix>=0)close(prefix);
}
void ideck_game_file_policy_inspect(const struct ideck_launch_request *request) {
    ideck_game_file_policy_inspect_with_receipt(request,false,NULL);
}
/* Called only under the policy lock. */
static int check_shared_sequence(uint64_t sequence) {
    if (root < 0) return -ENODEV;
    if (native_owner != getpid()) return -EXDEV;
    if (pending_sequence != sequence) return -ESTALE;
    if (pending_library != IDECK_LIBRARY_SHARED) return -EXDEV;
    return 0;
}

int ideck_game_file_policy_bind_sdk_waiter(uint64_t sequence) {
    if (!sequence) return -EINVAL;
    pthread_mutex_lock(&lock);
    int result = check_shared_sequence(sequence);
    if (!result) {
        if (pending_sdk_waiter != SDK_WAITER_UNBOUND) result = -EALREADY;
        else pending_sdk_waiter = SDK_WAITER_AWAITING_RECEIPT;
    }
    pthread_mutex_unlock(&lock);
    return result;
}

int ideck_game_file_policy_read_sdk_waiter(uint64_t sequence, struct ideck_play_sdk_receipt *out) {
    if (!sequence || !out) return -EINVAL;
    pthread_mutex_lock(&lock);
    int result = check_shared_sequence(sequence);
    if (!result) {
        switch (pending_sdk_waiter) {
        case SDK_WAITER_UNBOUND: result = -ENODATA; break;
        case SDK_WAITER_AWAITING_RECEIPT: result = -EAGAIN; break;
        case SDK_WAITER_REPORTED: *out = pending_sdk_receipt; break;
        case SDK_WAITER_RETIRED: result = -ECANCELED; break;
        }
    }
    pthread_mutex_unlock(&lock);
    return result;
}

void ideck_game_file_policy_retire_sdk_waiter(uint64_t sequence) {
    if (!sequence) return;
    pthread_mutex_lock(&lock);
    if (!check_shared_sequence(sequence) && pending_sdk_waiter != SDK_WAITER_UNBOUND) {
        pending_sdk_waiter = SDK_WAITER_RETIRED;
        pending_sdk_receipt = (struct ideck_play_sdk_receipt){0};
    }
    pthread_mutex_unlock(&lock);
}

void ideck_game_file_policy_note_sdk(uint64_t sequence,const struct ideck_play_sdk_receipt *receipt) {
    if (!sequence || !receipt) return;
    pthread_mutex_lock(&lock);
    if (!check_shared_sequence(sequence) &&
        pending_sdk_waiter == SDK_WAITER_AWAITING_RECEIPT &&
        pending.appid == receipt->appid) {
        pending_sdk_receipt = *receipt;
        pending_sdk_waiter = SDK_WAITER_REPORTED;
    }
    if(root>=0&&native_owner==getpid()&&sequence>last_sdk_sequence&&sequence<=last.completed_sequence){
        last_sdk_sequence=sequence;
        last_sdk=*receipt;
    }
    pthread_mutex_unlock(&lock);
}
int ideck_game_file_policy_observation(struct ideck_game_file_observation *out) {
    if(!out)return -EINVAL;
    pthread_mutex_lock(&lock);
    *out=last;
    out->sdk_sequence=last_sdk_sequence;
    out->sdk_appid=last_sdk.appid;out->sdk_stage=last_sdk.stage;out->sdk_init_result=last_sdk.init_result;
    int result=root<0?-ENODEV:native_owner!=getpid()?-EXDEV:0;
    if(!result&&shared>=0&&pending_library==IDECK_LIBRARY_SHARED)
        out->pending_shared_sequence=pending_sequence;
    pthread_mutex_unlock(&lock);
    return result;
}
int ideck_game_file_policy_pending(struct ideck_launch_request *out,uint64_t *sequence) {
    if(!out||!sequence)return -EINVAL;
    pthread_mutex_lock(&lock);
    int result=root<0?-ENODEV:native_owner!=getpid()?-EXDEV:pending_sequence?0:-EAGAIN;
    if(!result){*out=pending;*sequence=pending_sequence;}
    pthread_mutex_unlock(&lock);return result;
}
int ideck_game_file_policy_revalidate_pending_shared(uint64_t sequence) {
    if(!sequence)return -EINVAL;
    struct ideck_launch_request request;
    int descriptor=-1,captured_prefix=-1;
    pthread_mutex_lock(&lock);
    int error=root<0?-ENODEV:native_owner!=getpid()?-EXDEV:sequence!=pending_sequence?-ESTALE:0;
    if(!error&&strncmp(pending.install,IDECK_LAUNCH_ROOT,sizeof IDECK_LAUNCH_ROOT-1))error=-EXDEV;
    if(!error&&shared<0)error=-ENODEV;
    if(!error){
        request=pending;
        descriptor=copy_directory(shared);
        if(descriptor<0)error=descriptor;
        else if(pending_compat_prefix>=0){
            captured_prefix=copy_directory(pending_compat_prefix);
            if(captured_prefix<0)error=captured_prefix;
        }
    }
    pthread_mutex_unlock(&lock);
    if(error){if(descriptor>=0)close(descriptor);return error;}
    struct ideck_game_files *files=NULL;
    error=ideck_game_files_from_roots(-1,descriptor,&request,sizeof request,&files);
    if(!error)error=ideck_game_files_unchanged(files);
    ideck_game_files_close(files);
    if(!error&&captured_prefix>=0){
        int observed=ideck_game_files_open_compat_prefix(-1,descriptor,&request);
        if(observed<0)error=observed;
        else {
            struct stat expected, actual;
            if(fstat(captured_prefix,&expected)||fstat(observed,&actual))error=-errno;
            else if(expected.st_dev!=actual.st_dev||expected.st_ino!=actual.st_ino)error=-ESTALE;
            close(observed);
        }
    }
    if(captured_prefix>=0)close(captured_prefix);
    close(descriptor);
    pthread_mutex_lock(&lock);
    if(!error&&sequence!=pending_sequence)error=-ESTALE;
    pthread_mutex_unlock(&lock);
    return error;
}
#if IDECK_LAB_PLAY_PREFIX
/* This call only handles pre-extracted local storage. Serialize the short
 * check and exclusive rename with receipt retirement and capture discard.
 * The embedding must separately exclude game, guest and sync writers. */
int ideck_game_file_policy_prepare_prefix(uint64_t sequence, uint32_t appid,
                                         int staging_parent, const char *staging_name,
                                         int *out_prefix) {
    if (!sequence || !appid || !out_prefix || *out_prefix != -1) return -EINVAL;
    pthread_mutex_lock(&lock);
    int status = check_shared_sequence(sequence);
    if (!status && (pending.appid != appid || pending.verb != 1 ||
                    !pending_files || ideck_game_files_machine(pending_files) != 0x8664))
        status = -EINVAL;
    if (!status && pending_sdk_waiter != SDK_WAITER_REPORTED)
        status = pending_sdk_waiter == SDK_WAITER_RETIRED ? -ECANCELED : -EAGAIN;
    if (!status && (pending_sdk_receipt.magic != IDECK_PLAY_SDK_MAGIC ||
                    pending_sdk_receipt.appid != appid || pending_sdk_receipt.init_result ||
                    pending_sdk_receipt.stage != IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED))
        status = -EACCES;
    if (!status && pending_compat_prefix < 0) {
        if (pending_prefix_status != -ENOENT) status = pending_prefix_status;
        else status = ideck_title_prefix_publish(staging_parent, staging_name, shared,
                                                  &pending, pending_files, &pending_compat_prefix);
    } else if (!status) {
        status = ideck_title_prefix_check(pending_compat_prefix, shared, &pending, pending_files);
    }
    if (!status) {
        int prefix = copy_directory(pending_compat_prefix);
        if (prefix < 0) status = prefix;
        else *out_prefix = prefix;
    }
    pthread_mutex_unlock(&lock);
    return status;
}
#endif
int ideck_game_file_policy_discard(uint64_t sequence) {
#if IDECK_LAB_PLAY_PREFIX
    struct ideck_game_files *files = NULL;
#endif
    int prefix=-1;
    pthread_mutex_lock(&lock);
    int result=native_owner!=getpid()?-EXDEV:!sequence||sequence!=pending_sequence?-ESTALE:0;
    if(!result){
        pending=(struct ideck_launch_request){0};
        pending_sequence=0;
        pending_library=-1;
#if IDECK_LAB_PLAY_PREFIX
        files = pending_files;
        pending_files = NULL;
        pending_prefix_status = 0;
#endif
        pending_sdk_waiter = SDK_WAITER_UNBOUND;
        pending_sdk_receipt = (struct ideck_play_sdk_receipt){0};
        prefix=pending_compat_prefix;
        pending_compat_prefix=-1;
    }
    pthread_mutex_unlock(&lock);
#if IDECK_LAB_PLAY_PREFIX
    ideck_game_files_close(files);
#endif
    if(prefix>=0)close(prefix);
    return result;
}
