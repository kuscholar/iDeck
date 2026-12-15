/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include "LinuxLabRuntime.h"
#include "GuestSteamEnvironment.h"
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
#include "BlockedWaitCallers.h"
#if !IDECK_LAB_NATIVE_LOG || !defined(GUEST_ARM64)
#error Wait caller diagnostics require the ARM64 native-log Lab
#endif
#endif
#if IDECK_LAB_REGISTER_SHARED_LIBRARY
#if !IDECK_LAB_SHARED_LIBRARY || !IDECK_LAB_DOCK_STORAGE
#error Library registration requires the explicit physical shared library layout
#endif
#include "SharedLibraryConfig.h"
#endif
#include "LabDeviceFS.h"
#include "LaunchProtocol.h"
#include <pthread.h>
#include <stdatomic.h>
#include <string.h>
#include <stdio.h>
#include "kernel/init.h"
#include "kernel/calls.h"
#include "kernel/task.h"
#include "fs/real.h"
#include "fs/devices.h"
#include "fs/dev.h"
#include "fs/fd.h"
#include "fs/path.h"
#include "LinuxSteamSession.h"
#include "ToolInstall.h"
#include "X11TraceInstall.h"
#if IDECK_LAB_X11_STATE
#include "X11StateInstall.h"
#endif
#if IDECK_LAB_SHARED_LIBRARY
#include "SharedSteamLibrary.h"
#endif
#if IDECK_LAB_GUEST_LIFETIME
#include "GuestLifetime.h"
#endif
#if IDECK_LAB_NATIVE_WORKERS
#include "NativeWorkers.h"
#endif
#if IDECK_LAB_NATIVE_LOG
#include "NativeKernelLog.h"
#endif
#if IDECK_LAB_MADVISE_STATS
#include "MadviseStats.h"
#endif

static atomic_bool consumed;
static atomic_int phase;
const char *ideck_linux_lab_stage(void) {
    static const char *names[] = {"idle", "mount-root", "init-task", "runtime-directories", "device-filesystem", "child-task", "elf-load", "guest-running", "guest-exited"};
    return names[atomic_load(&phase)];
}
void ideck_linux_lab_log_tasks(void) {
#if IDECK_LAB_NATIVE_LOG
    /* Snapshot no guest strings, argv or memory payload. For a sampled blocked
     * ARM64 futex only, retain numeric synchronization args/caller addresses;
     * never dereference them or dump arbitrary registers/stack/heap contents.
     * Copy under nonblocking lifetime/general locks; write files AFTER unlock.
     * Covers at most the first1024 allocated IDs /128 live rows. Truncation and
     * skipped locks are explicit; absence is never proof a task does not exist.
     */
    if(atomic_load(&phase)<7){ideck_native_log_line("LINUX_TASK_SAMPLE unavailable=runtime_not_started");return;}
    if(trylock(&pids_lock)){ideck_native_log_line("LINUX_TASK_SAMPLE unavailable=pid_lock_busy");return;}
    struct row {int tid,tgid,waiting,zombie;unsigned syscall,stage;uint64_t cycles,faults,resolved,wait_ns;
        int futex,timed;unsigned op,value,bitset;uint64_t address,pc,lr;
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
        int callers_attempted;struct ideck_wait_callers callers;
#endif
    } rows[128];
    unsigned count=0,skipped=0,last=task_last_pid_locked(),limit=last<1024?last:1024,scanned=0;
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
    unsigned caller_candidates=0,caller_admitted=0;
#endif
    for(unsigned pid=1;pid<=limit&&count<128;pid++) {
        scanned=pid;struct task *task=pid_get_task(pid);
        if(!task||task->exiting||!task->group)continue;
        if(trylock(&task->general_lock)){skipped++;continue;}
        struct row *r=&rows[count++];
        *r=(struct row){.tid=task->pid,.tgid=task->tgid,.waiting=task->blocking,.zombie=task->zombie,
            .syscall=__atomic_load_n(&task->syscall_restart_num,__ATOMIC_RELAXED),
            .stage=__atomic_load_n(&task->diagnostic_memory_stage,__ATOMIC_RELAXED),
            .cycles=__atomic_load_n(&task->cpu.cycle,__ATOMIC_RELAXED),
            .faults=__atomic_load_n(&task->diagnostic_faults,__ATOMIC_RELAXED),
            .resolved=__atomic_load_n(&task->diagnostic_resolved_faults,__ATOMIC_RELAXED),
            .wait_ns=__atomic_load_n(&task->diagnostic_fault_ns,__ATOMIC_RELAXED)};
#ifdef GUEST_ARM64
        if(r->waiting&&r->syscall==98&&
           __atomic_load_n(&task->cpu.pc,__ATOMIC_RELAXED)==__atomic_load_n(&task->syscall_restart_pc,__ATOMIC_RELAXED)&&
           __atomic_load_n(&task->cpu.regs[8],__ATOMIC_RELAXED)==98){
            r->futex=1;r->address=__atomic_load_n(&task->syscall_restart_arg0,__ATOMIC_RELAXED);
            r->pc=__atomic_load_n(&task->syscall_restart_pc,__ATOMIC_RELAXED);
            r->lr=__atomic_load_n(&task->cpu.regs[30],__ATOMIC_RELAXED);
            r->op=(unsigned)__atomic_load_n(&task->cpu.regs[1],__ATOMIC_RELAXED);
            unsigned command=r->op&~(128u|256u);
            // Ignore registers that this futex operation does not define.
            if(command==0||command==9)r->value=(unsigned)__atomic_load_n(&task->cpu.regs[2],__ATOMIC_RELAXED);
            if(command==0||command==9||command==6||command==13)r->timed=__atomic_load_n(&task->cpu.regs[3],__ATOMIC_RELAXED)!=0;
            if(command==9||command==10)r->bitset=(unsigned)__atomic_load_n(&task->cpu.regs[5],__ATOMIC_RELAXED);
            if(!task->blocking||__atomic_load_n(&task->syscall_restart_num,__ATOMIC_RELAXED)!=98||
               __atomic_load_n(&task->cpu.pc,__ATOMIC_RELAXED)!=r->pc)r->futex=0;
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
            if(r->futex&&r->tid==r->tgid&&!r->timed&&(command==0||command==9)&&
               task->mm&&task->mem==&task->mm->mem){
                caller_candidates++;
                if(caller_admitted>=8)goto caller_sample_done;
                caller_admitted++;
                /* general_lock retains this mm. The helper never waits for its
                 * read lock and never materializes a guest page. Only fixed ABI
                 * frame links + file-backed executable words, no buffer dump. */
                uint64_t fp=__atomic_load_n(&task->cpu.regs[29],__ATOMIC_RELAXED);
                r->callers_attempted=1;
                ideck_blocked_wait_callers(task->mem,fp,&r->callers);
                if(!task->blocking||__atomic_load_n(&task->cpu.pc,__ATOMIC_RELAXED)!=r->pc||
                   (uint64_t)__atomic_load_n(&task->cpu.cycle,__ATOMIC_RELAXED)!=r->cycles||
                   __atomic_load_n(&task->cpu.regs[29],__ATOMIC_RELAXED)!=fp){
                    memset(&r->callers,0,sizeof r->callers);r->callers.status=5;
                }
            }
caller_sample_done:;
#endif
        }
#endif
        unlock(&task->general_lock);
    }
    unlock(&pids_lock);
    char line[384];snprintf(line,sizeof line,"LINUX_TASK_SAMPLE rows=%u last_allocated=%u scanned_through=%u skipped_busy=%u truncated=%d best_effort=1",count,last,scanned,skipped,scanned<last);
    ideck_native_log_line(line);
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
    snprintf(line,sizeof line,"IDECK_WAIT_CALLER_MAIN_SCOPE_V2 candidates=%u admitted=%u limit=8 task_names_not_assumed=1",caller_candidates,caller_admitted);
    ideck_native_log_line(line);
#endif
    for(unsigned i=0;i<count;i++) {
        const struct row *r=&rows[i];
        snprintf(line,sizeof line,"LINUX_TASK tid=%d tgid=%d instrumented_wait=%d zombie=%d last_syscall=%u cycles=%llu faults=%llu resolved=%llu fault_wait_ns=%llu memory_stage=%u",r->tid,r->tgid,r->waiting,r->zombie,r->syscall,(unsigned long long)r->cycles,(unsigned long long)r->faults,(unsigned long long)r->resolved,(unsigned long long)r->wait_ns,r->stage);
        ideck_native_log_line(line);
        if(r->futex){
            snprintf(line,sizeof line,"LINUX_FUTEX_SAMPLE tid=%d tgid=%d op=%u expected=%u bitset=%u timed=%d address=%#llx caller_pc=%#llx caller_lr=%#llx best_effort=1 no_memory_read=1",r->tid,r->tgid,r->op,r->value,r->bitset,r->timed,(unsigned long long)r->address,(unsigned long long)r->pc,(unsigned long long)r->lr);
            ideck_native_log_line(line);
        }
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
        if(r->callers_attempted){
            snprintf(line,sizeof line,"LINUX_WAIT_CALLERS tid=%d tgid=%d count=%u status=%u fixed_ABI_code_only=1 best_effort=1",r->tid,r->tgid,r->callers.count,r->callers.status);
            ideck_native_log_line(line);
            for(unsigned n=0;n<r->callers.count;n++){
                const struct ideck_wait_caller *c=&r->callers.frames[n];
                snprintf(line,sizeof line,"LINUX_WAIT_CALLER tid=%d frame=%u lr=%#llx code_start=%#llx words=%08x,%08x,%08x,%08x,%08x,%08x,%08x,%08x,%08x",r->tid,n,(unsigned long long)c->lr,(unsigned long long)(c->lr-16),c->code[0],c->code[1],c->code[2],c->code[3],c->code[4],c->code[5],c->code[6],c->code[7],c->code[8]);
                ideck_native_log_line(line);
            }
        }
#endif
    }
#endif
}
static int wait_status = -1;
static struct task *initial_child;
extern int ideck_lab_bridge_install(void);
extern int ideck_lab_bridge_major(void);
extern const char *ideck_linuxrunner_dirfd_guard(void);
void restore_termios(void) {} /* This embedding never configures a host tty. */
static void observe_exit(struct task *task, int status) {
    if (task == initial_child) wait_status = status;
}
static void *run_guest(void *unused) {
    (void)unused;
    current = initial_child;
    current->thread = pthread_self();
    task_run_current();
    return NULL;
}
struct ideck_dependency_archive { const void *bytes; size_t size; };

static int run(const char *root_path, int mode, const struct ideck_tool_payload *tool,
               const struct ideck_x11_trace_payload *trace, const struct ideck_dependency_archive *offline) {
    int steam_probe = mode == 1, compat_probe = mode == 2, distro_probe = mode == 3;
    int frontend = mode == 4, dependencies = mode == 5, tool_probe = mode == 6;
    int fake_root = distro_probe || frontend || dependencies || tool_probe;
    if (!root_path || root_path[0] != '/') return -22;
#if IDECK_LAB_X11_TRACE
    if(trace&&!frontend)return -22;
#else
    if(trace)return -95;
#endif
    if (atomic_exchange(&consumed, 1)) return -16;
    if (strcmp(ideck_linuxrunner_dirfd_guard(), "IDECK_LINUXRUNNER_DIRFD_GUARD_V3")) return -5;
#if IDECK_LAB_BLOCKED_WAIT_CALLERS
    if(strcmp(ideck_blocked_wait_callers_marker(),"IDECK_BLOCKED_WAIT_CALLERS_V1"))return -5;
#endif
#if IDECK_LAB_COW_BROKER
    extern const char *ideck_cow_broker_marker(void);
    if(strcmp(ideck_cow_broker_marker(),"IDECK_OWNED_COW_BACKING_BROKER_V1"))return -5;
#endif
#if IDECK_LAB_MADVISE_STATS
    if(strcmp(ideck_madvise_stats_marker(),"IDECK_MADVISE_STATS_V1"))return -5;
#endif
#if IDECK_LAB_PRIVATE_DISCARD
    extern const char *ideck_private_discard_marker(void);
    if(strcmp(ideck_private_discard_marker(),"IDECK_EXCLUSIVE_DISCARD_V1"))return -5;
#endif
#if IDECK_LAB_LAZY_PAGES
    extern const char *ideck_lazy_pages_marker(void);
    if(strcmp(ideck_lazy_pages_marker(),"IDECK_LAZY_NATIVE_GROUP_V1"))return -5;
#endif
#if IDECK_LAB_GUEST_LIFETIME
    if(strcmp(ideck_guest_lifetime_marker(),"IDECK_GUEST_LIFETIME_V1"))return -5;
#endif
#if IDECK_LAB_NATIVE_WORKERS
    if(strcmp(ideck_native_workers_marker(),"IDECK_NATIVE_WORKERS_V1"))return -5;
#endif
#if IDECK_LAB_NATIVE_LOG
    if(strcmp(ideck_native_log_bridge_marker(),"IDECK_NATIVE_LOG_BRIDGE_V1")||!ideck_native_log_name())return -5;
#endif
    atomic_store(&phase, 1);
    char distro_data[4096];
    int size = snprintf(distro_data, sizeof distro_data, "%s/data", root_path);
    if (size < 0 || size >= (int)sizeof distro_data) return -36;
    int err = mount_root(fake_root ? &fakefs : &realfs, fake_root ? distro_data : root_path);
    if (err < 0) return err;
    atomic_store(&phase, 2);
    if ((err = become_first_process()) < 0) return err;
    atomic_store(&phase, 3);
#if IDECK_LAB_SHARED_LIBRARY
    if((err=ideck_shared_steam_mount(root_path)))return err;
#endif
    const char *dirs[] = {"/proc", "/tmp", "/root", "/root/.steam", "/dev"};
    for (unsigned i = 0; i < sizeof dirs / sizeof dirs[0]; i++) {
        err = generic_mkdirat(AT_PWD, dirs[i], i == 1 ? 01777 : 0700);
        if (err < 0 && err != -17) return err;
    }
    if (frontend) {
        /* This is a fresh native app's first runtime and a private non-shared
         * root. No previous guest can survive here; never do this for arbitrary
         * host controls or any ordinary gaming path. Update fakefs via its API. */
        const char *stale[] = {"/tmp/.X99-lock", "/tmp/.X11-unix/X99", "/tmp/ideck-display-ready", "/tmp/ideck-vnc-password"};
        for (unsigned i=0;i<sizeof stale/sizeof stale[0];i++) {
            err=generic_unlinkat(AT_PWD,stale[i]);
            if(err<0&&err!=-2)return err;
        }
    }
#if IDECK_LAB_OWNED_HTTP
    if (offline && (err = ideck_cache_owned_libnm(offline->bytes, offline->size))) return err;
#endif
    if ((err = do_mount(&procfs, "proc", "/proc", "", 0)) < 0) return err;
    atomic_store(&phase, 4);
    char devices_path[4096];
    if (!fake_root) {
        if (lab_device_fs_prepare(root_path, devices_path, sizeof devices_path)) return -5;
        if ((err = do_mount(&fakefs, devices_path, "/dev", "", 0)) < 0) return err;
    }
    const struct { const char *path; int minor; } devices[] = {
        {"/dev/null", DEV_NULL_MINOR}, {"/dev/zero", DEV_ZERO_MINOR},
        {"/dev/random", DEV_RANDOM_MINOR}, {"/dev/urandom", DEV_URANDOM_MINOR}
    };
    for (unsigned i = 0; i < sizeof devices / sizeof devices[0]; i++) {
        dev_t_ device = dev_make(MEM_MAJOR, devices[i].minor);
        err = generic_mknodat(AT_PWD, devices[i].path, S_IFCHR | 0666, device);
        if (err == -17 && fake_root) {
            struct statbuf st;
            err = generic_statat(AT_PWD, devices[i].path, &st, false);
            if (!err && (!S_ISCHR(st.mode) || st.rdev != device)) err = -5;
        }
        if (err < 0) return err;
    }
    if ((err = ideck_lab_bridge_install()) < 0) return err;
    dev_t_ bridge_device = dev_make(ideck_lab_bridge_major(), 0);
    err = generic_mknodat(AT_PWD, "/dev/ideck-madeira", S_IFCHR | 0600, bridge_device);
    if (err == -17 && fake_root) {
        struct statbuf st;
        err = generic_statat(AT_PWD, "/dev/ideck-madeira", &st, false);
        if (!err && (!S_ISCHR(st.mode) || st.rdev != bridge_device)) err = -5;
    }
    if (err < 0) return err;
    if (steam_probe || frontend) {
        const char *links[] = {"/root/.steam/steam", "/root/.steam/root"};
        for (unsigned i = 0; i < sizeof links / sizeof links[0]; i++) {
            err = generic_symlinkat("/Steam", AT_PWD, links[i]);
            if (err < 0 && err != -17) return err;
        }
    }
#if IDECK_LAB_COMPAT_TOOL
    if(tool) { int created=0; if((err=ideck_tool_install(tool,&created))<0)return err; }
#else
    if(tool)return -95;
#endif
#if IDECK_LAB_STEAM_RUNTIME_LAUNCHER
    if (frontend && (err = ideck_runtime_launcher_install()) < 0) return err;
#endif
#if IDECK_LAB_X11_STATE
    if(frontend&&(err=ideck_x11_state_install_prepared())<0)return err;
#endif
#if IDECK_LAB_REGISTER_SHARED_LIBRARY
    if(frontend) {
        int changed=0;err=ideck_shared_library_register(&changed);
#if IDECK_LAB_NATIVE_LOG
        char line[128];snprintf(line,sizeof line,"IDECK_SHARED_LIBRARY_REGISTRATION_V1 error=%d changed=%d",err,changed);ideck_native_log_line(line);
#endif
        if(err)return err;
    }
#endif
#if IDECK_LAB_OWNED_HTTP
    int owned_http = frontend ? ideck_owned_http_probe_install() : 0;
    if (owned_http < 0) return owned_http;
#endif
    if(trace){
#if IDECK_LAB_X11_TRACE
        int created=0;if((err=ideck_x11_trace_install(trace,&created))<0)return err;
#endif
    }
    /* Keep PID 1 out of guest execution: its halt path calls host _exit(). */
    if ((err = prepare_guest_runtime_dirs()) < 0) return err;
    atomic_store(&phase, 5);
    if ((err = become_new_init_child()) < 0) return err;
    initial_child = current;
    if ((err = create_stdio("/dev/null", MEM_MAJOR, DEV_NULL_MINOR)) < 0) return err;
    if (compat_probe || tool_probe) {
        const char *fixture[] = {"/mnt", "/mnt/ideck", "/mnt/ideck/SteamLibrary", "/mnt/ideck/SteamLibrary/steamapps", "/mnt/ideck/SteamLibrary/steamapps/common", "/mnt/ideck/SteamLibrary/steamapps/common/Control"};
        for (unsigned i = 0; i < sizeof fixture / sizeof fixture[0]; i++) {
            err = generic_mkdirat(AT_PWD, fixture[i], 0700);
            if (err < 0 && err != -17) return err;
        }
        struct fd *dir = generic_open(fixture[5], O_RDONLY_ | O_DIRECTORY_, 0);
        if (IS_ERR(dir)) return (int)PTR_ERR(dir);
        fs_chdir(current->fs, dir);
    }
    const char *program = distro_probe || frontend || dependencies || tool_probe ? "/bin/sh" : steam_probe ? "/Steam/steamrtarm64/steam" : compat_probe ? "/ideck-madeira" : "/probe";
    const char frontend_args[] = IDECK_LINUX_STEAM_ARGS;
    const char *frontend_arguments=frontend_args;
    int frontend_argc=3;
#if IDECK_LAB_OWNED_HTTP
    const char owned_script[]=IDECK_LINUX_STEAM_OWNED_HTTP_ARGS;
    char owned_args[sizeof owned_script + 128];
    if (owned_http) {
        err=ideck_owned_http_probe_arguments(owned_args, sizeof owned_args, owned_script, sizeof owned_script - 1);
        if (err) return err;
        frontend_arguments=owned_args;
        frontend_argc=6;
    }
#endif
#if IDECK_LAB_X11_TRACE
    const char traced_frontend_args[]=IDECK_LINUX_STEAM_TRACE_ARGS;
    if(trace)frontend_arguments=traced_frontend_args;
#endif
    const char tool_args[] = "/bin/sh\0-c\0"
        "set -eu; umask 077; exec > /tmp/ideck-compatibility-results.txt 2>&1; "
        "cd " IDECK_LAUNCH_ROOT "Control; "
        "export STEAM_COMPAT_APP_ID=480 STEAM_COMPAT_INSTALL_PATH=" IDECK_LAUNCH_ROOT "Control; "
        "set +e; " IDECK_COMPAT_TOOL_EXE " waitforexitandrun " IDECK_LAUNCH_ROOT "Control/control.exe; result=$?; set -e; "
        "test \"$result\" -eq 125; echo diagnostic-tool-roundtrip=PASS\0";
    const char dependency_args[] = "/bin/sh\0-c\0"
        "set -eu; umask 077; "
        "export PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin; "
        "export DEBIAN_FRONTEND=noninteractive; mkdir -p /var/log/apt; "
        "apt-get ${1:+--no-download} -y --no-install-recommends -o Acquire::Retries=0 -o Acquire::http::Timeout=30 "
        "-o Acquire::https::Timeout=30 install libnm0=1.52.1-1; "
        "export LD_LIBRARY_PATH=/Steam/steamrtarm64:/Steam/steamrtarm64/libs:/Steam/steamrtarm64/panorama; "
        "ldd /Steam/steamrtarm64/steamclient.so > /tmp/ideck-client-ldd.txt; "
        "if grep -F '=> not found' /tmp/ideck-client-ldd.txt; then exit 1; fi; "
        "echo dependencies-complete=PASS\0ideck-dependencies\0offline\0";
    const char distro_args[] = "/bin/sh\0-c\0"
        "set -eu; umask 077; exec > /distro-probe-results.txt; "
        "test \"$(uname -m)\" = aarch64; echo distro-arm64=PASS; "
        "getconf GNU_LIBC_VERSION > /dev/null; /usr/bin/true; echo glibc-exec=PASS; "
        "mkdir -p /tmp/ideck-control; touch /tmp/ideck-control/file; "
        "test -f /tmp/ideck-control/file; rm /tmp/ideck-control/file; echo distro-filesystem=PASS; "
        "head -c 16 /dev/urandom > /dev/null; echo distro-entropy=PASS; "
        "curl --version > /dev/null; echo curl-link=PASS; echo complete=PASS\0";
    const char *args = steam_probe ? "/Steam/steamrtarm64/steam\0-clientbeta\0steamdeck_stable\0-nobigpicture\0" :
        compat_probe ? "/ideck-madeira\0waitforexitandrun\0" IDECK_LAUNCH_ROOT "Control/control.exe\0" : "/probe\0";
    const char env[] = "HOME=/root\0PATH=/usr/bin:/bin\0LANG=C\0STEAM_RUNTIME=1\0"
        "LD_LIBRARY_PATH=/Steam/steamrtarm64:/Steam/steamrtarm64/libs:/lib/aarch64-linux-gnu\0";
    const char compat_env[] = "HOME=/root\0PATH=/usr/bin:/bin\0LANG=C\0"
        "STEAM_COMPAT_APP_ID=480\0STEAM_COMPAT_INSTALL_PATH=" IDECK_LAUNCH_ROOT "Control\0";
    if (steam_probe || dependencies) {
        /* Keep the dependency log from before execve. A failed guest file
         * open must be returned as its errno instead of a shell status. */
        const char *output_path = dependencies ? "/tmp/ideck-dependencies.log" : "/loader-probe-output.txt";
        struct fd *output = generic_open(output_path, O_WRONLY_ | O_CREAT_ | O_TRUNC_, 0600);
        if (IS_ERR(output)) return (int)PTR_ERR(output);
        fd_close(current->files->files[1]);
        fd_close(current->files->files[2]);
        current->files->files[1] = output;
        current->files->files[2] = fd_retain(output);
    }
#if IDECK_LAB_PTHREAD_STACK_CACHE_OFF && IDECK_LAB_NATIVE_LOG
    if(frontend)ideck_native_log_line("IDECK_GUEST_GLIBC_POLICY_V1 stack_cache_off=1 retained_restart=0 requested_only=1");
#endif
    atomic_store(&phase, 6);
    if ((err = do_execve(program, frontend ? frontend_argc : offline ? 5 : distro_probe || dependencies || tool_probe ? 3 : steam_probe ? 4 : compat_probe ? 3 : 1,
                         frontend ? frontend_arguments : tool_probe ? tool_args : dependencies ? dependency_args : distro_probe ? distro_args : args, compat_probe ? compat_env : frontend ? ideck_guest_steam_environment() : env)) < 0) return err;
    exit_hook = observe_exit;
    current = NULL;
    pthread_t worker;
    atomic_store(&phase, 7);
#if IDECK_LAB_GUEST_LIFETIME
    ideck_guest_lifetime_reserve();
#endif
    if ((err = pthread_create(&worker, NULL, run_guest, NULL))) {
#if IDECK_LAB_GUEST_LIFETIME
        ideck_guest_lifetime_retire(NULL);
#endif
        return -err;
    }
    if ((err = pthread_join(worker, NULL))) return -err;
    atomic_store(&phase, 8);
    return wait_status;
}
int ideck_linux_lab_run(const char *root_path) { return run(root_path,0,NULL,NULL,NULL); }
int ideck_linux_lab_steam_probe(const char *root_path) { return run(root_path,1,NULL,NULL,NULL); }
int ideck_linux_lab_compat_probe(const char *root_path) { return run(root_path,2,NULL,NULL,NULL); }
int ideck_linux_lab_distro_probe(const char *root_path) { return run(root_path,3,NULL,NULL,NULL); }
int ideck_linux_lab_steam_frontend(const char *root_path) {
#if IDECK_LAB_STEAM_FRONTEND
    return run(root_path,4,NULL,NULL,NULL);
#else
    (void)root_path; return -95;
#endif
}

int ideck_linux_lab_dependencies(const char *root_path) {
#if IDECK_LAB_STEAM_FRONTEND
    return run(root_path,5,NULL,NULL,NULL);
#else
    (void)root_path; return -95;
#endif
}

int ideck_linux_lab_owned_offline_dependencies(const char *root_path, const void *deb, size_t size) {
#if IDECK_LAB_STEAM_FRONTEND && IDECK_LAB_OWNED_HTTP
    const struct ideck_dependency_archive package = {deb, size};
    return run(root_path,5,NULL,NULL,&package);
#else
    (void)root_path; (void)deb; (void)size;
    return -95;
#endif
}

int ideck_linux_lab_live_guest_threads(void) {
#if IDECK_LAB_GUEST_LIFETIME
    unsigned live=ideck_guest_lifetime_live();
    return live>32768?-5:(int)live;
#else
    return -95;
#endif
}

int ideck_linux_lab_native_worker_entries(void) {
#if IDECK_LAB_NATIVE_WORKERS
    return ideck_native_workers_total();
#else
    return -95;
#endif
}

int ideck_linux_lab_steam_frontend_with_tool(const char *root_path,const struct ideck_tool_payload *tool) {
#if IDECK_LAB_STEAM_FRONTEND && IDECK_LAB_COMPAT_TOOL
    if(!tool)return -22;
    return run(root_path,4,tool,NULL,NULL);
#else
    (void)root_path;(void)tool;return -95;
#endif
}
int ideck_linux_lab_compatibility_tool_probe(const char *root_path,const struct ideck_tool_payload *tool) {
#if IDECK_LAB_STEAM_FRONTEND && IDECK_LAB_COMPAT_TOOL
    if(!tool)return -22;
    return run(root_path,6,tool,NULL,NULL);
#else
    (void)root_path;(void)tool;return -95;
#endif
}

int ideck_linux_lab_steam_frontend_with_trace(const char *root_path,const struct ideck_tool_payload *tool,const struct ideck_x11_trace_payload *trace) {
#if IDECK_LAB_X11_TRACE && IDECK_LAB_STEAM_FRONTEND && IDECK_LAB_COMPAT_TOOL
    if(!tool||!trace)return -22;
    return run(root_path,4,tool,trace,NULL);
#else
    (void)root_path;(void)tool;(void)trace;return -95;
#endif
}
