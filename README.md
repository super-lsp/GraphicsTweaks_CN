# GraphicsTweaks（画质调整）

在 Quest 版 Beat Saber 中解锁 PC 版画质设置。

> 本仓库是 [FrozenAlex/GraphicsTweaks](https://github.com/FrozenAlex/GraphicsTweaks) 的简体中文汉化版，
> 基于上游 `v0.1.13`，目标 **Beat Saber Quest 1.40.8（`1.40.8_7379`）**。
> 汉化：super-lsp。插件 id 保持 `graphicstweaks`。

## 功能

- 菜单/游戏分辨率、目标刷新率、注视点渲染（Foveation）
- 泛光（Bloom）、镜子、烟雾、抗锯齿、墙壁、冲击波粒子、烧灼痕迹
- 菜单/游戏冲击波、FPS 计数器、高级 FPS 计数器
- 色彩空间、GPU/CPU 性能等级
- 所有设置即时生效，配置自动保存

## 安装

Release 中的 `GraphicsTweaks.qmod` 通过 **QuestPatcher** 或 **MBF** 安装；
完整步骤（含没有电脑时使用 Android 手机 + MBF 的方法）见
[docs/安装说明.md](docs/安装说明.md)。

**注意：这是 Quest 一体机版 QMOD，不是 PC 版插件；游戏版本需为 1.40.8_7379。**
中文需要 Loqolizer / PolyglotInject 提供字体 fallback，否则可能显示方块。

## 构建

依赖 QPM、Android NDK 29.0.14206865、CMake、Ninja、PowerShell：

```bash
qpm restore
pwsh ./scripts/build.ps1
qpm qmod build
pwsh ./scripts/createqmod.ps1 GraphicsTweaks
```

## Credits

上游：FrozenAlex、Futuremappermydud；原项目基于 beatsaber-hook、Quest BSML 等。
汉化：super-lsp。
