# 关于 7zSFX 中文版

## 缘起

本项目源自 [OlegScherbakov/7zSFX](https://github.com/OlegScherbakov/7zSFX)。上游最后更新于 2018 年，最新模块为 **7zSD 1.7.0 build 3900**，底层基于 7-Zip 15.14。它功能强大但长期未维护：界面和帮助以英文/俄文为主，构建脚本依赖作者本机的 `S:\Develop` 目录，老版本 MSVC 才能编译。

本分支希望让这个经典模块继续可用：先完整中文化并保持原有功能，再用现代工具链和 GitHub Actions 把它“编译出来、发布出去”。

## 我们做了什么

### 阶段 1（已完成）

- 把 `sources/langstrs.cpp` 中约 45 条界面字符串从俄文完整翻译为简体中文，界面语言 ID 改为 `0x804`
- `GetLanguageString()` 改为按 UTF-8 解码；对话框资源改用 UTF-8 代码页并移除 MFC 依赖
- 帮助站点全部页面（配置、参数、前缀、开关、示例、图标、历史、下载等）中文化，并补齐样式、脚本和截图资源
- 移除构建脚本中的作者本地路径，适配现代 MSVC：修正旧 Mac 换行、CRT 库路径、`extern "C"` 签名冲突与 AES 符号重复定义
- 建立 CI：x86 / x64 矩阵各构建 6 种模块，push 上传 artifacts，推送 `v*` tag 自动创建 Release

### 阶段 2（已完成）

- 底层解压内核整体升级为官方 [7-Zip 26.06](https://www.7-zip.org/)（2026-11-07 发布），仓库内 `7-Zip/` 源码树替换为官方 26.06 版
- 完成 7zSfxMod 源码对新版 7-Zip API 的移植：COM 宏兼容层（`Z7_COM_UNKNOWN_IMP_*`、手工定义 `IArchiveOpenCallback`）、单 IID 编译单元（`sources/Guids.cpp`）、补齐上游已移动的 `MultiStream`/`CWrappers`、`UString` ASCII 接口与 `COutFileStream` 新 API 适配、LZMA2 解码采用 `Z7_ST` 单线程路径（SFX 解压本为单线程）等
- CI 全量构建 12 个模块（x86 / x64 × 6 变体）全部通过，并对 LZMA / LZMA2 / Deflate / PPMd / All / Dialogs 变体完成实际解压功能测试（含中文名文件、空文件、二进制完整性校验；Deflate/PPMd 按 `-mhc=off` 场景）
- 模块版本升为 **2.0.2606.0001**（2.0 大版本 / 2606 对应 7-Zip 内核 / 0001 迭代号）；配置文件格式与用法保持完全兼容
- v2.0.2606.0001：新增 `7zsd_LZMA2_Dialogs`（LZMA2 + 附加对话框）；移除 Deflate / PPMd 专用模块（遗留方法，须 `-mhc=off` 且仅比 LZMA2 变体小几 KB），变体收敛为 5 种 × 2 架构 = 10 个模块；`7zsd_All` 仍内含 Deflate/PPMd 解码器以兼容旧归档
- v2.0.2606.0002：建立**中/英双语构建体系**——同一份源码通过 `SFX_LANG_EN` 编译开关产出中文版（默认）与英文版（`_en` 后缀，始终英文界面）两个变体；Release 收敛为 `7zsd-cn-all.zip` / `7zsd-en-all.zip` 两个聚合包（模块 + 对应语言 CHM + 拆分器），不再单独发布 `.sfx` 文件

## 版本约定

- Release/tag 版本号体系为 `v<大版本>.<内核版本>.<迭代号>`：
  - 阶段 1 为 `v1.7.1514.3900`——**1514** 对应底层内核 7-Zip 15.14，**3900** 为上游 build 号；模块二进制内嵌版本信息沿用上游 1.7.0 build 3900，以表明功能基线
  - 阶段 2 为 `v2.0.2606.NNNN`——**2606** 对应内核 7-Zip 26.06，末段为迭代号，随迭代递增（当前模块版本 2.0.2606.0010）
- 当前 Release 一览：

| Release | 定位 |
|---|---|
| [`v2.0.2606.0010`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0010) | 主线最新（静态链接 CRT，消除 VCRUNTIME140/UCRT 依赖，裸机可运行） |
| [`v2.0.2606.0009`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0009) | 上一迭代（英文 CHM 补齐至与中文版完全一致：5 开关 + 3 前缀 + 4 新页 + MiscFlags=8 描述修正） |
| [`v2.0.2606.0008`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0008) | 修复 0007 命令行校验回归：-om 组合语法、-gf/-mf 多组序列；-bpt 负值；分卷流重开失败明确报错 |
| [`v2.0.2606.0007`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0007) | 上一迭代（系统性测试+全量优化；修复掩码/分卷/前置缺陷；29 项盲区测试） |
| [`v2.0.2606.0006`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0006) | 上一迭代（修复 delX/shcX 前缀传递、3 处内存/死锁高危；CHM 删 sfxtest 残留） |
| [`v2.0.2606.0005`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0005) | 上一迭代（整体代码清理；中英文档条目对齐；聚合包裸文件直发） |
| [`v2.0.2606.0001`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0001) | 迭代存档（10 模块 + 2.0 版中文 CHM + 拆分器，散装 .sfx） |
| [`v2.0.2606.0000`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0000) | 26.06 移植初始存档（14 模块，含已移除的 Deflate/PPMd） |
| [`v1.7.1514.3900`](https://github.com/superflq/7zSFX/releases/tag/v1.7.1514.3900) | 阶段 1 中文完整版（12 模块 + 1.7 版中文 CHM + 上游英文原版留档） |

> 编号演变：早期试发布 `v1.7.0-cn.1` 已删除；26.06 线的 `v2.0.0-cn.1` / `v2.0.0-cn.2` 已分别按新体系改号为 `v2.0.2606.0000` 并由 `v2.0.2606.0001` 取代。

## 与上游的关系

本项目是独立分支，**与 7-Zip 官方及原模块作者没有隶属关系**。我们保留上游版权声明与许可要求，所有本地化与构建适配均记录在 Git 历史和源码注释中。上游原始项目请见 <https://github.com/OlegScherbakov/7zSFX>。

## 许可摘要

- 7-Zip：Copyright (C) 1999-2026 Igor Pavlov（本仓库使用官方 26.06 源码）；LGPL-2.1-or-later
- 7zSD：Copyright (C) Oleg N. Scherbakov；LGPL
- `7-Zip/CPP/7zip/Compress/Rar*` 文件另受 unRAR 限制约束
- 本分支修改：Copyright (C) 2026 superflq contributors；LGPL-2.1-or-later

完整许可文本见 [`7-Zip/DOC/copying.txt`](7-Zip/DOC/copying.txt)、[`7-Zip/DOC/License.txt`](7-Zip/DOC/License.txt) 与 [`7-Zip/DOC/unRarLicense.txt`](7-Zip/DOC/unRarLicense.txt)。分发时请保留这些声明并遵守 LGPL 的源码提供义务。

## 参与

欢迎通过 Issue 反馈翻译、构建或兼容性问题，也欢迎 Pull Request 修正文档与代码。提交前请确保 Windows 本地构建或 GitHub Actions 构建通过。
