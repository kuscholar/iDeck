# iDeck v0.1.3-alpha.7

[Build 791 IPA](https://github.com/kuscholar/iDeck/releases/download/v0.1.3-alpha.7/iDeck-0.1.3-alpha.7-build791.ipa) · [Installation](../INSTALL_IPA_ALPHA8.md) · [Device validation](ALPHA7_VALIDATION.md) · [中文](#中文)

Crab Game reached its 3D menu and returned to Steam automatically five
times in one session. Steam showed Play and completed cloud sync after
each exit. A separate launch failed before login. The test used a separate app identity. The public IPA retains the
Alpha 6 identifiers and requires your own development signature.

## English

- Built-in JIT now looks up the local pairing service while iDeck is open.
  If discovery fails, the error identifies the pairing or network step.
- Steam Big Picture has more room for browser tables when opening Library.
  The translation cache has less address space available, down from 7 GiB
  to 5.5 GiB. Large games may reach this limit sooner.
- The Steam64 runtime tracks game threads and reuses selected reservations
  after a verified clean exit. Crab Game also uses
  part of its existing stack reservation for thread support stacks to
  reduce launch failures when free memory is fragmented.
- The JIT pool tracks more freed blocks. This reduces failed graphics
  starts when repeated launches fill the tracking table. With image
  overflow enabled, iDeck also leaves more space for DLLs when allocating
  large code buffers. Smaller buffers can increase recompilation.
- Crab Game defaults to one Unity job worker to reduce startup contention.
  Explicit worker settings take precedence. This may affect performance.
- Clearing a thread-local slot in a game no longer clears the same slot
  in Steam or another Windows process.
- The ARM64EC D3D11 upload path retries a failed staging allocation once.
  An incomplete copy no longer reaches the Metal command queue.
- When normal placement runs out of room, Crab Game can use one unclaimed
  512 MiB reservation for three large DLLs. This leaves one fewer table
  available to the browser until the app exits.
- On return to Big Picture, iDeck removes obsolete game layers, requests a
  redraw and refreshes hover in the focused window. A stationary pointer
  may move vertically for 180 ms after about 11.5 seconds, by up to 128
  pixels. No clicks or keystrokes are sent.

### Updating

Use the same signing identity and bundle identifier to update in place.
Keep the JIT extension and increased memory option. Do not uninstall to
troubleshoot an update. Open iDeck, allow Local Network access, then enable
JIT before launching Steam. Each fresh app process needs JIT again.
After exiting a game, wait for Play and Steam Cloud to show up to date.
If a save conflict appears, stop and check both copies.

Steam can stall before login if iOS only provides the smaller JIT pool.
With no game running, reopen iDeck and enable JIT again. You can also
encounter launch failures after leaving Steam idle for a long time.
If this happens, confirm the game has closed and check cloud sync before
restarting iDeck and enabling JIT again.

### Test scope

One iPhone 15 Pro Max, iOS 27.0, iLoader 2.4.5 over USB with increased
memory enabled. The comparison covers built-in JIT on this setup.
Alpha 6 attached in 0 of 3 attempts and Build 739 attached in 3 of 3
on the same comparison installation. On the separate game installation,
Build 791 attached in 3 of 3 fresh processes. Two launched Steam. One
failed before login and the next completed the full five-cycle test.
The third process tested JIT alone. No frame rate comparison was made.
Multiplayer, other games, other signing configurations and save restoration
remain unverified.

## 中文

Build 791 在同一会话中连续五次进入 Crab Game 3D 主菜单、正常退出并自动返回 Steam，每次都恢复了 Play 和云同步。另一次启动在登录前失败。测试使用独立应用标识。公开 IPA 沿用 Alpha 6 的应用标识，安装前需使用自己的开发账号重新签名。详见[中文安装指南](../../README.zh-CN.md)。

- 修复游戏释放线程局部存储时误清除 Steam 或其他 Windows 进程同编号槽位的问题。
- iDeck 在前台查找本机配对服务。内置 JIT 启用失败时会提示出错的步骤。
- 为 Steam 大屏幕模式的游戏库预留更多浏览器表空间。翻译缓存的可用地址空间从 7 GiB 缩至 5.5 GiB，大型游戏可能更早遇到上限。
- Steam64 会跟踪游戏线程。确认游戏正常退出、线程已结束后，才复用符合条件的内存预留区，Crab Game 的线程辅助栈也可使用已有的栈预留区，减少因地址空间碎片导致的启动失败。
- JIT 池可记录更多已经释放的内存块，降低反复启动后图形组件加载失败的风险。启用镜像溢出分配时，大型代码缓冲区会为 DLL 留出更多空间。缓冲区变小可能增加重复编译。
- Crab Game 默认使用一个 Unity 作业线程以减少启动时的资源竞争。手动指定的线程设置优先。这项改动可能影响性能。
- ARM64EC 版 D3D11 在分配纹理上传缓冲区失败时重试一次，避免把不完整的复制命令提交给 Metal。
- 常规地址空间不足时，Crab Game 可从未使用的预留区中取一个 512 MiB 区域，供三个大型 DLL 使用。占用后，浏览器在本次应用运行期间可用的预留表会少一个。
- 返回 Steam 时清理残留的游戏图层，请求重绘，并在前台窗口刷新悬停状态。约 11.5 秒后，静止指针可能纵向移动最多 128 像素，停留 180 毫秒。不会模拟点击或按键。

### 升级方法

沿用原签名身份和应用标识符覆盖安装，保留 JIT 扩展和 Memory+，请勿卸载。打开 iDeck 并允许本地网络访问，先启用 JIT，再启动 Steam。每次新启动应用进程都需要重新启用 JIT。退出游戏后，等待 Play 出现且 Steam 云同步完成。如有存档冲突，先核实两份存档。

iOS 仅能分配较小的 JIT 池时，Steam 可能在登录前卡住。确认没有游戏运行后，可重新打开 iDeck 并启用 JIT。Steam 长时间待机后，游戏仍可能启动失败。遇到这种情况，请先确认游戏已退出并检查云同步，再重新打开 iDeck 并启用 JIT。

### 测试范围

真机环境为一台 iPhone 15 Pro Max，iOS 27.0，使用 iLoader 2.4.5 经 USB 安装并启用 Memory+。版本对比限于该配置下的内置 JIT。同一对照安装中，Alpha 6 的内置 JIT 成功 0/3 次，Build 739 成功 3/3 次。另一个保留游戏的测试安装中，Build 791 的内置 JIT 在三个新进程中均成功附加。其中两次启动了 Steam，第一次在登录前失败，第二次通过完整五轮测试，第三个进程仅验证了 JIT。未对比帧率，也未验证多人联机、其他游戏、其他签名配置或存档恢复。
