# 7zSFX 中文版

[![Build 7zSFX Chinese Modules](https://github.com/superflq/7zSFX/actions/workflows/build.yml/badge.svg)](https://github.com/superflq/7zSFX/actions/workflows/build.yml)
[![License: LGPL-2.1-or-later](https://img.shields.io/badge/license-LGPL--2.1--or--later-blue.svg)](7-Zip/DOC/copying.txt)

**7zSD 1.7.0 build 3900** 的中文翻新分支：把上游的英文/俄文界面、资源与帮助文档完整中文化，并用 GitHub Actions 自动编译出可直接使用的 SFX 模块。阶段 2 起底层解压内核升级为 **7-Zip 26.06**（模块版本 2.0.2606.0010），并建立中/英双语构建体系。v2.0.2606.0005 完成整体代码清理：移除 SfxAPI/压缩配置/sfxtest 调试机制与死代码，删除上游遗留文件，中英文档条目对齐；v2.0.2606.0006 修复 delX/shcX 前缀传递失效及 3 处上游遗留的内存/死锁高危；v2.0.2606.0007 完成系统性测试与全量优化（33 项白盒修复 + 29 项盲区测试）；v2.0.2606.0008 修复 0007 命令行开关校验过度收紧的两处回归（-om 组合语法、-gf/-mf 多组序列）；v2.0.2606.0009 将英文 CHM 补齐至与中文版完全一致；v2.0.2606.0010 改为静态链接 CRT，模块不再依赖 VCRUNTIME140/UCRT，在未安装 VC++ 运行库的裸机 Windows 上可直接运行。

本项目不是 7-Zip 官方项目，也不替代官方 `7z.sfx`。

## 项目目标

| 阶段 | 状态 | 内容 |
| --- | --- | --- |
| 阶段 1 | 已完成 | 保持 build 3900 的功能与版本（底层 7-Zip 15.14），把源码字符串、对话框资源、帮助站点全部中文化；用现代 MSVC + GitHub Actions 重新构建（Release `v1.7.1514.3900`） |
| 阶段 2 | 已完成 | 底层内核整体升级为官方 [7-Zip 26.06](https://www.7-zip.org/)（2026-11-07 发布），完成 7zSfxMod 源码 API 移植并通过 CI 全量构建与功能测试；v2.0.2606.0002 起建立中/英双语构建体系（主线 Release `v2.0.2606.0010`） |

## 功能特性

- 配置文件驱动：`BeginPrompt` / `ExtractPath` / `ExtractDialog` / `FinishMessage` 等对话框可自由组合
- `RunProgram` 可顺序执行多个安装程序（exe / msi / reg / bat 等），支持 `hidcon`、`nowait`、`fmX` 等前缀
- `AutoInstall` / `AutoInstallX`：用命令行开关切换预定义安装场景，可做全静默安装
- 支持快捷方式创建（`Shortcut`）、特殊目录（`SfxFolderNN`）、分卷、密码（`SFX_CRYPTO`）等
- 界面提示与错误信息双语内置：**中文版**（默认，界面语言 ID `0x804`）与**英文版**（`_en` 后缀，始终英文界面）两个变体
- 每次 push 自动构建 **x86 / x64 × 5 种模块 × 中/英 = 20 个 `.sfx`**；打 `v*` tag 自动创建 Release，产物收敛为 `7zsd-cn-all.zip` / `7zsd-en-all.zip` 两个聚合包（模块 + 对应语言 CHM + 拆分器），不再单独发布 `.sfx` 文件

## 快速开始

从 [Releases](https://github.com/superflq/7zSFX/releases) 下载聚合包（模块、CHM 与拆分器都在里面）：

**Release 一览**（版本号体系 `v<大版本>.<内核版本>.<迭代号>`）：

| Release | 定位 |
|---|---|
| [`v2.0.2606.0010`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0010) | **主线最新**：静态链接 CRT（-MT + libcmt.lib，移除硬编码 _DLL 宏），彻底消除 VCRUNTIME140.dll / VCRUNTIME140_1.dll / UCRT 依赖，未装 VC++ 运行库的裸机可直接运行；两轮全量黑盒回归（functest2/3、EN、wb、delX、blind、命令行探针）全绿 |
| [`v2.0.2606.0009`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0009) | 上一迭代：英文 CHM 补齐至与中文版完全一致——新增 -mf/-p/-bpt/-sfxlang/-sfxelevation 五开关条目、x64:/x86:/waitall 三前缀条目、「模块变量」「CSIDL_* 常量」「配置文件的分段」「附加配置文件」四页并登记目录；修正 MiscFlags=8 描述；中文版同步修正 switches 中 MiscFlags=2/8 描述 |
| [`v2.0.2606.0008`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0008) | 多轮测试复审——修复 0007 命令行校验过度收紧的两处回归：-om 恢复 "2+8" 组合语法、-gf/-mf 恢复多组 [+-]数字 序列（如 -gf+256-8）；-bpt 支持负值；分卷流重开失败改为明确报错；CHM 注明 MiscFlags=2 已失效 |
| [`v2.0.2606.0007`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0007) | 上一迭代：系统性测试与全量优化——修复启动命令失败吞错、MiscFlags=32 掩码顺序、VolumeNameStyle=1 时序、2 处内存高危、2 处死锁/溢出；命令行解析失败退出码 32→4；新增 29 项盲区测试（累计 70+ 项） |
| [`v2.0.2606.0006`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0006) | 上一迭代：修复 delX/shcX 前缀传递失效（Delete/DeleteX、Shortcut/ShortcutX 模式）；修复语言字符串堆损坏、错误消息框栈溢出、解压对话框创建失败死锁；CHM 移除 sfxtest 残留条目 |
| [`v2.0.2606.0005`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0005) | 上一迭代：整体代码清理（移除 SfxAPI/压缩配置/sfxtest/死代码与上游遗留文件），英文 CHM 补全 11 个参数条目，中英文档对齐，聚合包裸文件直发 |
| [`v2.0.2606.0003`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0003) | 全功能测试（24 项）通过 |
| [`v2.0.2606.0001`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0001) | 上一迭代（10 模块 + 2.0 版中文 CHM + 拆分器，散装 .sfx） |
| [`v2.0.2606.0000`](https://github.com/superflq/7zSFX/releases/tag/v2.0.2606.0000) | 26.06 移植初始存档（14 模块，含已移除的 Deflate/PPMd） |
| [`v1.7.1514.3900`](https://github.com/superflq/7zSFX/releases/tag/v1.7.1514.3900) | 阶段 1 中文完整版（12 模块 + 1.7 版中文 CHM + 上游英文原版留档） |

从聚合包中取出模块后，按如下顺序拼接：

```bat
copy /b 7zsd_LZMA2_x86.sfx + config.txt + archive.7z installer.exe
```

配置文件示例：

```ini
;!@Install@!UTF-8!
Title="我的安装包"
BeginPrompt="是否继续安装？"
ExtractDialogText="正在解压，请稍候……"
RunProgram="setup.exe /s"
FinishMessage="安装完成"
;!@InstallEnd@!
```

完整参数、前缀、开关与示例见 [`docs/index.html`](docs/index.html)。

### 中文帮助文档（CHM）与拆分器

自 v2.0.2606.0005 起，CHM 与拆分器以**裸文件**随聚合包发布（不再嵌套 7z）：`7zsd-cn-all.zip` 内含中文 CHM（`7zSD_CN.chm`）与中文拆分器（`7ZSplit_CN.exe`）；`7zsd-en-all.zip` 内含英文 CHM（`7zSD_EN.chm`）与英文拆分器（`7ZSplit.exe`）。带 7z 外壳的历史版本存档仍可在 [`docs/files/`](docs/files/) 找到。

- **`7zsd_chm_200_2606_cn.7z`**：2.0 版模块帮助文档 CHM 的完整中文翻译，覆盖配置文件参数、变量、CSIDL 常量、命令行开关与使用示例，可离线查阅。配置参数与 1.7 版无变化，版本历史已同步至 2.0.2606.0010；自 0009 起**英文版 CHM 与中文版条目完全一致**。
- **`7zsd_chm_170_3900_en.7z`**：英文版 CHM（`7zSD_EN.chm`）。基线为上游英文文档存档（上游从未发布过 build 3900 英文 CHM），v2.0.2606.0005 起补全了中文版文档已有的 11 个参数条目（`ExecuteOnLoad`、`PreExtract`/`PreExtractX`、`ExtractMaskInclude`/`Exclude`、`VolumeNameStyle`、`MiscFlags`、`BeginPromptTimeout`、`PasswordTitle`/`PasswordText`、`WarningTitle`），中英文档条目现已对齐。
- **`7z_splitter_cn_1017.7z` / `7z_splitter_en_1017.7z`**：7z SFX 归档拆分器（0.2 build 1017）中文版 / 上游英文原版，可把拼接好的 SFX 安装包重新拆分为 SFX 模块、配置文件与 7z 归档三部分。

CHM 由上游俄语文档（7zsd_chm_170_3900_ru）翻译而来；拆分器为闭源小工具，通过二进制资源与字符串本地化实现中文界面。CHM 内部采用 GBK 编码（与上游俄语版使用 windows-1251 的做法一致），在简体中文 Windows 上双击即可正常显示标题、目录与正文。

### 模块一览与选型

所有模块均由同一份 `7zSfxMod` 源码按“内含解码器”裁剪编译而来，均内置 **AES-256 加密归档**（`SFX_CRYPTO`）与**分卷支持**（`SFX_VOLUMES`），并支持全部配置文件功能（RunProgram、GUIMode、环境变量等）。区别仅在于：

| 模块 | 内含解码器 | 归档头压缩（`-mhc=on`） | 附加对话框 | 典型用途 |
|---|---|---|---|---|
| `7zsd_LZMA` | Copy、BCJ/BCJ2、Delta、LZMA | ✅ 可用 | ✗ | LZMA1 专用模块，体积最小 |
| `7zsd_LZMA2` | 上述全部 **+ LZMA2** | ✅ 可用 | ✗ | **推荐**，7-Zip 现代默认压缩 |
| `7zsd_All` | LZMA、LZMA2、Deflate、PPMd 全部 | ✅ 可用 | ✗ | 万能模块，任意 7z 归档都能解 |
| `7zsd_LZMA_Dialogs` | 同 `7zsd_LZMA` | ✅ 可用 | ✅ | LZMA + 附加交互对话框 |
| `7zsd_LZMA2_Dialogs` | 同 `7zsd_LZMA2` | ✅ 可用 | ✅ | **推荐** LZMA2 + 附加交互对话框 |

选型建议：

- **新项目首选 `7zsd_LZMA2` 或 `7zsd_LZMA2_Dialogs`**：LZMA2 是 7-Zip 当前默认压缩方法，压缩比与速度综合最优，且两个变体都同时内含 LZMA 解码器，归档头压缩（默认开启）不受影响。
- 需要**附加对话框**（密码输入框、覆盖确认等 `_SFXTOOLS` 界面元素）时选带 `Dialogs` 的变体。
- 归档来源不可控（可能含 Deflate/PPMd 方法）时用 `7zsd_All`。
- **Deflate / PPMd 专用模块已在 v2.0.2606.0001 移除**：两者均为遗留压缩方法，专用模块必须配合 `-mhc=off` 打包（不含 LZMA 解码器，读不了压缩归档头），很容易踩坑，且比 LZMA2 变体只小几 KB。若确需解压 Deflate/PPMd 压缩的归档，请使用 `7zsd_All`（仍内含全部解码器）；需要这两个旧模块文件本身，可从历史 Release（v2.0.2606.0000 及更早）获取。
- `7zsd_LZMA` 专用模块的意义同样在下降（`7zsd_LZMA2` 已完整覆盖其能力），仅在对体积极致敏感时可选用。

> 参考：官方 7-Zip 26.06 自带的 SFX 有 `7zSD.sfx`（安装器型，本项目的修改基础）、`7z.sfx`（纯 GUI 解压）与 `7zCon.sfx`（控制台解压）。本项目暂不提供控制台型 SFX，如有需要可作为后续迭代方向。

### 打包时的压缩方法与归档头（重要）

模块与打包所用的 7-Zip 压缩方法必须匹配（用 `7z a -sfx<模块> -m0=<方法>`）：

| 模块 | 打包参数 |
|---|---|
| `7zsd_LZMA` / `7zsd_LZMA2` / `7zsd_LZMA_Dialogs` / `7zsd_LZMA2_Dialogs` | `-m0=LZMA` / `-m0=LZMA2`（推荐，默认即可） |
| `7zsd_All` | 任意方法均可（含 Deflate/PPMd 压缩的旧归档） |

> 旧版含 `7zsd_Deflate` / `7zsd_PPMd`（须 `-m0=... -mhc=off`），已于 v2.0.2606.0001 移除，仅可从历史 Release 获取。

## 构建

### 本地构建

需要 Visual Studio 2017 或更新版本（含 Build Tools）与 Windows SDK。在 “x86 Native Tools Command Prompt” 或 “x64 Native Tools Command Prompt” 中执行：

```bat
cd 7zSfxMod
Make7zsd.cmd /x86 /lzma /lzma2 /all /dialogs /lzma2dialogs
Make7zsd.cmd /x64 /lzma /lzma2 /all /dialogs /lzma2dialogs
Make7zsd.cmd /x86 /en /lzma /lzma2 /all /dialogs /lzma2dialogs
Make7zsd.cmd /x64 /en /lzma /lzma2 /all /dialogs /lzma2dialogs
```

产物位于仓库根目录的 `output\*.sfx`；加 `/en` 构建英文变体，输出名带 `_en` 后缀（如 `7zsd_LZMA_en.sfx`）。

### 在线构建（推荐）

直接 push 到 `main` 即会触发 [GitHub Actions](https://github.com/superflq/7zSFX/actions)，构建产物以 artifact 形式上传；推送形如 `v2.0.2606.0010` 的 tag 会自动创建 Release 并附加全部模块。

## 目录结构

```text
7-Zip/          7-Zip 26.06 官方源码树（解压内核与公共库）
7zSfxMod/       7zSD 模块源码（本项目核心）
  sources/      C++ 源文件；langstrs.cpp 为中文语言表
  configs/      示例配置文件
docs/           中文帮助站点（入口 index.html）
  files/        CHM 中文帮助文档与拆分器中文版等下载存档
.github/workflows/  GitHub Actions 构建与发布工作流
ABOUT.md        项目背景、贡献者与许可摘要
```

## 许可与致谢

本项目是 7zSD 的中文翻新分支，整体沿用其许可：**GNU Lesser General Public License v2.1 或更高版本（LGPL-2.1-or-later）**。

- **7-Zip**：Copyright (C) 1999-2026 Igor Pavlov（本仓库使用其官方 26.06 源码）。许可摘要见 [`7-Zip/DOC/License.txt`](7-Zip/DOC/License.txt)，完整文本见 [`7-Zip/DOC/copying.txt`](7-Zip/DOC/copying.txt)。
- **7zSD**：Copyright (C) Oleg N. Scherbakov（<http://7zsfx.info>）。上游模块说明见 [`docs/intro.html`](docs/intro.html)。
- `7-Zip/CPP/7zip/Compress/Rar*` 相关文件在 LGPL 之外还附带 **unRAR 限制**，详见 [`7-Zip/DOC/unRarLicense.txt`](7-Zip/DOC/unRarLicense.txt)。
- 本分支的中文翻译、构建适配与 CI 配置：Copyright (C) 2026 superflq contributors，按同一 LGPL-2.1-or-later 许可发布。修改内容见 Git 历史与源码注释。

> LGPL 要求保留原版权及许可声明、对修改作出显著说明；分发二进制模块时应同时提供对应源码或获取方式，并附带上述许可文件。更多背景见 [`ABOUT.md`](ABOUT.md)。
