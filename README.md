# 7zSFX 中文版（superflq/7zSFX）

修改版 7-Zip SFX 模块（7zSD）——用于制作 Windows 安装包的中文翻新型分支。

本项目基于 [OlegScherbakov/7zSFX](https://github.com/OlegScherbakov/7zSFX)（最后更新于 2018 年，7zSD 1.7.0 build 3900，底层为 7-Zip 15.14）进行翻新：

- **阶段 1（当前）**：保持原有功能与版本，将全部俄语内容（源码字符串、资源、注释、帮助文档）以英文为对照**中文化**；
- **阶段 2（计划）**：参考 [7-Zip 官网](https://www.7-zip.org/) 与 [myfreeer/7z-build-nsis](https://github.com/myfreeer/7z-build-nsis)，将底层升级到新版 7-Zip，并使用现代工具链（VS2022）构建；
- **持续**：由 GitHub Actions 自动编译全部 6 种模块（Deflate / LZMA / LZMA2 / PPMd / All / Dialogs）× 2 种架构（x86 / x64），push 自动出构建产物、打 tag 自动发布 Release。

## 这是什么

SFX（自解压）模块是可以挂在 7z 压缩包前面的一个小型 EXE 骨架，双击后解压并执行配置文件里定义的操作。7zSD 相比官方 7z.sfx 增加了完整的安装器能力：

- 配置文件驱动：`BeginPrompt` / `ExtractPath` / `ExtractDialog` / `FinishMessage` 等对话框随意组合
- `RunProgram` 顺序执行多个安装程序（exe / msi / reg / bat 等）
- `AutoInstall` / `AutoInstallX`：用命令行开关切换预定义安装场景，可完全静默
- `Shortcut` 创建快捷方式、`SfxFolderNN` 特殊目录、分卷、密码（SFX_CRYPTO）、解压前自检等

## 目录结构

```
7-Zip/        7-Zip 15.14 源码树（构建 SFX 所需的解压内核与公共库）
7zSfxMod/     7zSD 模块源码（本项目核心,含中文语言表）
  sources/    C++ 源文件
    langstrs.cpp   ← 界面/错误提示语言表(中/英对照)
    res/7zSfxMod.rc2  ← 对话框资源(使用 %SfxStringNN% 占位符)
  configs/    示例与工具配置
docs/         中文帮助文档(改造自上游英文文档)
.github/
  workflows/  GitHub Actions 自动构建
```

## 构建

### 本地（需 Visual Studio 2017+ 任意版含 Build Tools）

```bat
:: 在 "x86 Native Tools Command Prompt" 中（构建 64 位用 x64 prompt）
cd 7zSfxMod
Make7zsd.cmd /x86 /all
Make7zsd.cmd /x64 /all
:: 产物在 ..\output\*.sfx
```

### 在线（推荐）

直接 push 到 GitHub,Actions 会自动构建并上传产物；打形如 `v1.7.0-cn.1` 的 tag 会自动创建 Release。

## SFX 成品的用法

模块本身只是骨架，需要与配置文件、7z 档案按顺序拼接成 exe：

```
copy /b 7zsd_LZMA2_x86.sfx + config.txt + archive.7z installer.exe
```

配置文件以 `;!@Install@!UTF-8!` 开头、`;!@InstallEnd@!` 结尾，全部参数说明见 `docs/`。

## 许可

7-Zip 与 7zSD 均基于 **GNU LGPL** 发布，本分支同样以 LGPL 释出。
原模块作者：Oleg N. Scherbakov（http://7zsfx.info）。中文翻译与 CI 由本项目维护。
