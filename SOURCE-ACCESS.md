# Build 810 source references

[Beta 1 source kits and checksums](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) · [Full source index](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SOURCE-ACCESS.md) · [Build guide](docs/BUILDING.md) · [中文构建指南](docs/BUILDING.zh-CN.md)

This repository contains the iDeck application changes and local build tools. It covers the application portion of the build. The original GitHub links in the credits record where the inputs came from.

The upstream project also provides [the exact revision on GitLab](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb). The GitLab project ID is 90847733. Use commit `59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb` for this build. The README, LICENSE, NOTICE.md, app/windows-pack.json and five Wine build files match the pinned checkout byte for byte.

- [Windows archive manifest](https://gitlab.com/droiddeck/DroidDeck-iOS/-/blob/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb/app/windows-pack.json)
- [Wine build scripts](https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb/wine)
- [Local packaging and source record](app/NativeSteam/PROVENANCE.md)
- [Individual notices](app/NativeSteam/Notices/README.md)

Build 810 preserves all 154 files from the original Windows archive. Omit the optional `--relinked` argument when assembling that exact configuration. The application snapshot and build recipes alone do not supply all corresponding runtime source and relink materials.
