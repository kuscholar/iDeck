# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Stage the original-title Lab AF_LOCAL accept/close control on a disposable copy."""
import hashlib

SOURCE = "547b9f0855f6754a723b95943cc5b6a7c098ba550685b7e95c252bfe4f73ab5e"
WAIT = """            while (sock->socket.unix_peer == NULL)
                wait_for_ignore_signals(&sock->socket.unix_got_peer, &peer_lock, NULL);
            unlock(&peer_lock);"""
FIX = """            // accept sets tracked under peer_lock. A fast close clears the
            // pointer before we regain the lock but preserves tracked and HUP.
            // The real connect and the peer handshake must both have succeeded.
            while (sock->socket.unix_peer == NULL &&
                    !(sock->socket.unix_peer_tracked && sock->socket.unix_shutdown == 3 &&
                      (sock->socket.type == SOCK_STREAM_ || sock->socket.type == SOCK_SEQPACKET_)))
                wait_for_ignore_signals(&sock->socket.unix_got_peer, &peer_lock, NULL);
            bool closed_after_accept = sock->socket.unix_peer == NULL;
            unlock(&peer_lock);
            if (closed_after_accept) {
                static unsigned reports;
                if (__atomic_fetch_add(&reports, 1, __ATOMIC_RELAXED) < 8)
                    printk("IDECK_LOCAL_ACCEPT_CLOSED_V1 tid=%d\\n", current->pid);
            }"""


def stage(source):
    if hashlib.sha256(source.encode()).hexdigest() != SOURCE or source.count(WAIT) != 1:
        raise ValueError("Review the pinned socket implementation")
    return source.replace(WAIT, FIX)
