// SPDX-License-Identifier: GPL-3.0-or-later
// Exercise the official wireguard-go implementation with its in-memory test TUN.
// https://git.zx2c4.com/wireguard-go/tree/tun/tuntest/tuntest.go?id=b3bc704ef0ee
package main

import (
	"bufio"
	"bytes"
	"encoding/base64"
	"fmt"
	"net"
	"net/netip"
	"os"
	"os/exec"
	"path/filepath"
	"strings"
	"time"

	"golang.zx2c4.com/wireguard/conn"
	"golang.zx2c4.com/wireguard/device"
	"golang.zx2c4.com/wireguard/tun/tuntest"
)

// Limit both directions to IPv4 loopback, even when the system has public interfaces.
// Reuse the standard endpoint parser. No system VPN interface is created.
type local struct {
	conn.Bind
	socket *net.UDPConn
}

func (b *local) Open(p uint16) ([]conn.ReceiveFunc, uint16, error) {
	c, err := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: int(p)})
	if err != nil {
		return nil, 0, err
	}
	b.socket = c
	f := func(pkts [][]byte, sizes []int, endpoints []conn.Endpoint) (int, error) {
		n, from, err := c.ReadFromUDPAddrPort(pkts[0])
		if err != nil {
			return 0, err
		}
		if !from.Addr().IsLoopback() {
			panic("non-loopback traffic")
		}
		sizes[0] = n
		endpoints[0] = &conn.StdNetEndpoint{AddrPort: from}
		return 1, nil
	}
	return []conn.ReceiveFunc{f}, uint16(c.LocalAddr().(*net.UDPAddr).Port), nil
}
func (b *local) Close() error {
	if b.socket == nil {
		return nil
	}
	return b.socket.Close()
}
func (b *local) BatchSize() int { return 1 }
func (b *local) Send(p [][]byte, e conn.Endpoint) error {
	dst := netip.MustParseAddrPort(e.DstToString())
	if !dst.Addr().IsLoopback() {
		panic("invalid destination")
	}
	for _, packet := range p {
		if _, err := b.socket.WriteToUDPAddrPort(packet, dst); err != nil {
			return err
		}
	}
	return nil
}
func demand(ok bool, reason string) {
	if !ok {
		panic(reason)
	}
}
func run() {
	dir, err := os.MkdirTemp("", "wg-ideck-")
	demand(err == nil, "temp")
	defer os.RemoveAll(dir)
	path, err := filepath.Abs("./peer")
	demand(err == nil, "working directory")
	cmd := exec.Command(path)
	cmd.Dir = dir
	in, err := cmd.StdinPipe()
	demand(err == nil, "stdin")
	out, err := cmd.StdoutPipe()
	demand(err == nil, "stdout")
	cmd.Stderr = os.Stderr
	demand(cmd.Start() == nil, "starting peer")
	defer func() { in.Close(); cmd.Wait() }()
	scanner := bufio.NewScanner(out)
	next := func() string { demand(scanner.Scan(), "missing peer status"); return scanner.Text() }
	profile := next()
	content, err := os.ReadFile(profile)
	demand(err == nil, "profile")
	os.Remove(profile)
	kv := map[string]string{}
	for _, s := range strings.Split(string(content), "\n") {
		parts := strings.SplitN(s, " = ", 2)
		if len(parts) == 2 {
			kv[parts[0]] = parts[1]
		}
	}
	getKey := func(k string) []byte {
		b, err := base64.StdEncoding.DecodeString(kv[k])
		demand(err == nil && len(b) == 32, "profile keys")
		return b
	}
	demand(kv["AllowedIPs"] == "10.7.0.1/32" && kv["Address"] == "10.7.0.10/32", "scope")
	tun := tuntest.NewChannelTUN()
	d := device.NewDevice(tun.TUN(), &local{Bind: conn.NewDefaultBind()}, device.NewLogger(device.LogLevelSilent, ""))
	defer d.Close()
	cfg := fmt.Sprintf("private_key=%x\nlisten_port=%s\npublic_key=%x\nendpoint=%s\nallowed_ip=%s\n", getKey("PrivateKey"), kv["ListenPort"], getKey("PublicKey"), kv["Endpoint"], kv["AllowedIPs"])
	demand(d.IpcSet(cfg) == nil, "failed to import")
	demand(d.Up() == nil, "starting memory-only peer")
	packet := tuntest.Ping(netip.MustParseAddr("10.7.0.1"), netip.MustParseAddr("10.7.0.10"))
	expected := bytes.Clone(packet)
	copy(expected[12:16], packet[16:20])
	copy(expected[16:20], packet[12:16])
	for _, phase := range []string{"start", "handoff", "resume"} {
		fmt.Fprintln(in, phase)
		result := next()
		demand(result == map[string]string{"start": "host", "handoff": "helper", "resume": "resumed"}[phase], "handoff failed")
		// Let the fresh initiator finish. No session keys survive a handoff.
		time.Sleep(750 * time.Millisecond)
		for i := 0; i < 3; i++ {
			select {
			case tun.Outbound <- bytes.Clone(packet):
			case <-time.After(5 * time.Second):
				panic("send timeout")
			}
			select {
			case pkt := <-tun.Inbound:
				demand(bytes.Equal(pkt, expected), "unexpected reflected packet")
			case <-time.After(7 * time.Second):
				panic("reflection timeout")
			}
		}
		fmt.Println(result, "3/3 reflected via wireguard-go, loopback transport and memory-only TUN")
	}
}
func main() { run() }
