#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
"""Check the native iDeck loopback path on macOS using only lo0 and ephemeral ports."""
import argparse
import json
import os
from pathlib import Path
import socket
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--workdir', type=Path)
    args = parser.parse_args()
    if args.workdir:
        args.workdir.mkdir(parents=True, exist_ok=True)
    # Keep production route discovery, TCP, reflection and export code. The fixture
    # changes only the target and can redirect each SYN to a proxy on lo0.
    source = (ROOT / 'app/Madeira/JITNetwork.swift').read_text()
    probe = source[source.index('enum LoopbackProbe {'):source.index('/// The signed bundled shortcut')]
    probe = probe.replace('static let address = "10.7.0.1"', 'static var address = "10.7.0.1"')
    probe = probe.replace('static let port: UInt16 = 62078', 'static var port: UInt16 = 62078')
    probe = probe.replace('var addr = dest\n', '''var addr = dest
        if CommandLine.arguments[1] == "proxy" { addr.sin_port = port.bigEndian }
''')
    fixture = r'''
enum WireGuardTunnel {
    static var attempts = 0
    static func ensureRunning() { attempts += 1 }
}

let mode = CommandLine.arguments[1]
if mode == "export" {
    let file = try LocalTunnel.clashProfileURL()
    precondition(file.lastPathComponent == "iDeck.yaml")
    print(try String(contentsOf: file, encoding: .utf8))
} else {
    LoopbackProbe.address = "127.0.0.1"
    LoopbackProbe.port = UInt16(CommandLine.arguments[2])!
    if mode == "retry" {
        LoopbackProbe.waitUntilReachable(within: 0.4) { result in
            precondition(!result.reachable && WireGuardTunnel.attempts > 0)
            print("retried")
            exit(0)
        }
        dispatchMain()
    }
    let result = LoopbackProbe.check(timeout: 0.15, requireVPN: mode == "strict",
                                     verifyReflection: mode == "diagnostics")
    print(result.reachable ? "connected" : "failed", result.detail, result.milliseconds)
}
'''
    with tempfile.TemporaryDirectory(prefix='ideck-tunnel-', dir=args.workdir) as work:
        tmp = Path(work).resolve()
        env = dict(os.environ, TMPDIR=str(tmp))
        (tmp / 'main.swift').write_text('import Darwin\nimport Foundation\n' + probe + fixture)
        exe = tmp / 'tunnel'
        subprocess.run(['xcrun', '--sdk', 'macosx', 'swiftc', '-swift-version', '5',
                        '-warnings-as-errors', '-D', 'IDECK_NATIVE_STEAM',
                        '-module-cache-path', str(tmp / 'modules'), 'main.swift',
                        str(ROOT / 'app/NativeSteam/LocalTunnel.swift'), '-o', str(exe)],
                       cwd=tmp, env=env, check=True)

        def run(mode, port=0):
            return subprocess.check_output([str(exe), mode, str(port)], cwd=tmp, env=env,
                                           timeout=3, text=True).strip()

        profile = json.loads(subprocess.check_output(
            ['ruby', '-ryaml', '-rjson', '-e', 'puts JSON.generate(YAML.safe_load(STDIN.read))'],
            input=run('export'), cwd=tmp, env=env, text=True))
        assert profile == {
            'mode': 'rule', 'allow-lan': False,
            'proxies': [{'name': 'iDeck Direct', 'type': 'direct'}],
            'tun': {'enable': True, 'stack': 'gvisor', 'auto-route': True,
                    'route-address': ['10.7.0.1/32'], 'loopback-address': ['10.7.0.1']},
            'rules': ['MATCH,DIRECT'],
        }, profile
        print('PASS: local YAML requests one route, with no remote proxies, DNS or subscriptions')

        with socket.socket() as server:
            server.bind(('127.0.0.1', 0))
            port = server.getsockname()[1]
            closed = run('closed', port)
            assert closed.startswith('failed ') and 'reflection' not in closed, closed
            server.listen(4)
            server.settimeout(1)
            assert 'not a VPN' in run('strict', port)
            assert run('retry', port) == 'retried'
            print('PASS: a failed foreground check retries WireGuard startup')
            for mode in ('automatic', 'diagnostics'):
                assert run(mode, port).startswith('connected ')
                with server.accept()[0] as client:
                    assert client.recv(1) == b''
            print('PASS: lo0 self-dial and strict route gate, then a separate no-payload service check')
            result = run('proxy', port)
            assert result.startswith('failed no TCP reflection') and float(result.split()[-1]) < 500, result
            with server.accept()[0] as client:
                assert client.recv(1) == b''
            server.setblocking(False)
            try:
                server.accept()
            except BlockingIOError:
                pass
            else:
                raise AssertionError('An unverified route reached the service probe')
            print('PASS: proxy TCP handshake did not receive the challenge or pass the check')


if __name__ == '__main__':
    main()
