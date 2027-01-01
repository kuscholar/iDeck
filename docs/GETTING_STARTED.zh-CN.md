# 首次设置与 JIT · Beta 1

[English](GETTING_STARTED.md) · [安装 IPA](INSTALL_IPA.zh-CN.md) · [进入游戏](USAGE.zh-CN.md) · [从源码构建](BUILDING.zh-CN.md)

本教程适用于直接安装在 iOS 27 或更高版本 iPhone 上的 **iDeck 0.2.0 Beta 1（Build 811）**。打开 **Set up and play**，从标记为 **Next** 的卡片开始。切回 iDeck 后会自动检查，点 **Check again** 也能手动刷新。刷新只检查当前状态，不会开始下载或切换 VPN。

> **Beta 2（Build 812）仍在开发中。** 使用 812 时，第 2 步请按 [Beta 2 的 VPN 设置](#beta-2-的-vpn-设置)操作。已发布的 811 没有导出配置功能。

## 1. 安装 Steam

1. 连接 Wi-Fi，为 Steam 和想玩的游戏预留空间。IPA 的大小只包括 iDeck 和内置运行库。
2. 点 **Install Steam**，保持 iDeck 在前台。它会准备 Windows 兼容文件，从 Valve 下载 Steam 客户端和浏览器组件，并校验文件。
3. 等第一张卡片打勾。需要中断时点 **Cancel installation**，等停止后再点 **Install Steam** 即可重试。已通过校验的下载包可以复用。

第一步已经打勾就可以跳过。旧版 Alpha 的数据保存在另一个应用容器里。确认本地存档都有备份之前，请保留旧应用。

## 2. 连接 LocalDevVPN

**建议在侧载前先确认这一步。** Build 811 会打开 LocalDevVPN，或尝试跳转到[应用内置的 App Store 链接](https://github.com/kuscholar/iDeck/blob/v0.2.0-beta.1/app/NativeSteam/Launcher.swift#L18-L39)。2026 年 12 月 31 日核对时，该链接返回 404。[LocalDevVPN 作者](https://github.com/jkcoxson/LocalDevVPN#download)确认应用已下架。已有安装请保留，之前下载过的用户可在 App Store 已购项目中重新下载。如果没有可用的本机隧道，你可以安装 iDeck，但无法完成本版的启动设置。

1. 点 **Connect LocalDevVPN**。如果没有自动连接，在 LocalDevVPN 里点 **Connect**。只批准你认识的 VPN 配置，切换时当前的 VPN 可能会断开。
2. 回到 iDeck，等它自动检查。如果仍停在这一步，点 **Check again**。
3. 连接卡片打勾后，直接前往[第 3 步](#3-配对这台-iphone)。配对和启用 JIT 期间保持连接。

**已经在用其他本机隧道？** 先在对应应用里连接，再回 iDeck 点 **Check again**。如果这一步已打勾，可以跳过打开 LocalDevVPN 的操作。状态栏显示 VPN 图标，只表示 VPN 已连接，仍需确认 iDeck 能访问本机开发者服务。

<details>
<summary>811 怎样判断连接是否可用</summary>

[连接检查](https://github.com/kuscholar/iDeck/blob/v0.2.0-beta.1/app/Madeira/JITNetwork.swift#L33-L52)要求通往 `10.7.0.1` 的 VPN 接口具有 `10.7.x.x` 本地地址，然后会[尝试连接 TCP 端口 62078](https://github.com/kuscholar/iDeck/blob/v0.2.0-beta.1/app/Madeira/JITNetwork.swift#L104-L132)。[配对助手](https://github.com/kuscholar/iDeck/blob/v0.2.0-beta.1/app/NativeSteam/Unlock.m#L122-L129)还需要单独发现本机开发者服务端口。因此连接检查通过后，JIT 仍可能失败。这些检查在手机本地完成，无需设置路由器端口转发。尚未在 811 上验证其他 VPN 应用能否替代 LocalDevVPN。

</details>

## Beta 2 的 VPN 设置

在 812 上可以先准备配置，保持当前 VPN 连接。安装 Steam 前，或 **Connect a local VPN** 已显示 **Done** 时，点该卡片上的 **VPN profiles**，导出文件后点 **Close**。勾选状态反映的是当前连接。切换 VPN 后，返回 Setup 点 **Check again** 重新验证。

仅适用于 **Build 812**。在 **Connect a local VPN** 卡片上点 **Set up local VPN**，从下面三种方式中选一种。切换时当前 VPN 可能断开，请先记下正在使用的 VPN 和配置。

### 在 Wi-Fi 下使用 WireGuard（推荐）

1. 连接 Wi-Fi，安装 [WireGuard](https://apps.apple.com/app/wireguard/id1441195209)。如果已从当前安装的 iDeck 导入隧道，直接启用它并[检查连接](#检查连接)。
2. 点 **Export iDeck.conf**，只在这台 iPhone 上用 WireGuard 打开。**文件含私钥**，请勿上传到云盘、发给他人或附在问题报告里。
3. 如果分享菜单没有 WireGuard，选**存储到“文件” → 我的 iPhone**。打开 WireGuard，点 **+** 从“文件”导入，导入后删除刚才保存的副本。
4. 允许添加 VPN 配置，在 WireGuard 中打开 **iDeck** 隧道。

### Clash Mi 或 Clash Meta

点 **Export iDeck.yaml** 并存到“文件”。在任一客户端中作为**新配置**导入，保留原配置。选中它，启动 VPN（TUN）。此配置使用 `MATCH,DIRECT`，普通网络流量可能会绕过原代理直连。需要持续使用原代理时，请勿切换。

### 已安装 LocalDevVPN

点 **Connect LocalDevVPN**，按提示在应用里连接。请保留已有安装。

### 检查连接

回到 iDeck 等几秒，必要时点 **Check again**。导出配置或出现 VPN 图标后，iDeck 仍会在启用 JIT 前[检查 VPN 路由并尝试连接本机服务](JIT.md#native-steam)。卡片一直没打勾时，先核对已启用的隧道或 TUN 配置，再看 **Advanced options → Runtime diagnostics** 里的 **Device connection**。

[配对](#3-配对这台-iphone)和 **Enable JIT** 期间保持连接。JIT 就绪后，可按需手动切回原 VPN 和原配置。下次启用 JIT 前再连接 iDeck 使用的隧道。

## 3. 配对这台 iPhone

1. 点 **Pair in iDeck**，允许 iDeck 访问**本地网络**。如果 iOS 自动打开了“设置”，直接在里面继续。
2. 前往**设置 → 隐私与安全性 → 开发者模式**，点 **Pair with iDeck**。若设置页已显示配对完成，请保留已有配对。
3. 在这台 iPhone 上确认配对。如果要求输入锁屏密码，只在 iOS 系统提示里输入。回到 iDeck，查看配对卡片是否打勾。

一般只需配对一次。已有配对能用时，即使系统仍显示旧名称也请保留。首次允许本地网络访问后，如果找不到配对选项，就先回到 iDeck，等当前尝试结束，再点 **Pair in iDeck**。要先在 iDeck 里发起配对，系统设置里才会显示对应的选项。

## 4. 启用 JIT 并打开 Steam

1. 查看 **Automatic device checks**。如果签名或浏览器地址空间检查未通过，先按下表处理。
2. 点 **Enable JIT**，保持 iDeck 在前台。助手可能需要联网准备 Apple 开发者镜像。等到出现 **JIT is ready** 或卡片打勾。
3. 将手机转为横屏，点 **Launch Steam Big Picture**。Steam 打开之前不要切到后台。
4. 在 Steam 内登录并自行完成 Steam Guard 验证。接下来请看[游戏库、触控手柄与退出游戏](USAGE.zh-CN.md)。

**下次打开时**，跳过已经打勾的步骤即可。应用进程结束后，先按需重新连接本机隧道，再启用 JIT。想自动启动可以打开 **Advanced options → Open Big Picture automatically next time**。它从下次冷启动开始生效，仍需先完成尚未通过的检查。

## 常见问题

等当前操作结束，打开 **Advanced options → Runtime diagnostics**，确认顶部显示 Beta 1 的 `iDeck 811 · Native Steam` 或开发版的 `iDeck 812 · Native Steam`。如果按钮写着 **Install Steam64**，请看[早期版本说明](STEAM64_SETUP.md)。

| 看到的现象 | 处理方法 |
| --- | --- |
| `Signing: check profile and extension` | [重新签名应用和 Unlock 扩展](INSTALL_IPA.zh-CN.md)，保留开发调试权限和提高内存上限的权限。已有 Beta 时，保持原来的应用标识。 |
| `Browser address space: unavailable` | 从多任务界面彻底关闭 iDeck 再打开。如果每次都失败，反馈机型、系统版本和签名方式。重装 Steam 无法解决地址空间问题。 |
| 下载或校验失败 | 检查剩余空间以及网络能否访问 Valve，再点 **Install Steam**。如果提示现有 Windows 文件与清单不符，保留原文件并反馈完整报错。 |
| 连接卡片一直没打勾 | 连上 Wi-Fi，检查当前生效的 VPN，点 **Check again**。请对照 [811](#2-连接-localdevvpn) 或 [812](#beta-2-的-vpn-设置) 的步骤检查。 |
| 找不到配对入口、配对超时或配对被拒绝 | 开启**设置 → App → iDeck → 本地网络**，确认开发者模式已开启，然后回到 iDeck 重新发起配对。 |
| 开发者镜像不可用 | 检查网络后再点 **Enable JIT**。如果提示助手超时，请先彻底关闭并重新打开 iDeck。 |
| Steam 要求横屏或启动停住 | 允许屏幕旋转，将手机横过来，让 iDeck 保持在前台。若提示重新打开，请彻底关闭 iDeck，重新打开并启用 JIT。 |

[提交问题](https://github.com/kuscholar/iDeck/issues/new)时，请写明最后完成的一步并附脱敏诊断信息。请勿上传描述文件、配对记录、设备 ID、密码、Steam Guard 验证码或账号信息。
