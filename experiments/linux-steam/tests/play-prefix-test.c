/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Host only. Pass a fresh private directory with an extracted prefix/
 * and a self-owned x64 test PE named fixture.exe. No Steam client or
 * game data is used. The fixture receipt is local control input only. */
#include "GameFilePolicy.h"
#include "LaunchProtocol.h"
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#define TITLE IDECK_LAUNCH_ROOT "Test Title"
#define EXE TITLE "/fixture.exe"
#define RELATIVE "steamapps/common/Test Title/fixture.exe"
#define PREFIX "steamapps/compatdata/480/pfx"
static const struct ideck_launch_request request = {
    .magic=IDECK_LAUNCH_MAGIC, .version=IDECK_LAUNCH_VERSION, .appid=480,
    .verb=1, .argc=1, .install=TITLE, .executable=EXE, .working=TITLE,
    .arguments=EXE, .argument_bytes=sizeof EXE,
    .compatdata="/mnt/ideck/SteamLibrary/steamapps/compatdata/480",
};
static uint64_t capture(int prefix_status) {
    struct ideck_game_file_observation state={0};
    ideck_game_file_policy_inspect_with_receipt(&request,true,&state);
    assert(state.status==0 && state.compat_prefix_status==prefix_status);
    assert(state.pending_shared_sequence && state.machine==0x8664);
    assert(!ideck_game_file_policy_bind_sdk_waiter(state.pending_shared_sequence));
    return state.pending_shared_sequence;
}
static void note(uint64_t seq,unsigned stage) {
    struct ideck_play_sdk_receipt r={IDECK_PLAY_SDK_MAGIC,480,stage,0};
    ideck_game_file_policy_note_sdk(seq,&r);
}
static int prepare(uint64_t seq, int *out) {
    return ideck_game_file_policy_prepare_prefix(seq,480,AT_FDCWD,"prefix",out);
}
static void discard(uint64_t seq) {
    ideck_game_file_policy_retire_sdk_waiter(seq);
    assert(!ideck_game_file_policy_discard(seq));
}

int main(int argc,char **argv) {
    assert(argc==2 && !chdir(argv[1]));
    assert(!mkdir("steamapps",0700) && !mkdir("steamapps/common",0700));
    assert(!mkdir("steamapps/common/Test Title",0700));
    assert(!mkdir("steamapps/compatdata",0700) && !mkdir("steamapps/compatdata/480",0700));
    assert(!rename("fixture.exe",RELATIVE));
    int lib=open(".",O_RDONLY|O_DIRECTORY), out=-1;
    assert(lib>=0 && !ideck_game_file_policy_start_shared(lib,lib));
    uint64_t seq=capture(-ENOENT);
    assert(prepare(seq+1,&out)==-ESTALE && prepare(seq,&out)==-EAGAIN);
    note(seq,IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED);
    assert(prepare(seq,&out)==-EACCES && out==-1);
    discard(seq);
    seq=capture(-ENOENT);
    note(seq,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
    assert(ideck_game_file_policy_prepare_prefix(seq,481,AT_FDCWD,"prefix",&out)==-EINVAL);
    ideck_game_file_policy_retire_sdk_waiter(seq);
    assert(prepare(seq,&out)==-ECANCELED && !ideck_game_file_policy_discard(seq));
    seq=capture(-ENOENT);
    note(seq,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
    assert(!mkdir(PREFIX,0700));
    assert(prepare(seq,&out)==-EEXIST && out==-1);
    assert(!rename(PREFIX,"concurrent"));
    assert(!rename(RELATIVE,"saved.exe"));
    assert(prepare(seq,&out)!=0 && out==-1);
    assert(!rename("saved.exe",RELATIVE));
    discard(seq);
    seq=capture(-ENOENT);
    note(seq,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
    assert(!prepare(seq,&out) && out>=0);
    struct stat captured,actual,linked;
    assert(!fstat(out,&captured) && !stat(RELATIVE,&actual));
    assert(!fstatat(out,"drive_c/SteamLibrary/steamapps/common/Test Title/fixture.exe",&linked,0));
    assert(actual.st_ino==linked.st_ino && actual.st_dev==linked.st_dev);
    assert(!close(out)); out=-1;
    assert(!ideck_game_file_policy_revalidate_pending_shared(seq));
    discard(seq);
    seq=capture(0);
    note(seq,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
    assert(!prepare(seq,&out) && !fstat(out,&actual));
    assert(captured.st_ino==actual.st_ino && captured.st_dev==actual.st_dev);
    assert(!close(out)); out=-1;
    assert(!rename(PREFIX,"original") && !mkdir(PREFIX,0700));
    assert(prepare(seq,&out)==-ESTALE && out==-1);
    discard(seq);
    close(lib);
    puts("PASS shared Play prefix publication, reuse, identity, negative and retirement controls");
}
