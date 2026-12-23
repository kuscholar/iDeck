/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Disposable macOS host fixture. A local test receipt cannot start Wine. */
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/file.h>
#include <errno.h>
#include <sys/stat.h>
#include "GameFilePolicy.h"
#include "LaunchProtocol.h"
#include "LabOwnedTitlePath.h"
#define GAME IDECK_LAUNCH_ROOT "Ratatan"
#define EXE GAME "/game.exe"
#define PREFIX "steamapps/compatdata/2949320/pfx"
static int active,live;
int ideck_title_storage_active(void){return active;}
int ideck_air_live(void){return live;}
extern int ideck_title_client_bind(const char *, const char *);
extern int ideck_title_client_reopen(const char *,const char *,const char *);
#define ATTEMPT "12345678-1234-4567-89ab-0123456789ab"
extern int ideck_title_client_ready(const char *);
static struct ideck_launch_request request={
 .magic=IDECK_LAUNCH_MAGIC,.version=IDECK_LAUNCH_VERSION,.appid=2949320,.verb=1,.argc=1,
 .install=GAME,.working=GAME,.executable=EXE,.arguments=EXE,.argument_bytes=sizeof EXE,
 .compatdata="/mnt/ideck/SteamLibrary/steamapps/compatdata/2949320"
};
int main(int argc,char **argv){
 assert((argc==4 || argc==5) && !chdir(argv[1]));
 if(argc==5) {
    assert(argv[4][0]=='a');
    request.argc=2;
    memcpy(request.arguments+sizeof EXE,"extra",6);
    request.argument_bytes+=6;
 }
 struct ideck_owned_title_preparation prep;
 int existing=access(PREFIX,F_OK)==0;
 if (!existing) assert(!ideck_lab_owned_title_prepare(argv[1],argv[2],argv[3],&prep));
 int root=open(".",O_RDONLY|O_DIRECTORY);
 assert(root>=0 && !ideck_game_file_policy_start_shared(root,root));
 struct ideck_game_file_observation obs={0};
 ideck_game_file_policy_inspect_with_receipt(&request,true,&obs);
 assert(obs.machine==0x8664 && obs.pending_shared_sequence==1 && obs.compat_prefix_status==(existing ? 0 : -ENOENT));
 assert(!ideck_game_file_policy_bind_sdk_waiter(1));
 live=1;
 assert(ideck_title_client_bind(".",PREFIX)==-ECANCELED);
 active=1;
 if (argc==5) {
    assert(existing);
    struct ideck_play_sdk_receipt seen={IDECK_PLAY_SDK_MAGIC,2949320,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,0};
    ideck_game_file_policy_note_sdk(1,&seen);
    assert(ideck_title_client_reopen(PREFIX,argv[3],ATTEMPT)==-EINVAL);
    assert(!ideck_title_client_ready(PREFIX));
    puts("PASS extra argument refused before prefix use");
    return 0;
 }
 assert((existing ? ideck_title_client_reopen(PREFIX,argv[3],ATTEMPT) : ideck_title_client_bind(".",PREFIX))==-EAGAIN);
 struct ideck_play_sdk_receipt r={IDECK_PLAY_SDK_MAGIC,2949320,IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED,0};
 ideck_game_file_policy_note_sdk(1,&r);
 if (existing) {
    int other=open(PREFIX,O_RDONLY|O_DIRECTORY);
    assert(other>=0 && !flock(other,LOCK_EX|LOCK_NB));
    assert(ideck_title_client_reopen(PREFIX,argv[3],ATTEMPT)==-EWOULDBLOCK);
    close(other);
    assert(ideck_title_client_reopen(PREFIX,argv[3],NULL)==-EINVAL);
    assert(ideck_title_client_reopen(PREFIX,argv[3],"../old")==-EINVAL);
    assert(ideck_title_client_reopen(PREFIX,argv[3],"12345678/1234-4567-89ab-0123456789ab")==-EINVAL);
    int seen=!access(PREFIX "/drive_c/iDeckLab/" ATTEMPT "/client.exe",F_OK);
    assert(ideck_title_client_reopen(PREFIX,argv[3],ATTEMPT)==(seen ? -EEXIST : 0));
    assert(!access(PREFIX "/drive_c/iDeckLab/client175.exe",R_OK));
    assert(!access(PREFIX "/drive_c/iDeckLab/" ATTEMPT "/client.exe",R_OK));
    assert(ideck_title_client_ready(PREFIX)==!seen);
    close(root);
    puts(seen ? "PASS no overwrite" : "PASS reopen and lock");
    return 0;
 }
 int competing=open("staged",O_RDONLY|O_DIRECTORY);
 assert(competing>=0 && !flock(competing,LOCK_EX|LOCK_NB));
 assert(ideck_title_client_bind(".",PREFIX)==-EWOULDBLOCK);
 close(competing);
 assert(!ideck_title_client_bind(".",PREFIX));
 assert(ideck_title_client_ready(PREFIX));
 assert(ideck_title_client_bind(".",PREFIX)==-EALREADY);
 competing=open(PREFIX,O_RDONLY|O_DIRECTORY);
 assert(competing>=0 && flock(competing,LOCK_EX|LOCK_NB)!=0 && errno==EWOULDBLOCK);
 close(competing);
 struct stat installed,mapped;
 assert(!stat("steamapps/common/Ratatan/game.exe",&installed));
 assert(!stat(PREFIX "/drive_c/SteamLibrary/steamapps/common/Ratatan/game.exe",&mapped));
 assert(installed.st_dev==mapped.st_dev && installed.st_ino==mapped.st_ino);
 assert(!access(PREFIX "/drive_c/iDeckLab/client175.exe",R_OK));
 live=0;
 assert(!ideck_title_client_ready(PREFIX));
 ideck_game_file_policy_retire_sdk_waiter(1);
 assert(!ideck_game_file_policy_discard(1));
 close(root);
 puts("PASS capture, SDK waiter, pre-publication contention, canonical inode, writer exclusion, title mapping and retirement");
}
