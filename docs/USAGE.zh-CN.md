# 在 iDeck 里玩游戏

[English](USAGE.md) · [iDeck 首页](../README.zh-CN.md) · [安装 IPA](INSTALL_IPA.zh-CN.md) · [首次设置](GETTING_STARTED.zh-CN.md)

**0.2.0 Beta 1 · Build 810** · 进入 Steam 大屏幕模式后，从这里开始。请将 iPhone 保持横屏。

## 找到并启动游戏

1. 在 Steam 内登录。轻点输入框打字，滑动翻页，轻点项目打开。使用手柄时，用方向键或左摇杆移动，按 Steam 的提示操作，通常按 **A** 确认、**B** 返回。
2. 轻点悬浮手柄图标，选择 **Steam** → **库（Library）**。从已拥有的 Windows 游戏中选一款。第一次建议选支持手柄的游戏。
3. 如果还没安装，选择 **安装（Install）**。等下载和更新完成，再选 **开始游戏（Play）**。游戏启动期间请保持 iDeck 在前台。不同游戏的兼容性会有差异。

如果 Steam 提示另一台设备正在游戏，或出现云存档冲突，请先取消启动。在另一台设备上结束游戏，确认哪份存档最新后再继续。

## 使用悬浮菜单

轻点**圆形手柄图标**打开面板，拖到屏幕左侧或右侧可以挪动位置。点 **×** 收起面板。点面板外的区域仍会操作 Steam 或游戏。

| 想做什么 | 怎么操作 |
|---|---|
| 游戏中打开 Steam | 点 **Steam**。打开菜单后游戏可能仍在运行。 |
| 打字 | 点 **Keyboard** 调出 Steam 键盘。关闭键盘后可继续使用虚拟手柄。也可以用外接键盘。 |
| 显示帧率 | 点 **Quick menu**（有时显示为 **Quick**），打开 **性能（Performance）**，如果有性能叠加层选项，调高显示等级。 |
| 切回正在运行的游戏 | 当 Steam 显示在前台时，再次打开悬浮面板。如果看到 **Resume**，点它返回游戏。 |

**Touch controls** 控制虚拟手柄的显示。默认在 Steam 里隐藏，在游戏里显示，两处分别记住开关状态。想改游戏里的设置，请在面板显示 **In game** 时调整。连接实体手柄后，虚拟手柄可能自动隐藏，需要时再打开 **Touch controls**。

- 拖动 **LS** 或 **RS** 操作摇杆，点 **L3** 或 **R3** 模拟按下摇杆。如果游戏菜单支持鼠标，可以在按钮以外的画面上轻点或拖动。
- 在面板里用 **Size** 调大小、**Opacity** 调透明度、**Touch feedback** 开关触碰反馈。点滑杆图标进入 **Settings**。打开 **Right trackpad** 会把 **RS** 换成触控板 **PAD**，打开 **Back buttons** 会加上 **L4/L5** 和 **R4/R5**。**Device rumble** 控制游戏触发的设备振动。
- 如果按键或触控板的作用不符合预期，检查这款游戏的 Steam 输入（Steam Input）手柄布局。不同游戏可以有各自的按键映射。

## 存档、退出和再次启动

先在游戏内存档，等保存完成，再从游戏菜单选择**退出**或**退出到桌面**。需要时也可以打开 **Steam**，选中正在运行的游戏，使用退出选项。等 Steam 重新显示 **开始游戏（Play）**，并确认 Steam 云同步已完成，再换设备或关闭 iDeck。本地存档请另外备份。

如果提示上次游戏没有完全退出，请在 App 切换器中彻底关闭 iDeck 后重新打开。已发布的 810 中，关闭按钮可能仍写着 **Close DroidDeck**。更新后的源码构建会显示 **Close iDeck**。两者都会关闭 iDeck。

## 下次打开 iDeck

彻底关闭 iDeck 后需要重新启用 JIT。如果 Setup 提示连接，请重新连接 LocalDevVPN，回到 Setup 点 **Check again**。选 **Enable JIT**，再点 **Launch Steam Big Picture**。

在悬浮面板的 **Settings** 中打开 **Start Steam automatically**，下次启动时，其他检查通过后，iDeck 会尝试自动启用 JIT 并打开 Steam。Setup 里的 **Advanced options** → **Open Big Picture automatically next time** 是同一个开关。

## 反馈问题

在 Setup 打开 **Advanced options** → **Runtime diagnostics**。到 [iDeck 问题页](https://github.com/kuscholar/iDeck/issues) 反馈时，请写明 iPhone 型号、iOS 版本、构建号、游戏名、输入方式和最后正常完成的一步，并说明 Steam 是否重新显示 **开始游戏（Play）**。只分享相关且已脱敏的文字，请勿上传账号信息、配对文件、设备标识或存档。
