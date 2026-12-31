# iDeck v0.1.3-alpha.8 · Build 793

[Alpha 8 release](https://github.com/kuscholar/iDeck/releases/tag/v0.1.3-alpha.8) · [Beta 1 installation](../INSTALL_IPA.md) · [Beta 1 中文安装教程](../INSTALL_IPA.zh-CN.md)

[Validation](ALPHA8_VALIDATION.md) · [Upgrade instructions](../JIT.md#updating-ideck-with-iloader)

## English

Build 793 passed five consecutive Crab Game launches on one iPhone 15 Pro
Max with iOS 27. Each reached the 3D menu and returned to Play with Steam
Cloud up to date. Game Info and Activity worked after round five. Tests
used a separate installation. The partial-window fix was tested by
replaying a failed launch on the host. Other games, multiplayer, extended
idle sessions and save restoration remain unverified.

- Steam Big Picture could stall before sign-in even after built-in JIT
  attached. When part of the game's address range is occupied, iDeck now
  checks whether the free space above it can hold the full JIT budget in
  one or two regions. This keeps lower memory available for code buffers.
- Repeated Crab Game launches could leave too little contiguous space for
  the next launch. iDeck can now reclaim more private thread buffers and
  guarded stacks after verifying the previous game has exited cleanly.
- No new setting or entitlement is required. If the layout cannot support
  this placement, iDeck keeps the previous fallback. A launch can still
  fail when address space is tight.

## 中文

Build 793 在一台运行 iOS 27 的 iPhone 15 Pro Max 上连续五次进入 Crab Game
的 3D 主菜单，正常退出后均自动恢复 Play，Steam 云同步完成。第五次返回后，
游戏信息和动态页面仍可操作。测试使用独立安装。部分地址窗口被占用的情况
通过主机回放验证。其他游戏、联机、长时间待机和存档恢复尚未验证。

- 内置 JIT 连接成功后，Steam 大屏模式仍可能卡在登录前。现在当游戏的预留地址
  范围被部分占用时，iDeck 会检查上方的一段或两段空闲空间是否足够容纳整个
  JIT 内存池，尽量为代码缓冲区保留下方空间。
- 连续启动 Crab Game 时，可用的连续地址空间可能逐渐不足。现在 iDeck 会在确认
  上一轮正常退出、所有线程结束后，回收符合条件的私有线程缓冲区和带保护页的栈。
- 无需更改设置或申请新权限。空间不足时会沿用原来的分配方式，仍有可能启动失败。
