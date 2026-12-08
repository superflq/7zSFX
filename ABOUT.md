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

### 阶段 2（计划中）

- 参考 7-Zip 官网当前版本与 `myfreeer/7z-build-nsis` 的构建方法，升级底层 7-Zip 源码
- 使用现代 C++/Windows SDK 重构，同时保持配置文件兼容性

## 版本约定

- 模块版本仍沿用上游的 **1.7.0 build 3900**，以表明功能基线
- 仓库 Release 采用 `v1.7.0-cn.N` 形式，`N` 为本分支的迭代序号

## 与上游的关系

本项目是独立分支，**与 7-Zip 官方及原模块作者没有隶属关系**。我们保留上游版权声明与许可要求，所有本地化与构建适配均记录在 Git 历史和源码注释中。上游原始项目请见 <https://github.com/OlegScherbakov/7zSFX>。

## 许可摘要

- 7-Zip：Copyright (C) 1999-2015 Igor Pavlov；LGPL-2.1-or-later
- 7zSD：Copyright (C) Oleg N. Scherbakov；LGPL
- `7-Zip/CPP/7zip/Compress/Rar*` 文件另受 unRAR 限制约束
- 本分支修改：Copyright (C) 2026 superflq contributors；LGPL-2.1-or-later

完整许可文本见 [`7-Zip/DOC/copying.txt`](7-Zip/DOC/copying.txt)、[`7-Zip/DOC/License.txt`](7-Zip/DOC/License.txt) 与 [`7-Zip/DOC/unRarLicense.txt`](7-Zip/DOC/unRarLicense.txt)。分发时请保留这些声明并遵守 LGPL 的源码提供义务。

## 参与

欢迎通过 Issue 反馈翻译、构建或兼容性问题，也欢迎 Pull Request 修正文档与代码。提交前请确保 Windows 本地构建或 GitHub Actions 构建通过。
