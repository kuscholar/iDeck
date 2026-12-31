# 构建 iDeck

[English](BUILDING.md) · [Beta 1 发布页](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) · [源码与依赖清单][sources]

## Beta 1 · Build 810

原生源码包用于构建 iDeck 主程序、Unlock 扩展、显示层和 Mac 兼容库。
以下步骤沿用已发布 IPA 中的 154 个 Windows 运行文件。Steam 由应用在首次设置时单独下载。
本页依据发布附件中的说明和脚本整理，尚未验证在全新环境中从头构建，也未确认能生成逐字节相同的 IPA。

使用 Apple 芯片的 Mac，安装 Xcode、Git、Bash、Python 3.9+，并为 Rust 安装
`aarch64-apple-ios` 目标。参考环境使用 iPhoneOS SDK 27.2、Rust 和 Cargo 1.99.1。
源码包、工作目录和用户主目录的路径都应避免空格。

### 构建和组装应用

在仓库外新建一个空目录，下载[原生源码包][kit]、[Build 810 IPA][ipa] 和
[SHA256SUMS][sums] 到这个目录。GitHub 自动生成的源码归档缺少套件中的嵌套源码包和脚本。
在下载目录打开终端，将下方的示例标识符换成自己可用的 Bundle ID。

```bash
set -eu
BASE=$(pwd -P)
NAME=iDeck-0.2.0-build810
KIT="$BASE/$NAME-native-sources"
WORK="$BASE/work810"
BUNDLE=org.example.ideck810

for file in "$NAME-native-sources.tar.gz" "$NAME.ipa"; do
    grep -F "  $file" SHA256SUMS | shasum -a 256 -c -
done
tar -xzf "$NAME-native-sources.tar.gz"
cd "$KIT"
bash unpack.sh "$WORK"
bash rebuild.sh "$WORK"
unzip -p "$BASE/$NAME.ipa" Payload/iDeck.app/DuoWindows.zip > "$WORK/DuoWindows.zip"
bash assemble.sh "$WORK" "$WORK/DuoWindows.zip" "$BUNDLE"
```

- 让 `unpack.sh` 创建 `WORK`。它要求目录尚不存在，且位于套件之外。
  若要修改 iDeck，解包后先暂停，按照套件的 `MODIFY.md` 编辑 `$WORK/iDeck`。
  校验器会检查整个 `$WORK/DroidDeck-iOS`，请避免产生 `.DS_Store` 等额外文件。
- 每次构建用新的工作目录。若源码未改动，可在签名前执行
  `(cd "$WORK" && shasum -a 256 -c "$KIT/REFERENCE.sha256")`，比对四个链接产物。
- `assemble.sh` 输出 `$WORK/assembled/Payload/iDeck.app`。
  按套件的 `PACKAGING.md` 生成 IPA 或签署开发副本。主程序和 `.JITHelper`
  扩展需要一起签名，主程序需要 Increased Memory Limit 权限。真机设置见[安装说明](INSTALL_IPA.zh-CN.md)。

### 单独重建 Windows 运行库

先读 [Wine 构建包][wine] 中的 `README.md` 和[源码指南][sources]。
准备区分大小写的文件系统以及 Linux amd64 和 Docker 环境，下载[运行库源码][runtime]、
[组件补件][components]和[固定版本输入清单][inputs]。运行库源码是未压缩的 `.tar`，
解压到空目录后，将 `R` 设为另一个新目录的绝对路径，在解压目录运行
`sh reproduce.sh "$R"` 还原源码。重新链接生成的 `libwindows.dylib`
要搭配同次生成的 `windows.state`。上面的应用组装步骤保留这两个原版文件。

[早期 Madeira 构建记录](BUILDING.md#earlier-madeira-build-record)仅供查阅历史版本。

[kit]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810-native-sources.tar.gz
[ipa]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810.ipa
[sums]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SHA256SUMS
[sources]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SOURCE-ACCESS.md
[wine]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810-wine-recipes.tar.gz
[runtime]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810-runtime-source.tar
[components]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810-components.tar.gz
[inputs]: https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/iDeck-0.2.0-build810-upstream-inputs.tsv
