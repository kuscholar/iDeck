# 安装 iDeck 0.2.0 Beta 1 · Build 811

[English](INSTALL_IPA.md) · [Beta 1 发布页](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) · [早期 Alpha 安装指南](INSTALL_IPA_ALPHA8.md)

准备一台运行 **iOS 27 或更高版本的 iPhone**、一台电脑和一根 USB 数据线。请将 iDeck 直接安装到手机上。**不支持 LiveContainer**，因为 iOS 无法在其中注册 iDeck 内置的 Unlock 扩展。

> **安装前请注意** · 我们核对时无法打开 LocalDevVPN 的 App Store 页面。已经安装的用户请保留现有副本。还没安装的用户请先看[本机隧道与 JIT 要求](GETTING_STARTED.zh-CN.md#2-连接-localdevvpn)。没有隧道也能进入设置页，但启动 Steam 前需要连通手机的开发者服务。
>
> **Beta 2（Build 812）仍在开发中。** 下方的下载和校验值只适用于 811。如果手上是 812，第 2 步请看[本机 VPN 设置](GETTING_STARTED.zh-CN.md#beta-2-的-vpn-设置)。新用户可以在 Wi-Fi 下选择 WireGuard，无需安装 LocalDevVPN。

## 保留现有安装和存档

**从 810 更新时**，请先备份存档，沿用原签名账号、团队和最终应用标识覆盖安装。已有配对可用时无需重新配对。

- **从 Alpha 8 迁移**时，先退出游戏，等 Steam 云同步完成，再把本地存档备份到 iDeck 之外，尤其要备份不支持云存档的游戏。保留 Alpha，确认账号还有可用的签名安装名额。Beta 使用独立的应用标识，不会自动迁移 Alpha 的登录状态、游戏或存档。如果签名工具提示覆盖 Alpha 或卸载现有应用，请取消。
- **给 Beta 续签**时，沿用原来的签名账号、团队和最终应用标识，直接覆盖安装现有 Beta。[Apple 个人团队的限制](https://developer.apple.com/help/account/basics/about-your-developer-account/)包括每台设备最多安装三个开发签名应用，描述文件有效期为七天。建议提前续签。

## 下载并校验

下载 [iDeck-0.2.0-build811.ipa](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build811.ipa) 和 [SHA256SUMS](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SHA256SUMS)。IPA 大小为 61,517,337 字节，已包含 Windows 兼容文件。Steam 会在后续设置时下载。安装时无需下载源码包。

签名前，在下载目录里按电脑系统选择一条命令，计算原始 IPA 的 SHA-256。

| 系统 | 命令 |
|---|---|
| macOS 终端 | `shasum -a 256 iDeck-0.2.0-build811.ipa` |
| Windows PowerShell | `Get-FileHash .\iDeck-0.2.0-build811.ipa -Algorithm SHA256` |
| Linux 终端 | `sha256sum iDeck-0.2.0-build811.ipa` |

校验值应与下方一致，字母大小写不影响比较。如果不一致，请从发布页重新下载。

```text
f6b4dc09dce16419c53de84df1da374e3e8425e0ccd6ed0b92a4d215a92b5c9d
```

## 通过 USB 签名并安装

发布的 IPA 仅有临时签名，不含设备描述文件。签名工具需要为你的手机一并签署主应用、内嵌动态库和 **Unlock.appex** 扩展。使用允许调试的开发签名（`get-task-allow`），主应用还需要 [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) 权限。

1. 在电脑上安装 [iloader](https://iloader.app/)。按[官方说明](https://github.com/nab138/iloader#how-to-use)准备系统依赖，Windows 用户还需要安装 iTunes。
2. 用 USB 数据线连接 iPhone 并解锁。手机提示时点 **信任**，输入设备密码。打开 iloader，选中正确的手机，用自己的 Apple 账户登录。
3. 点 **Import IPA**，选择校验过的 IPA。如果出现相关选项，保留扩展并启用 **Increased Memory Limit**。等待签名和安装完成。如果工具要求撤销证书，先确认哪些其他应用正在使用这些证书。
4. 如果 iOS 提示开发者未受信任，打开 **设置 → 通用 → VPN 与设备管理**，在 **开发者 App** 下选择自己的账号，按提示完成信任。
5. 打开 **设置 → 隐私与安全性 → 开发者模式**。按提示重启，解锁后确认启用。如果找不到开关，先完成手机和电脑的配对。详见 [Apple 开发者模式说明](https://developer.apple.com/documentation/xcode/enabling-developer-mode-on-a-device)。

## 首次打开

打开 iDeck，找到 **Set up and play**，第一步应为 **Install Steam**。展开 **Advanced options → Runtime diagnostics**，确认显示 `iDeck 811 · Native Steam`、`Signing: OK` 和 `Browser address space: OK`。

| 遇到的问题 | 处理方式 |
|---|---|
| 电脑找不到手机或安装失败 | 解锁手机，重新连接 USB 并确认信任。检查手机剩余空间、签名名额和描述文件有效期。保留现有应用。 |
| `Signing: check profile and extension` | 用支持所需权限的工具重新签署原始 IPA，保留 Unlock 扩展和主应用的内存权限。手动签名请核对[描述文件要求](../tools/resign-app.py)。发布包的主应用和扩展标识分别是 `com.kuscholar.ideck.native` 和 `com.kuscholar.ideck.native.JITHelper`。 |
| `Browser address space: unavailable` | 从后台彻底退出 iDeck 后重新打开。若仍有提示，请记录手机型号、iOS 版本和诊断信息，保留应用数据。 |

在运行 iOS 27 的 iPhone 15 Pro Max 上，我们用 iLoader 和测试用应用标识全新安装了 811，验证了配对、JIT 和 Steam 大屏主页。尚未验证使用公开包原标识安装或连续五轮游戏。

**下一步** · [安装 Steam、配对手机并启用 JIT](GETTING_STARTED.zh-CN.md) · [游戏操作指南](USAGE.zh-CN.md)
