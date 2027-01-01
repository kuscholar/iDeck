# iDeck Beta 1 原生 Steam 技术记录

[0.2.0 Beta 1（Build 811）](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) 基于 Alpha 8 提交 `c6b1ff2`。以下保留开发阶段的集成细节。安装发布版请看[安装教程](../INSTALL_IPA.zh-CN.md)与[首次设置](../GETTING_STARTED.zh-CN.md)。重建发布版请使用[配套源码和构建说明](../BUILDING.zh-CN.md)。旧目标仍使用 Steam64 路径。

## 运行方式

用户仍按 iDeck 的四步流程安装 Steam、连接 LocalDevVPN、在设备上配对、启用 JIT，然后点 Launch Steam Big Picture。自动打开默认关闭。运行诊断列出上游项目、提交、致谢和随包许可文件。811 通过 [Host.patch](../../app/NativeSteam/Host.patch) 将新的配对请求统一为 **iDeck**，保留已有的配对记录和组件致谢。

| 模块 | 负责的工作 |
| --- | --- |
| [共用 SwiftUI](../../app/Madeira/SteamUIExperiment.swift) 和 [状态适配](../../app/NativeSteam/Launcher.swift) | 编译时选择后端。共用步骤、检查、焦点和按钮，区分主动安装、取消、失败重试及下次自动启动。 |
| [场景](../../app/NativeSteam/Scene.m) 和 [运行时](../../app/NativeSteam/Runtime.m) | 绑定窗口，检查签名、虚拟地址空间和配对。先在后台准备共享文件，确认窗口横屏后移交 Steam。启动请求按代次核对，不能用旧回调结束下一次操作。 |
| [本机连接](../../app/NativeSteam/Unlock.m) | 复用 iDeck 本机 Bonjour 解析，拒绝不确定的结果。不读取 Documents/dev 的端口覆盖，不在配对被拒后主动删除记录。 |
| [安装器](../../app/NativeSteam/ValveUpdate.m) | 使用包内 Windows 资源，单独向 Valve 下载 Steam。校验后分阶段提交，保留可恢复的部分下载，保护 steamapps、userdata 和 config 等目录。 |
| [上游来源与版本](../../app/NativeSteam/PROVENANCE.md) | Steam 的 macOS ARM64 客户端、浏览器和兼容层在同一宿主内工作。Windows 游戏交给独立的 Wine 运行会话。810 构建时从固定版本源码重建 app.dylib、libMacShim.dylib 和 Unlock 扩展，着色器与固定源码一致。 |

旧 Madeira 目标没有链接原生后端。Beta 1 使用独立的原生目标，不读取 Alpha 8 的 Wine 前缀，也不迁移 Steam 登录、游戏库或存档。启动时仅对原版 131 运行库执行只读核验，154 个文件必须与包内清单逐项吻合。每个进程都重新验证。校验后只在当前进程短期复用，文件夹和版本标记的变化会使结果失效。同一文件被原位改写时可能到下次完整校验才会发现。

## Build 809 的悬浮菜单与 Duo 画面

[悬浮菜单](../../app/NativeSteam/Overlay.swift)沿用 iDeck 的浮动入口。轻点展开，拖动后吸附在左侧或右侧，记住相对高度，停靠时避开手柄按键。Steam 界面和游戏分别保存触控开关。菜单提供 Steam、键盘和快捷菜单，游戏在后台时显示 Resume。右侧触控板、背键和振动在二级设置里。[手柄布局](../../app/NativeSteam/iDeckPadLayout.h)和[按钮样式](../../app/NativeSteam/iDeckPadFaces.inc)依据 Alpha 8 的 iDeck Xbox 预设。默认 18 个控件，LT、LB 在左侧，RT、RB 在右侧，保留双摇杆、独立 L3 和 R3、方向键、彩色 ABXY 与中间的 SELECT 和 START。启用四个背键后共 22 个控件。只沿用上游的手柄输入传输，Steam 快捷操作与手持按键分开处理。

主机检查覆盖 336 组布局和触点行为。模拟器使用新手柄核验默认和背键模式。Build 810 已包含这次调整，设备原位升级后收到用户的正面反馈。在运行 iOS 27 的 iPhone 15 Pro Max 上，我们用 iLoader 和测试用应用标识全新安装了 811，验证了配对、JIT 和 Steam 大屏主页。尚未验证使用公开包原标识安装或连续五轮游戏。

808 在计算浏览器比例时从硬件屏幕尺寸里扣除了两侧安全区，又把页面等比放进实际窗口。两者比例不同时会留黑边。809 用[当前窗口](../../app/NativeSteam/Display.h)计算页面大小，窗口变化时同步调整画面和触点。只有控制按钮使用安全区。游戏默认分辨率按窗口比例选择，像素数不超过 1280 × 720。保留玩家为单款游戏设置的分辨率。游戏自己绘制的黑边仍可能存在。同一会话的浏览器逻辑尺寸固定，折叠切换后如有变形，重新启动 Steam 可按新比例计算。

## 开发时的本地构建记录

需要 macOS、Xcode 的 iOS 27 SDK、Rust 的 aarch64-apple-ios 目标和锁定依赖缓存。使用干净的 DroidDeck-iOS 检出和对应版本的依赖。公开发布版的输入和脚本见[源码包说明](../BUILDING.zh-CN.md)。依赖目录与输出均放在仓库外。该流程不能从公开仓库单独重建随包的第三方运行库。

- `UPSTREAM` 对应 DroidDeck-iOS 的 `59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb`。
- `SHIM` 是从相同版本及 SDL 3.4.22 构建的 libMacShim.dylib。对照旧版时可将 `--upstream "$UPSTREAM" --shim "$SHIM"` 换成 `--ipa "$DROID_IPA"`，使用原始 v0.3.22 IPA。
- `WINDOWS` 对应发布版 IPA 内的 `Payload/iDeck.app/DuoWindows.zip`，55,648,885 字节，SHA-256 为 `a4fcf05f1aa28f585224c4cca0ba4749f79b9ea4281cc597ac147d3f9fa0aa4c`。它与上游 ZIP 的归档哈希不同。也接受摘要为 `6a2cbeba77b752bae2e47dcc60096674d2b8cf9c8baff68ae6590c90aa4adc62` 的上游原始包，打包时重建相同的对照输入。
- `GUEST` 和 `OUT` 分别为显示库和宿主的私有构建目录，`STAGE` 为尚不存在的输出目录。使用独立的实验应用标识、开发签名主应用描述文件和对应的 .JITHelper 描述文件。用既有实验安装更新时，需匹配原签名组、设备、应用标识和容器。绝不能把稳定版或其他设备的标识直接用于覆盖安装。

```sh
tools/build-native-meter.sh "$UPSTREAM" "$GUEST"
tools/build-native-presentation.sh "$UPSTREAM" "$GUEST"
tools/build-native-steam.sh "$UPSTREAM" "$OUT"
python3 -B tools/package-native-steam.py --host "$OUT/build/iDeck" \
    --presentation "$GUEST/build/app.dylib" \
    --upstream "$UPSTREAM" --shim "$SHIM" --windows "$WINDOWS" --output "$STAGE" \
    --bundle "$NATIVE_BUNDLE" --build 811

APP="$STAGE/Payload/iDeck.app"
python3 -B tools/resign-app.py "$APP" --identity "$IDENTITY" \
    --keychain "$HOME/Library/Keychains/login.keychain-db" \
    --app-profile "$APP_PROFILE" --helper-profile "$HELPER_PROFILE" \
    --native-device "$TEST_DEVICE" --native-keychain-suffix "$ISOLATED_GROUP_SUFFIX"
codesign --verify --deep --strict "$APP"
ditto -c -k --norsrc --keepParent "$STAGE/Payload" "$STAGE/iDeck-Native-811.ipa"
```

Build 811 使用原版 131 的 154 个运行文件。打包时省略 `--relinked`，成品中的 DuoWindows.zip 必须匹配 `a4fcf05f1aa28f585224c4cca0ba4749f79b9ea4281cc597ac147d3f9fa0aa4c`。

### 其他实验版本的重链接

需要验证替换运行库时，先在独立目录核对输入，再执行以下命令。

```sh
(cd "$KIT" && shasum -a 256 -c SHA256SUMS)
python3 -B tools/relink-native-steam.py "$KIT" "$LINK_OUT"
(cd "$LINK_OUT" && shasum -a 256 -c SHA256SUMS)
```

仅在另建实验版本时，才在打包命令中增加 `--relinked "$LINK_OUT"`。这个参数要求同一次链接的 libwindows.dylib 和 windows.state 及其校验清单，生成新的运行库哈希和 154 项文件清单。使用全新容器测试。旧 131 运行库的文件不再与新清单相符，安装器会保留原有文件并报告不匹配。禁止在带有游戏或登录数据的容器上强行替换。

只打包 Payload。源文件、开发签名、设备标识、日志、签名 IPA、Steam 的程序和用户数据均不得作为公共测试附件上传。
