# iDeck Next 实验记录

2026-12-30 更新。独立原生 Steam 目标已经接入 iDeck Setup。详见[Build 810 技术记录](NATIVE_STEAM_BETA.md)。以下保留 2026-12-27 起的选型与历史基线，不能当作新版测试结果。

## 可重现的输入

| 项目 | 对应源码 | 公开 IPA 字节数 | 重签前 SHA-256 |
|---|---|---:|---|
| [DroidDeck 0.3.22](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb) / 131 | 59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb | 5392034 | a6b764f321ca0d1e39014d68f5d76b2f9b07f8613f62c77003fc7845451e79eb |
| [iDeck Alpha 8](https://github.com/kuscholar/iDeck/releases/tag/v0.1.3-alpha.8) / 793 | c6b1ff207347bb422c1c2ae1540b77ce186c77f4 | 173289418 | 50547094c1651f83c237225eaba35c21db481f500255b4ffe6d6765b9de674ea |

DroidDeck 的 [Windows 包清单](https://gitlab.com/droiddeck/DroidDeck-iOS/-/blob/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb/app/windows-pack.json)另列 55,420,218 字节。两套应用都要下载 Valve 组件。IPA 大小不能用来估算安装后的总空间、运行内存或加载速度。
