#include "GuestSteamStackPolicy.h"
/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
 * Fixed Valve Steam launch, not an account/credential command contract.
 * Native adapter removes only its own stale display readiness paths BEFORE
 * this first/only runtime lifetime starts. No remote CEF debugging on device.
 */
/* An X I/O error can leave the viewer displaying its last frame.
 * Try the same local X display once, without restarting Steam or
 * replaying input. Keep the VNC listener, sharing and auth policy. */
#if IDECK_LAB_X11_REOPEN
#define IDECK_LAB_VNC_START "X11VNC_REOPEN_SLEEP_MAX=3 x11vnc -reopen "
#else
#define IDECK_LAB_VNC_START "x11vnc "
#endif
#if IDECK_LAB_SHARED_DISPLAY
#define IDECK_LAB_VNC_SHARING "-shared "
#else
#define IDECK_LAB_VNC_SHARING ""
#endif
#if IDECK_LAB_X11_TRACE
#if !IDECK_LAB_STEAM_FRONTEND || !IDECK_LAB_NATIVE_LOG || !IDECK_LAB_COMPAT_TOOL
#error X11 trace requires explicit frontend/native-log/compatibility-tool build opt-ins
#endif
#include "X11TraceInstall.h"
#endif
#if IDECK_LAB_CEF_DISABLE_GPU
/* Official Steam client switch, not a Valve/renderer binary patch. This changes
 * only this Lab browser experiment, never Madeira's game GPU implementation. */
#define IDECK_LAB_CEF_GPU_ARGS " -cef-disable-gpu"
#else
#define IDECK_LAB_CEF_GPU_ARGS ""
#endif
#if IDECK_LAB_X11_STATE
#if !IDECK_LAB_STEAM_FRONTEND || !IDECK_LAB_NATIVE_LOG || !IDECK_LAB_COMPAT_TOOL
#error Window state requires explicit frontend/native-log/compatibility-tool build opt-ins
#endif
#include "X11StateInstall.h"
#if IDECK_LAB_X11_STATE_REQUEST
/* A unique guest directory binds the native refresh receipt to one observer.
 * Publish readiness after the FIFO exists. Diagnostic failure leaves Steam
 * startup available. Each observer emits at most one counts-only record. */
#define IDECK_X11_STATE_PREPARE \
    "xdir=$(mktemp -d /tmp/" IDECK_X11_REQUEST_PREFIX "XXXXXXXX) && " \
    "mkfifo -m 600 \"$xdir/sample.fifo\" && { " \
    IDECK_X11_STATE_FILE " 3<>\"$xdir/sample.fifo\" > \"$xdir/state.json\" 2> \"$xdir/error.log\" & qpid=$!; " \
    "printf '%s\n' \"${xdir##*/}\" > \"$xdir/active\" && mv -Tf \"$xdir/active\" /tmp/ideck-display-ready; } || { echo ready > /tmp/ideck-display-ready; }; "
#define IDECK_X11_STATE_START ""
#else
#define IDECK_X11_STATE_PREPARE ""
#define IDECK_X11_STATE_START IDECK_X11_STATE_FILE " > /tmp/ideck-x11-state-v4.jsonl 2> /tmp/ideck-x11-state-v4-error.log & qpid=$!; "
#endif
#else
#define IDECK_X11_STATE_PREPARE ""
#define IDECK_X11_STATE_START ""
#endif
#if IDECK_LAB_STEAM_BIG_PICTURE
/* Valve startup argument. Both initial and retained launches use this contract. */
#define IDECK_STEAM_UI_ARG " -gamepadui"
#else
#define IDECK_STEAM_UI_ARG " -nobigpicture"
#endif
#if IDECK_LAB_OWNED_HTTP
#include "ToolInstall.h"
#define IDECK_OWNED_HTTP_CLEANUP "test -z \"$hpid\" || kill \"$hpid\" 2>/dev/null || :; "
#define IDECK_OWNED_HTTP_START \
    "if [ \"$0\" = ideck-owned-http ]; then " \
    "( set +e; n=0; until grep -Fq 'Steam Runtime Launch Service:' /tmp/ideck-steam.log 2>/dev/null; do " \
    "kill -0 \"$spid\" 2>/dev/null && [ \"$n\" -lt 150 ] || exit 1; " \
    "n=$((n+1)); sleep 2; done; kill -0 \"$spid\" 2>/dev/null || exit 1; " \
    "exec timeout -k 2 22 " IDECK_OWNED_HTTP_PROBE_FILE " /Steam/steamrtarm64/steamclient.so \"$1\" \"$2\" " \
    "3>/tmp/ideck-owned-http-v1.log >/dev/null 2>&1 ) & hpid=$!; fi; "
#endif
#if IDECK_LAB_X11_STATE_REQUEST
#define IDECK_LAB_DISPLAY_READY IDECK_X11_STATE_PREPARE
#else
#define IDECK_LAB_DISPLAY_READY "echo ready > /tmp/ideck-display-ready; "
#endif
#if IDECK_LAB_STEAM_SESSION_BUS
#if !IDECK_LAB_STEAM_FRONTEND
#error The private D-Bus session requires the Linux Steam frontend
#endif
/* One ordinary Debian session bus per frontend wave. The fixed private
 * address is inherited by Steam and its children, and never leaves the guest.
 */
#define IDECK_STEAM_BUS_INIT "bus_pid=; bus_dir=; "
#define IDECK_STEAM_BUS_CLEANUP \
    "if test -n \"$bus_pid\"; then kill \"$bus_pid\" 2>/dev/null || :; wait \"$bus_pid\" 2>/dev/null || :; fi; " \
    "if test -n \"$bus_dir\"; then " \
    "rmdir \"$bus_dir/dbus-1/services\" \"$bus_dir/dbus-1\" 2>/dev/null || :; " \
    "rmdir \"$bus_dir\" 2>/dev/null || :; fi; "
#define IDECK_STEAM_BUS_START \
    "test -x /usr/bin/dbus-daemon && test -x /usr/bin/dbus-send || exit 69; " \
    "bus_dir=$(mktemp -d /tmp/ideck-steam-bus.XXXXXXXX); " \
    "export XDG_RUNTIME_DIR=\"$bus_dir\" DBUS_SESSION_BUS_ADDRESS=\"unix:path=$bus_dir/bus\"; " \
    "/usr/bin/dbus-daemon --session --nofork --nopidfile --address=\"$DBUS_SESSION_BUS_ADDRESS\" & bus_pid=$!; " \
    "bus_wait=0; until test -S \"$bus_dir/bus\"; do kill -0 \"$bus_pid\" 2>/dev/null || exit 69; " \
    "bus_wait=$((bus_wait+1)); test \"$bus_wait\" -lt 100 || exit 69; sleep .1; done; " \
    "/usr/bin/timeout -k 1 5 /usr/bin/dbus-send --session --print-reply --reply-timeout=3000 " \
    "--dest=org.freedesktop.DBus /org/freedesktop/DBus org.freedesktop.DBus.GetId >/dev/null || exit 69; "
#else
#define IDECK_STEAM_BUS_INIT ""
#define IDECK_STEAM_BUS_CLEANUP ""
#define IDECK_STEAM_BUS_START ""
#endif
#if IDECK_LAB_STEAM_RUNTIME_LAUNCHER
#if !IDECK_LAB_STEAM_SESSION_BUS || !IDECK_LAB_COMPAT_TOOL
#error The official Steam runtime launcher requires the private session bus and signed guest tools
#endif
#include "ToolInstall.h"
#define IDECK_STEAM_RUNTIME_LAUNCHER_PATH "export PATH=" IDECK_RUNTIME_LAUNCHER_DIR ":\"$PATH\"; "
#else
#define IDECK_STEAM_RUNTIME_LAUNCHER_PATH ""
#endif
#define IDECK_LINUX_STEAM_ARGS_IMPL(TRACE_ENV, OWNED_INIT, OWNED_CLEANUP, OWNED_PROBE) \
    "/bin/sh\0-c\0" \
    "set -eu; umask 077; " \
    "head -c 12 /dev/urandom | base64 | head -c 8 > /tmp/ideck-vnc-password; " \
    "Xvfb :99 -screen 0 1280x800x24 -nolisten tcp -extension MIT-SHM > /tmp/ideck-xvfb.log 2>&1 & xpid=$!; " \
    "vpid=; spid=; qpid=; " IDECK_STEAM_BUS_INIT OWNED_INIT "cleanup() { test -z \"$spid\" || kill \"$spid\" 2>/dev/null || :; " \
    OWNED_CLEANUP \
    "test -z \"$qpid\" || kill \"$qpid\" 2>/dev/null || :; " \
    "test -z \"$vpid\" || kill \"$vpid\" 2>/dev/null || :; kill \"$xpid\" 2>/dev/null || :; " \
    IDECK_STEAM_BUS_CLEANUP \
    "wait || :; }; trap cleanup EXIT; " \
    "n=0; while ! test -S /tmp/.X11-unix/X99; do kill -0 \"$xpid\"; n=$((n+1)); test \"$n\" -lt 100; sleep .1; done; " \
    IDECK_LAB_VNC_START IDECK_LAB_VNC_SHARING "-norc -display :99 -localhost -no6 -rfbport 5993 -passwdfile /tmp/ideck-vnc-password -forever -noshm -noxdamage -noxrecord -noscr -nosel -noclipboard > /tmp/ideck-x11vnc.log 2>&1 & vpid=$!; " \
    "n=0; until lsof -n -P -a -p \"$vpid\" -iTCP:5993 -sTCP:LISTEN -Fn > /tmp/ideck-display-listener; do " \
    "kill -0 \"$vpid\"; n=$((n+1)); test \"$n\" -lt 100; sleep .1; done; " \
    IDECK_LAB_DISPLAY_READY \
    IDECK_X11_STATE_START \
    IDECK_STEAM_BUS_START \
    IDECK_STEAM_RUNTIME_LAUNCHER_PATH \
    IDECK_GUEST_STEAM_STACK_POLICY \
    "cd /Steam; export DISPLAY=:99 STEAM_RUNTIME=1; " \
    "export LD_LIBRARY_PATH=/Steam/steamrtarm64:/Steam/steamrtarm64/libs:/Steam/steamrtarm64/panorama; " \
    TRACE_ENV \
    "./steamrtarm64/steam -clientbeta steamdeck_stable" IDECK_STEAM_UI_ARG IDECK_LAB_CEF_GPU_ARGS " > /tmp/ideck-steam.log 2>&1 & spid=$!; " \
    OWNED_PROBE \
    "wait \"$spid\"\0"
#define IDECK_LINUX_STEAM_ARGS IDECK_LINUX_STEAM_ARGS_IMPL("", "", "", "")
#if IDECK_LAB_OWNED_HTTP
#define IDECK_LINUX_STEAM_OWNED_HTTP_ARGS IDECK_LINUX_STEAM_ARGS_IMPL("", "hpid=; ", IDECK_OWNED_HTTP_CLEANUP, IDECK_OWNED_HTTP_START)
#endif
#if IDECK_LAB_X11_TRACE
#define IDECK_LINUX_STEAM_TRACE_ARGS IDECK_LINUX_STEAM_ARGS_IMPL("export LD_PRELOAD=" IDECK_X11_TRACE_FILE "; ", "", "", "")
#endif
