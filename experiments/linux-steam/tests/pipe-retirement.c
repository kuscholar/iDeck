/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* No SDK, login or game. Exercise the wrapper's real Linux cleanup order
 * with the existing local SDK and factory fixture. */
#define main standalone_pipe_suite
#include "pipe-control.c"
#undef main
#include "PlayFactoryCalls.inc"

static void interrupted(struct ideck_play_sdk_scope *sdk, int fault) {
    static const char name[]="SteamClient023";
    struct play_factory_calls calls __attribute__((cleanup(end_factory_calls)))={0};
    assert(init_play_factory(&calls,sdk,2949320));
    if (fault==1) mode=59; /* missing required callback, release succeeds */
    if (fault==2) { mode=58; failure=14; } /* bind refused and dlclose fails */
    bool bound=resolve_play_factory(&calls,sdk,name,sizeof name);
    assert(bound==(fault!=1 && fault!=2));
    if (!bound || fault==3) return;
    if (fault==4) { mode=58; return; } /* acquired, no pipe yet */
    assert(create_play_pipe(&calls,sdk));
    if (fault==5 || fault==7) mode=10; /* release fails */
    if (fault==6) mode=58;
    if (fault==7) failure=16; /* both releases fail */
    if (fault>=8) {
        if (fault==9) mode=10;
        if (fault==10) mode=58;
        end_factory_calls(&calls); /* internal failure then outer cleanup */
    }
}
/* Drive the actual wrapper into early EOF while it owns the dedicated
 * pipe. A clean abort may produce 126. Failed cleanup must produce no
 * release record at all. Each case runs in a fresh process. */
static int queries, replies, reports, closes;
long call(long syscall, long fd, long data, long size, long unused) {
    (void)unused;
    if (syscall==17) {
        static const char path[]=IDECK_LAUNCH_ROOT "Control";
        assert(data>=(long)sizeof path);
        memcpy((void *)fd,path,sizeof path);
        return sizeof path;
    }
    if (syscall==56) return 9;
    if (syscall==113) { memset((void *)data,0,16); return 0; }
    assert(fd==9 && !closes);
    if (syscall==63) {
        assert(size==sizeof(struct ideck_play_query));
        if (queries++) { assert(queries==2 && replies==1); return 0; }
        *(struct ideck_play_query *)data=(struct ideck_play_query){
            1,IDECK_OPEN,round_kind(IDECK_OPEN),2949320};
        return size;
    }
    if (syscall==64) {
        if (size==sizeof(struct ideck_play_release)) {
            assert(!reports++ && stopped==1 && unloaded==1 && closed_pipe==1 && closed==1);
            assert(((struct ideck_play_release *)data)->outcome==126);
        } else if (size==sizeof(struct ideck_play_query)) {
            assert(!replies++ && round_success((struct ideck_play_query *)data,IDECK_OPEN));
        } else assert(size==sizeof(struct ideck_launch_request) || size==sizeof(struct ideck_play_sdk_receipt));
        return size;
    }
    assert(syscall==57 && stopped==1 && unloaded==1);
    ++closes;
    return 0;
}
int control_main(int, char **, char **);
static int abort_wait(int fault) {
    char *args[]={"ideck-madeira","waitforexitandrun",IDECK_LAUNCH_ROOT "Control/fixture.exe",NULL};
    char *vars[]={"STEAM_COMPAT_APP_ID=2949320","SteamAppId=2949320",
                  "STEAM_COMPAT_INSTALL_PATH=" IDECK_LAUNCH_ROOT "Control",NULL};
    if (fault & 1) mode=10;
    if (fault & 2) failure=16;
    assert(control_main(3,args,vars)==126);
    assert(queries==2 && replies==1 && closes==1 && opened_pipe==1 && closed_pipe==1);
    assert(opened==1 && closed==1 && stopped==1 && unloaded==1);
    printf("%d %d\n",fault,reports);
    return 0;
}

int main(int argc, char **argv) {
    if (argc==2) return abort_wait(argv[1][0]-'0');
    for (int i=0;i<=11;i++) {
        mode=failure=opened_pipe=closed_pipe=connected=factory_calls=app_reads=builds=0;
        switched=false;
        struct ideck_play_sdk_scope sdk={0};
        struct ideck_play_sdk_receipt r={IDECK_PLAY_SDK_MAGIC,2949320,0,-1};
        ideck_play_sdk_begin(&sdk,&r,2949320);
        assert(r.stage==IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED);
        interrupted(&sdk,i);
        int released=ideck_play_sdk_release(&sdk);
        assert(!ideck_play_sdk_release(&sdk));
        assert(opened==i+1 && closed==opened && stopped==(unsigned)i+1 && unloaded==stopped);
        assert(opened_pipe==closed_pipe && opened_pipe==(i==0 || i>=5));
        int expected=i==0 || i==1 || i==3 || i==8 || i==11;
        assert(released==expected);
        printf("%d %d\n",i,released);
    }
    return 0;
}
