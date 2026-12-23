/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "NativeKernelLog.h"
#include <pthread.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/resource.h>
#include <stdatomic.h>
#include <stdint.h>
#if IDECK_LAB_NATIVE_JIT
#include "LabNativeJIT.h"
#endif
#if IDECK_LAB_RETAINED_FRONTEND
#include "RetainedFrontend.h"
#endif
#if IDECK_LAB_LAZY_STACK
extern _Atomic uint64_t ideck_stack_map_requests, ideck_stack_map_reserved;
extern _Atomic uint64_t ideck_stack_map_no_hole, ideck_stack_map_metadata_failures;
#endif
#if IDECK_LAB_MAP_PTE_PREFLIGHT
extern _Atomic uint64_t ideck_map_pte_allocation_failures;
#endif
#if IDECK_LAB_FIBER_HASH_GUARD
extern _Atomic uint64_t ideck_fiber_hash_growth_failures;
#endif
#if IDECK_LAB_RFB_CHECKED_SNAPSHOT
#include "CheckedFrameSnapshot.h"
#endif
#if IDECK_LAB_SHARED_FILE_RESERVE
#include "SharedFileReserve.h"
#endif
#if IDECK_LAB_COW_BROKER
#include "CowBackingBroker.h"
#endif
#if IDECK_LAB_GAME_FILE_POLICY
#include "GameFilePolicy.h"
#endif
#if IDECK_LAB_FRAME_SNAPSHOT_POOL
#include "FrameSnapshotPool.h"
#endif
#if IDECK_LAB_MADVISE_STATS
#include "MadviseStats.h"
#endif
#if IDECK_LAB_NATIVE_LOG
/* Exact pinned public diagnostic globals. Independent atomic observations,
 * not coherent VM ownership, physical accounting or permission for handoff. */
extern _Atomic long anon_page_count;
extern _Atomic uint64_t asbestos_stat_instances,asbestos_stat_blocks,asbestos_stat_code_words;
extern _Atomic uint64_t asbestos_stat_idle_flushes,asbestos_stat_cap_flushes,asbestos_stat_pressure_flushes;
#endif
#ifdef __APPLE__
#include <TargetConditionals.h>
#include <mach/mach.h>
#include <mach/task_info.h>
#if TARGET_OS_IPHONE
#include <os/proc.h>
#endif
#endif
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static int attempted,fd=-1,saturated,capacity_reached;
static size_t bytes;
static char filename[96];
static char healthname[120];
static int health_directory=-1,health_written;
static pid_t owner_pid;
static uint64_t health_sequence;
#if IDECK_LAB_CLI_INPUT
static uint64_t navigation_sequence;
static unsigned navigation_action=9; /* Historical initial value; sequence==0 means no dispatch. */
int ideck_native_note_navigation(unsigned action){
    if(action>9&&action!=11)return -EINVAL;
    pthread_mutex_lock(&lock);
    int error=health_directory<0?-ENODEV:owner_pid!=getpid()?-EXDEV:
        navigation_sequence==UINT64_MAX?-EOVERFLOW:0;
    if(!error){navigation_action=action;navigation_sequence++;}
    pthread_mutex_unlock(&lock);return error;
}
#endif
static int write_all(const char *body,size_t length){
    size_t offset=0;
    while(offset<length){ssize_t n=write(fd,body+offset,length-offset);
        if(n<0&&errno==EINTR)continue;
        if(n<=0)return -EIO;
        offset+=(size_t)n;bytes+=(size_t)n;
    }
    return 0;
}
int ideck_native_log_start(const char *directory){
    if(!directory||directory[0]!='/')return -EINVAL;
    pthread_mutex_lock(&lock);
    if(attempted){pthread_mutex_unlock(&lock);return -EBUSY;}
    attempted=1;int error=0;
    int dir=open(directory,O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
    if(dir<0){error=-errno;goto done;}
    struct stat st;
    if(fstat(dir,&st)||!S_ISDIR(st.st_mode)||st.st_uid!=geteuid()||(st.st_mode&0077)){
        error=-EPERM;close(dir);goto done;
    }
    struct timespec now;
    if(clock_gettime(CLOCK_MONOTONIC,&now)){error=-errno;close(dir);goto done;}
    int length=snprintf(filename,sizeof filename,"kernel-%ld-%lld-%ld.log",(long)getpid(),(long long)now.tv_sec,now.tv_nsec);
    if(length<0||(size_t)length>=sizeof filename){error=-ENAMETOOLONG;close(dir);goto done;}
    fd=openat(dir,filename,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600);error=fd<0?-errno:0;
    if(!error){const char header[]="IDECK_NATIVE_KERNEL_LOG_V1 private native kernel diagnostics; input tracing disabled\n";error=write_all(header,sizeof header-1);}
    if(!error){health_directory=dir;owner_pid=getpid();snprintf(healthname,sizeof healthname,"health-%s.json",filename);}
    else close(dir);
done:
    if(error&&fd>=0){close(fd);fd=-1;}
    if(error)filename[0]=0;
    pthread_mutex_unlock(&lock);return error;
}
const char *ideck_native_log_name(void){pthread_mutex_lock(&lock);const char *name=filename[0]?filename:NULL;pthread_mutex_unlock(&lock);return name;}
const char *ideck_native_health_name(void){pthread_mutex_lock(&lock);const char *name=healthname[0]?healthname:NULL;pthread_mutex_unlock(&lock);return name;}
size_t ideck_native_log_bytes(void){pthread_mutex_lock(&lock);size_t n=bytes;pthread_mutex_unlock(&lock);return n;}
int ideck_native_health(unsigned build,const char *stage,int guests,int workers){
    static const char *stages[]={"idle","mount-root","init-task","runtime-directories","device-filesystem","child-task","elf-load","guest-running","guest-exited"};
    unsigned phase=0;for(;phase<9;phase++)if(stage&&!strcmp(stage,stages[phase]))break;
    if(!build||build>999999||phase==9||(guests<0&&guests!=-95&&guests!=-1)||(workers<0&&workers!=-95&&workers!=-1))return -EINVAL;
    pthread_mutex_lock(&lock);int error=0;
    if(health_directory<0){error=-ENODEV;goto done;}
    if(owner_pid!=getpid()){error=-EXDEV;goto done;}
    struct stat previous;
    if(fstatat(health_directory,healthname,&previous,AT_SYMLINK_NOFOLLOW)==0){
        if(!health_written||!S_ISREG(previous.st_mode)||previous.st_uid!=geteuid()||(previous.st_mode&0077)){error=-EPERM;goto done;}
    }else if(errno!=ENOENT){error=-errno;goto done;}
    struct timespec now;if(clock_gettime(CLOCK_MONOTONIC,&now)){error=-errno;goto done;}
    unsigned long long mono=(unsigned long long)now.tv_sec*1000+(unsigned long long)now.tv_nsec/1000000;
    uint64_t footprint=0;int valid=0;struct rusage cpu={0};int cpu_valid=getrusage(RUSAGE_SELF,&cpu)==0;
#ifdef __APPLE__
    task_vm_info_data_t info={0};mach_msg_type_number_t count=TASK_VM_INFO_COUNT;
    valid=task_info(mach_task_self(),TASK_VM_INFO,(task_info_t)&info,&count)==KERN_SUCCESS&&count>=TASK_VM_INFO_REV1_COUNT;
    if(valid)footprint=info.phys_footprint;
#endif
#if IDECK_LAB_SHARED_FILE_RESERVE || IDECK_LAB_LAZY_STACK
    char body[4096],temporary[160];
#elif IDECK_LAB_COW_BROKER
    char body[3072],temporary[160];
#else
    char body[1792],temporary[160];
#endif
    uint64_t sequence=++health_sequence;
    int length=snprintf(body,sizeof body,"{\"schema\":1,\"pid\":%ld,\"build\":%u,\"native_log\":\"%s\",\"sequence\":%llu,\"mono_ms\":%llu,\"phase\":%u,\"initial_call_returned\":%s,\"tracked_guest_entries\":%d,\"tracked_linux_workers\":%d,\"footprint_valid\":%d,\"footprint_bytes\":%llu,\"cpu_valid\":%d,\"cpu_user_us\":%llu,\"cpu_system_us\":%llu,\"append_log_capped\":%s,\"append_log_stopped\":%s}\n",
        (long)owner_pid,build,filename,(unsigned long long)sequence,mono,phase,phase==8?"true":"false",guests,workers,valid,(unsigned long long)footprint,cpu_valid,
        cpu_valid?(unsigned long long)cpu.ru_utime.tv_sec*1000000+cpu.ru_utime.tv_usec:0,
        cpu_valid?(unsigned long long)cpu.ru_stime.tv_sec*1000000+cpu.ru_stime.tv_usec:0,capacity_reached?"true":"false",saturated?"true":"false");
#if IDECK_LAB_RETAINED_FRONTEND
    if (length > 1 && (size_t)length < sizeof body) {
        // The original Linux adapter's stage stops changing after its first
        // call. The retained owner still reports later waves and teardown.
        // Its snapshot takes only the state lock and never writes a log.
        struct ideck_frontend_result frontend = {.phase = -1};
        int query = ideck_retained_frontend_snapshot(&frontend);
        if (query) frontend = (struct ideck_frontend_result){.phase = -1};
        char wait_status[24] = "null";
        if (!query && frontend.wave && !frontend.error &&
            frontend.phase == IDECK_FRONTEND_DORMANT && frontend.guest_status >= 0)
            snprintf(wait_status, sizeof wait_status, "%d", frontend.guest_status);
        size_t used = (size_t)length - 2;
        int added = snprintf(body + used, sizeof body - used,
            ",\"retained_frontend\":{\"query_status\":%d,\"wave\":%u,\"phase\":%d,"
            "\"error\":%d,\"reaped\":%u,\"guest_wait_status\":%s}}\n",
            query, frontend.wave, frontend.phase, frontend.error, frontend.reaped, wait_status);
        length = added < 0 || (size_t)added >= sizeof body - used ? -1 : (int)used + added;
    }
#endif
#if IDECK_LAB_GAME_FILE_POLICY
    // Fixed categorical fields only. Never emit guest arguments, paths,
    // environment, account payloads or any claim that Wine/game ran.
    if(length>1&&(size_t)length<sizeof body){
        struct ideck_game_file_observation observed={0};
        int policy=ideck_game_file_policy_observation(&observed);
        size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"file_policy\":{\"query_status\":%d,\"submitted\":%llu,\"completed_sequence\":%llu,\"pending_shared_sequence\":%llu,\"appid\":%u,\"status\":%d,\"library\":%d,\"machine\":%u,\"compat_prefix_status\":%d,\"diagnostic_only\":true,\"game_launched\":false},\"play_sdk\":{\"sequence\":%llu,\"appid\":%u,\"stage\":%u,\"init_result\":%d}}\n",
            policy,(unsigned long long)observed.submitted,(unsigned long long)observed.completed_sequence,
            (unsigned long long)observed.pending_shared_sequence,observed.appid,observed.status,
            observed.library,observed.machine,observed.compat_prefix_status,(unsigned long long)observed.sdk_sequence,
            observed.sdk_appid,observed.sdk_stage,observed.sdk_init_result);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_CLI_INPUT
    if(length>1&&(size_t)length<sizeof body){
        size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"cli_navigation\":{\"sequence\":%llu,\"last_action\":%u,\"dispatch_only\":true,\"physical_touch_test\":false}}\n",
            (unsigned long long)navigation_sequence,navigation_action);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_COW_BROKER
    if(length>1&&(size_t)length<sizeof body){
        struct ideck_cow_broker_stats s;ideck_cow_broker_read_stats(&s);
        size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"cow_broker\":{\"alloc\":%llu,\"release\":%llu,\"map_attempts\":%llu,\"map_failures\":%llu,\"unmaps\":%llu,\"live_slots\":%llu,\"live_chunks\":%llu,\"logical_bytes\":%llu,\"reserved_native_bytes\":%llu,\"ownership_errors\":%llu,\"unmap_failures\":%llu,\"overlap_rejections\":%llu,\"capacity_refusals\":%llu,\"advice_calls\":%llu,\"advice_failures\":%llu,\"physical_reclaim_measured\":false}}\n",
            (unsigned long long)s.allocation_calls,(unsigned long long)s.release_calls,
            (unsigned long long)s.map_attempts,(unsigned long long)s.map_failures,(unsigned long long)s.unmap_calls,
            (unsigned long long)s.live_slots,(unsigned long long)s.live_chunks,(unsigned long long)s.live_guest_bytes,
            (unsigned long long)s.reserved_native_bytes,(unsigned long long)s.ownership_errors,
            (unsigned long long)s.native_unmap_failures,(unsigned long long)s.overlap_rejections,
            (unsigned long long)s.capacity_refusals,(unsigned long long)s.advice_calls,(unsigned long long)s.advice_failures);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_RFB_CHECKED_SNAPSHOT
    if(length>1&&(size_t)length<sizeof body){
        struct ideck_frame_snapshot_stats s;ideck_frame_snapshot_stats_read(&s);size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"frame_snapshot\":{\"calls\":%llu,\"failures\":%llu,\"live_frames\":%llu,\"live_bytes\":%llu,\"peak_live_bytes\":%llu,\"releases\":%llu}}\n",(unsigned long long)s.calls,(unsigned long long)s.failures,(unsigned long long)s.live_frames,(unsigned long long)s.live_bytes,(unsigned long long)s.peak_live_bytes,(unsigned long long)s.releases);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_FRAME_SNAPSHOT_POOL
    if(length>1&&(size_t)length<sizeof body){
        struct ideck_frame_pool_stats s;ideck_frame_pool_stats_read(&s);size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"frame_pool\":{\"preparations\":%llu,\"allocation_failures\":%llu,\"native_buffers\":%llu,\"native_bytes\":%llu,\"calls\":%llu,\"invalid\":%llu,\"exhausted\":%llu,\"live_slots\":%llu,\"peak_slots\":%llu,\"releases\":%llu}}\n",(unsigned long long)s.preparations,(unsigned long long)s.allocation_failures,(unsigned long long)s.native_buffers,(unsigned long long)s.native_bytes,(unsigned long long)s.calls,(unsigned long long)s.invalid,(unsigned long long)s.exhausted,(unsigned long long)s.live_slots,(unsigned long long)s.peak_slots,(unsigned long long)s.releases);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_FIBER_HASH_GUARD
    if(length>1&&(size_t)length<sizeof body){
        size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"fiber_hash_growth_failures\":%llu}\n",(unsigned long long)atomic_load_explicit(&ideck_fiber_hash_growth_failures,memory_order_relaxed));
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_MAP_PTE_PREFLIGHT
    if(length>1&&(size_t)length<sizeof body){
        size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"map_pte_allocation_failures\":%llu}\n",(unsigned long long)atomic_load_explicit(&ideck_map_pte_allocation_failures,memory_order_relaxed));
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_NATIVE_JIT
    if(length>1&&(size_t)length<sizeof body){
        struct ideck_lab_native_jit_stats s;ideck_lab_native_jit_read(&s);
        size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"native_jit\":{\"compiled\":true,\"activation_status\":%d,\"blocks\":%llu,\"segments\":%llu,\"code_bytes\":%llu,\"TXM_requested\":false}}\n",s.activation_status,(unsigned long long)s.blocks,(unsigned long long)s.segments,(unsigned long long)s.code_bytes);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_SHARED_FILE_RESERVE
    if(length>1&&(size_t)length<sizeof body){
        struct ideck_file_reserve_stats s={0};
        int query=ideck_file_reserve_snapshot(&s);size_t used=(size_t)length-2;
        int added=snprintf(body+used,sizeof body-used,",\"shared_file_reserve\":{\"query_status\":%d,\"state\":%u,\"capacity_bytes\":%u,\"native_page_bytes\":%zu,\"live\":%u,\"live_bytes\":%zu,\"peak_bytes\":%zu,\"attempts\":%llu,\"mapped\":%llu,\"released\":%llu,\"capacity_refusals\":%llu,\"map_failures\":%llu,\"release_failures\":%llu,\"invalid_releases\":%llu,\"quarantined_pages\":%u}}\n",
            query,s.state,IDECK_FILE_RESERVE_BYTES,s.page_bytes,s.live,s.live_bytes,s.peak_bytes,
            (unsigned long long)s.attempts,(unsigned long long)s.mapped,(unsigned long long)s.released,
            (unsigned long long)s.capacity_refusals,(unsigned long long)s.map_failures,
            (unsigned long long)s.release_failures,(unsigned long long)s.invalid_releases,s.quarantined);
        length=added<0||(size_t)added>=sizeof body-used?-1:(int)used+added;
    }
#endif
#if IDECK_LAB_LAZY_STACK
    if (length > 1 && (size_t)length < sizeof body) {
        size_t used = (size_t)length - 2;
        int added = snprintf(body + used, sizeof body - used,
            ",\"lazy_stack\":{\"requests\":%llu,\"reserved\":%llu,\"no_hole\":%llu,\"metadata_failures\":%llu}}\n",
            (unsigned long long)atomic_load_explicit(&ideck_stack_map_requests, memory_order_relaxed),
            (unsigned long long)atomic_load_explicit(&ideck_stack_map_reserved, memory_order_relaxed),
            (unsigned long long)atomic_load_explicit(&ideck_stack_map_no_hole, memory_order_relaxed),
            (unsigned long long)atomic_load_explicit(&ideck_stack_map_metadata_failures, memory_order_relaxed));
        length = added < 0 || (size_t)added >= sizeof body - used ? -1 : (int)used + added;
    }
#endif
    int n=snprintf(temporary,sizeof temporary,".%s-%llu.tmp",healthname,(unsigned long long)sequence);
    if(length<0||(size_t)length>=sizeof body||n<0||(size_t)n>=sizeof temporary){error=-EOVERFLOW;goto done;}
    int output=openat(health_directory,temporary,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600);
    if(output<0){error=-errno;goto done;}
    size_t offset=0;
    while(offset<(size_t)length){ssize_t wrote=write(output,body+offset,(size_t)length-offset);if(wrote<0&&errno==EINTR)continue;if(wrote<=0){error=wrote<0?-errno:-EIO;break;}offset+=(size_t)wrote;}
    if(close(output)&&!error)error=-errno;
    if(!error&&renameat(health_directory,temporary,health_directory,healthname))error=-errno;
    if(error)unlinkat(health_directory,temporary,0);else health_written=1;
done:
    pthread_mutex_unlock(&lock);return error;
}
void ideck_native_log_line(const char *line){
    if(!line)return;
    pthread_mutex_lock(&lock);
    if(fd<0||saturated){pthread_mutex_unlock(&lock);return;}
    size_t size=strnlen(line,4097);
    if(size>4096){line="native_line_omitted oversized";size=strlen(line);}
    /* This sink receives kernel messages, not Steam stdout or input callbacks.
     * Omit suspect authentication/argv diagnostics wholesale; raw artifacts
     * still remain private, never suitable for public log attachment. */
    const char *sensitive[]={"password","passwd","token","secret","ticket","cookie","credential","authorization","bearer","login_key","steamid","argv"};
    for(unsigned i=0;i<sizeof sensitive/sizeof sensitive[0];i++)if(strcasestr(line,sensitive[i])){
        line="native_line_omitted sensitive";size=strlen(line);break;
    }
    const char capped[]="native_log_capacity_reached\n";
    if(bytes>IDECK_NATIVE_LOG_LIMIT||size+1+sizeof capped-1>IDECK_NATIVE_LOG_LIMIT-bytes){
        capacity_reached=1;
        if(bytes+sizeof capped-1<=IDECK_NATIVE_LOG_LIMIT)write_all(capped,sizeof capped-1);
        saturated=1;
    }else if(write_all(line,size)||write_all("\n",1)){saturated=1;}
    pthread_mutex_unlock(&lock);
}
void ideck_native_log_resources(void){
    pthread_mutex_lock(&lock);int active=fd>=0&&!saturated;pthread_mutex_unlock(&lock);
    if(!active)return;
#ifdef __APPLE__
    struct timespec now;if(clock_gettime(CLOCK_MONOTONIC,&now))return;
    task_vm_info_data_t info={0};mach_msg_type_number_t count=TASK_VM_INFO_COUNT;
    kern_return_t result=task_info(mach_task_self(),TASK_VM_INFO,(task_info_t)&info,&count);
    int valid=result==KERN_SUCCESS&&count>=TASK_VM_INFO_REV1_COUNT;
    size_t available=0;int available_known=0;
#if TARGET_OS_IPHONE
    available=os_proc_available_memory();available_known=1;
#endif
    struct rusage usage={0};int cpu_valid=getrusage(RUSAGE_SELF,&usage)==0;
    uint64_t user_us=cpu_valid?(uint64_t)usage.ru_utime.tv_sec*1000000+usage.ru_utime.tv_usec:0;
    uint64_t system_us=cpu_valid?(uint64_t)usage.ru_stime.tv_sec*1000000+usage.ru_stime.tv_usec:0;
    char row[512];snprintf(row,sizeof row,
        "NATIVE_RESOURCE mono_ms=%llu query_status=%d valid=%d footprint_bytes=%llu resident_bytes=%llu virtual_bytes=%llu available_known=%d available_bytes=%llu cpu_valid=%d cpu_user_us=%llu cpu_system_us=%llu",
        (unsigned long long)now.tv_sec*1000+(unsigned long long)now.tv_nsec/1000000,result,valid,
        valid?(unsigned long long)info.phys_footprint:0,valid?(unsigned long long)info.resident_size:0,
        valid?(unsigned long long)info.virtual_size:0,available_known,(unsigned long long)available,cpu_valid,
        (unsigned long long)user_us,(unsigned long long)system_us);
    ideck_native_log_line(row);
    // Public self-task accounting only. Region count distinguishes mapping
    // pressure from resident/compressed-memory growth; no VM contents sampled.
    snprintf(row,sizeof row,
        "NATIVE_VM_CLASSES valid=%d region_count=%u internal_bytes=%llu external_bytes=%llu reusable_bytes=%llu compressed_bytes=%llu",
        valid,valid?(unsigned)info.region_count:0,
        valid?(unsigned long long)info.internal:0,valid?(unsigned long long)info.external:0,
        valid?(unsigned long long)info.reusable:0,valid?(unsigned long long)info.compressed:0);
    ideck_native_log_line(row);
#if IDECK_LAB_NATIVE_LOG
    snprintf(row,sizeof row,
        "LINUX_MEMORY_CLASSES mono_ms=%llu anonymous_guest_pages=%ld translation_tables=%llu translated_blocks=%llu code_words_bytes=%llu idle_flushes=%llu cap_flushes=%llu pressure_flushes=%llu",
        (unsigned long long)now.tv_sec*1000+(unsigned long long)now.tv_nsec/1000000,
        atomic_load_explicit(&anon_page_count,memory_order_relaxed),
        (unsigned long long)atomic_load_explicit(&asbestos_stat_instances,memory_order_relaxed),
        (unsigned long long)atomic_load_explicit(&asbestos_stat_blocks,memory_order_relaxed),
        (unsigned long long)atomic_load_explicit(&asbestos_stat_code_words,memory_order_relaxed)*sizeof(unsigned long),
        (unsigned long long)atomic_load_explicit(&asbestos_stat_idle_flushes,memory_order_relaxed),
        (unsigned long long)atomic_load_explicit(&asbestos_stat_cap_flushes,memory_order_relaxed),
        (unsigned long long)atomic_load_explicit(&asbestos_stat_pressure_flushes,memory_order_relaxed));
    ideck_native_log_line(row);
#endif
#if IDECK_LAB_MADVISE_STATS
    struct ideck_madvise_stats advice={0};ideck_madvise_stats_read(&advice);
    snprintf(row,sizeof row,"LINUX_MADVISE_REQUESTS calls=%llu dontneed_calls=%llu dontneed_requested_bytes=%llu free_calls=%llu free_requested_bytes=%llu",
        (unsigned long long)advice.calls,(unsigned long long)advice.dontneed_calls,(unsigned long long)advice.dontneed_requested_bytes,
        (unsigned long long)advice.free_calls,(unsigned long long)advice.free_requested_bytes);
    ideck_native_log_line(row);
#endif
#if IDECK_LAB_PRIVATE_DISCARD
    extern uint64_t ideck_private_discard_count(void),ideck_private_discard_replaced_bytes(void);
    snprintf(row,sizeof row,"LINUX_PRIVATE_DISCARD replaced_calls=%llu replaced_guest_bytes=%llu",
        (unsigned long long)ideck_private_discard_count(),(unsigned long long)ideck_private_discard_replaced_bytes());
    ideck_native_log_line(row);
#endif
#if IDECK_LAB_COW_BROKER
    struct ideck_cow_broker_stats broker;ideck_cow_broker_read_stats(&broker);
    snprintf(row,sizeof row,"LINUX_COW_BROKER alloc=%llu release=%llu native_map_attempts=%llu native_map_failures=%llu live_slots=%llu live_chunks=%llu logical_bytes=%llu reserved_native_bytes=%llu advice_calls=%llu advice_failures=%llu ownership_errors=%llu overlap_rejections=%llu capacity_refusals=%llu",
        (unsigned long long)broker.allocation_calls,(unsigned long long)broker.release_calls,
        (unsigned long long)broker.map_attempts,(unsigned long long)broker.map_failures,
        (unsigned long long)broker.live_slots,(unsigned long long)broker.live_chunks,
        (unsigned long long)broker.live_guest_bytes,(unsigned long long)broker.reserved_native_bytes,
        (unsigned long long)broker.advice_calls,(unsigned long long)broker.advice_failures,
        (unsigned long long)broker.ownership_errors,(unsigned long long)broker.overlap_rejections,
        (unsigned long long)broker.capacity_refusals);
    ideck_native_log_line(row);
#endif
#else
    ideck_native_log_line("NATIVE_RESOURCE query_status=unsupported valid=0 available_known=0");
#endif
}
