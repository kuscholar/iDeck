[English](README.md) · [简体中文](README.zh-CN.md)

<p align="center">
  <img src="docs/assets/ideck/icon.png" width="124" alt="iDeck">
</p>
<h1 align="center">iDeck</h1>
<p align="center"><strong>在 iPhone 上打开 Steam 大屏幕模式，玩兼容的 Windows 游戏</strong></p>
<p align="center">
  <a href="https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1">Beta 1 · Build 811</a> ·
  <a href="https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build811.ipa"><strong>下载 IPA</strong></a> ·
  <a href="https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SHA256SUMS">SHA-256 校验值</a>
</p>
<p align="center">
  <a href="https://discord.gg/KUjM7fkshY"><img src="https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fdiscord.com%2Fapi%2Fv10%2Finvites%2FKUjM7fkshY%3Fwith_counts%3Dtrue&amp;query=%24.approximate_presence_count&amp;suffix=%20online&amp;label=Discord&amp;logo=discord&amp;logoColor=white&amp;color=5865F2" alt="加入 iDeck Discord 社区"></a>
</p>

iDeck 让 Steam 大屏幕模式直接在手机上运行。你可以在 Steam 里登录账号、打开游戏库，用触屏或手柄玩游戏。游戏在本机运行，无需另一台电脑串流。

**[安装与签名](docs/INSTALL_IPA.zh-CN.md) · [首次设置与 JIT](docs/GETTING_STARTED.zh-CN.md) · [游戏操作、存档与退出](docs/USAGE.zh-CN.md) · [从源码构建](docs/BUILDING.zh-CN.md)**

## 安装前先确认

- **iPhone 需要 iOS 27 或更高版本。** 使用支持调试和提高内存上限（Increased Memory Limit）的开发签名，保留并同时签名 `Unlock.appex` 扩展。请将 iDeck 作为独立应用安装，LiveContainer 无法启动这个扩展。
- **先确认本机 VPN 可用。** Beta 1 通过 LocalDevVPN 连接这台 iPhone 的开发者服务。已安装的用户请保留它。2026 年 12 月 31 日核对时，811 内置的 App Store 链接返回 404。没有[可用的本机隧道](docs/GETTING_STARTED.zh-CN.md#2-连接-localdevvpn)，就无法继续启用 JIT。
- **正在测试 Beta 2（Build 812）？** 开发版新增[本机 VPN 设置](docs/GETTING_STARTED.zh-CN.md#beta-2-的-vpn-设置)，推荐在 Wi-Fi 下使用 WireGuard，也可选择 Clash Mi、Clash Meta 或已安装的 LocalDevVPN。上方下载链接仍为 811。
- **还在用 Alpha？** 保留旧应用，等 Steam 云同步完成，另行备份本地存档。有空余签名名额时，给 Beta 1 使用不同的应用标识，和 Alpha 并排安装。游戏、登录状态和存档不会自动迁移，删除旧应用可能丢失本地数据。

## 从首次打开到进入游戏

签名安装后打开 iDeck，按 **Set up and play** 中高亮的卡片操作。已打勾的步骤可以跳过。

| 步骤 | 操作 |
| --- | --- |
| 1 · 安装 Steam | 点 **Install Steam**。让 iDeck 保持在前台，等待它准备内置的 Windows 运行库并从 Valve 下载 Steam。 |
| 2 · 连接 LocalDevVPN | 连接本机隧道后回到 iDeck。如果还没打勾，点 **Check again**。 |
| 3 · 配对这台 iPhone | 点 **Pair in iDeck**，允许访问本地网络。前往 **设置 → 隐私与安全性 → 开发者模式**，选择[设置页提示的配对名称](docs/GETTING_STARTED.zh-CN.md#3-配对这台-iphone)，确认后回到 iDeck。 |
| 4 · 启用 JIT | 点 **Enable JIT**，让 iDeck 保持在前台，直到 **Launch Steam Big Picture** 可以点击。彻底关闭应用后，下次打开要重新启用 JIT。 |

将手机转为横屏，点 **Launch Steam Big Picture**，在 Steam 内登录。进入**库（Library）**，选择游戏，点**安装（Install）**，完成后点**开始游戏（Play）**。轻点悬浮手柄图标即可打开 Steam 菜单、键盘或触控手柄。在游戏内存档并正常退出，等 **Play** 恢复且云同步完成后再换设备。

卡在某一步时，打开 **Advanced options → Runtime diagnostics**，对照[常见问题](docs/GETTING_STARTED.zh-CN.md#常见问题)排查。手柄布局、返回 Steam 和下次启动见[游戏使用教程](docs/USAGE.zh-CN.md)。

## Beta 1 的变化

[原生 Steam 后端](docs/IDECK.md)通过 iOS 兼容层运行 Valve 的 Mac 版 Steam。兼容的 Windows 游戏使用以 Madeira 为基础的运行库，结合 Wine、FEX 和图形转换在本机运行。画面跟随当前窗口尺寸调整。iDeck 的触控手柄沿用 18 个控件的布局，另有四个可选背键。

兼容性取决于具体游戏。在运行 iOS 27 的 iPhone 15 Pro Max 上，我们用 iLoader 和测试用应用标识全新安装了 811，验证了配对、JIT 和 Steam 大屏主页。尚未验证使用公开包原标识安装或连续五轮游戏。详见[发行说明](BUILD-811.md)。

<details>
<summary>早期实验版演示 · 横屏，1.5 倍速</summary>

<img src="docs/assets/ideck/demo-landscape-ccw90-1.5x.gif" width="831" alt="早期 iDeck 在 iPhone 上打开 Steam 并启动 PC 游戏">

[Alpha 8 发布页](https://github.com/kuscholar/iDeck/releases/tag/v0.1.3-alpha.8) · [旧版 Steam64 设置说明](docs/STEAM64_SETUP.md)

</details>

## 问题反馈

[提交 Issue](https://github.com/kuscholar/iDeck/issues/new) 时，请写明 iPhone 型号、iOS 版本、iDeck 构建号、签名工具、最后成功的一步和报错原文。请遮挡账号和设备标识，切勿上传密码、Steam Guard 验证码、配对文件、签名描述文件或令牌。

iDeck 是我利用业余时间独立维护的项目。欢迎加入 [iDeck Discord 社区](https://discord.gg/KUjM7fkshY) 交流，能复现的问题建议在 GitHub 留下记录。参与开发请阅读[贡献指南](CONTRIBUTING.md)。

## 源码与致谢

构建本版请先看 [Beta 1 构建指南](docs/BUILDING.zh-CN.md)、[发布标签对应的源码](https://github.com/kuscholar/iDeck/tree/v0.2.0-beta.1)和[源码、重链接材料及许可证下载](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1)。

感谢 **Kurt Himebauch 和 [DroidDeck-iOS 贡献者](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb)**。Beta 1 使用了他们的宿主程序、配对助手、Steam 集成、手柄输入传输和 Windows 运行库。感谢 **Will Faust 与 [Madeira 贡献者](https://github.com/willfaust/Madeira)** 构建底层 iOS 运行环境，也感谢 Wine、FEX、DXMT、Mesa、Proton 和 idevice 的贡献者。

[完整致谢](CREDITS.md) · [源码来源与修改记录](app/NativeSteam/PROVENANCE.md) · [第三方声明](THIRD-PARTY-NOTICES.md) · [组件许可](app/NativeSteam/Notices/README.md)

iDeck 自行编写的新增部分采用 [GPL-3.0-or-later](COPYING)。[Madeira Converter Exception](LICENSE-EXCEPTION.md) 仅适用于权利人已授予例外的部分。上游组件保留各自许可。分发二进制前请阅读[分发说明](docs/DISTRIBUTION.md)。

Steam、SteamOS 和 Steam Deck 为 Valve 商标。iPhone、iPad、iOS 和 Metal 为 Apple 商标。iDeck 独立维护，与 Valve、Apple、Madeira 和 DroidDeck 均无隶属关系。
