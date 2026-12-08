@echo off
setlocal enabledelayedexpansion
setlocal enableextensions

rem ============================================================
rem 7zSFX-cn: 使用标准 VS Developer 环境变量（vcvarsall/Developer Prompt）
rem 原版依赖作者本地 S:\Develop 目录，现改为继承当前环境的 INCLUDE/LIB；
rem 请在 "x86/x64 Native Tools Command Prompt for VS" 中运行本脚本。
rem ============================================================
set TARGET_CPU=
set MODULE_SUBNAMES=
set BUILD_OPTIONS=
set COMPILER=USE_MSVC

rem ---- 若不在 VS 环境下，尝试自动定位 vcvarsall（常用安装路径）----
if "%VCINSTALLDIR%"=="" (
	for %%V in (
		"%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
		"%ProgramFiles%\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvarsall.bat"
		"%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"
		"%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
		"%ProgramFiles(x86)%\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat"
		"%ProgramFiles(x86)%\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
	) do (
		if exist %%V (
			echo Using vcvarsall: %%~V
			set "VCVARSALL=%%~V"
			goto found_vcvars
		)
	)
	echo ERROR: 未找到 Visual Studio v cvarsall.bat，请在 VS Developer Command Prompt 中运行。
	exit /b 1
	:found_vcvars
	call "!VCVARSALL!" x86 || exit /b 1
)


:Parse_Args

IF /I "%~1"=="/x86"        SET "TARGET_CPU=%TARGET_CPU% x86"           & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/I386"       SET "TARGET_CPU=%TARGET_CPU% x86"           & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/x64"        SET "TARGET_CPU=%TARGET_CPU% x64"           & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/amd64"      SET "TARGET_CPU=%TARGET_CPU% x64"           & SHIFT & GOTO Parse_Args

IF /I "%~1"=="/deflate"    SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% Deflate"   & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/lzma"       SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% LZMA"      & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/lzma2"      SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% LZMA2"     & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/ppmd"       SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% PPMd"      & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/All"        SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% All"      & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/Dialogs"    SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% LZMA_Dialogs"  & SHIFT & GOTO Parse_Args
IF /I "%~1"=="/lzma2dialogs" SET "MODULE_SUBNAMES=%MODULE_SUBNAMES% LZMA2_Dialogs" & SHIFT & GOTO Parse_Args

IF /I "%~1"=="/size"       SET "BUILD_OPTIONS=%BUILD_OPTIONS% METHODS_OPTIMIZATION=-O1"	& SHIFT & GOTO Parse_Args
IF /I "%~1"=="/speed"      SET "BUILD_OPTIONS=%BUILD_OPTIONS% METHODS_OPTIMIZATION=-O2"	& SHIFT & GOTO Parse_Args
IF /I "%~1"=="/mapfile"	   SET "BUILD_OPTIONS=%BUILD_OPTIONS% _MAPFILE=1"		& SHIFT & GOTO Parse_Args
IF /I "%~1"=="/crypto"	   SET "BUILD_OPTIONS=%BUILD_OPTIONS% SFX_CRYPTO=1"		& SHIFT & GOTO Parse_Args
IF /I "%~1"=="/volumes"	   SET "BUILD_OPTIONS=%BUILD_OPTIONS% SFX_VOLUMES=1 _SFX_USE_VOLUME_NAME_STYLE=1"		& SHIFT & GOTO Parse_Args

IF /I "%~1"=="/clang"	   SET "COMPILER=USE_CLANG" & SHIFT & GOTO Parse_Args

IF /I "%~1"=="-h"          GOTO Error_Usage
IF /I "%~1"=="/?"          GOTO Error_Usage
IF /I "x%~1" == "x"	   GOTO process_make
SET NMAKE_CMDS=%NMAKE_CMDS% %1
SHIFT
goto Parse_args

:process_make
IF "x%TARGET_CPU%" == "x" SET TARGET_CPU=x86 x64
IF "x%MODULE_SUBNAMES%" == "x" SET MODULE_SUBNAMES=Deflate LZMA LZMA2 PPMd All LZMA_Dialogs LZMA2_Dialogs

FOR %%c IN (%TARGET_CPU%) DO (
	FOR %%m IN (%MODULE_SUBNAMES%) DO (
		IF "%%m" == "All" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_BCJ=1 COMPRESS_BCJ2=1 COMPRESS_DELTA=1 COMPRESS_LZMA=1 COMPRESS_LZMA2=1 COMPRESS_DEFLATE=1 COMPRESS_PPMD=1"
		IF "%%m" == "Deflate" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_DEFLATE=1"
		IF "%%m" == "LZMA" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_BCJ=1 COMPRESS_BCJ2=1 COMPRESS_DELTA=1 COMPRESS_LZMA=1"
		IF "%%m" == "LZMA2" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_BCJ=1 COMPRESS_BCJ2=1 COMPRESS_DELTA=1 COMPRESS_LZMA=1 COMPRESS_LZMA2=1"
		IF "%%m" == "PPMd" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_PPMD=1"
		IF "%%m" == "LZMA_Dialogs" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_BCJ=1 COMPRESS_BCJ2=1 COMPRESS_DELTA=1 COMPRESS_LZMA=1 _SFXTOOLS=1"
		IF "%%m" == "LZMA2_Dialogs" SET "COMPRESSION_METHODS=COMPRESS_COPY=1 COMPRESS_BCJ=1 COMPRESS_BCJ2=1 COMPRESS_DELTA=1 COMPRESS_LZMA=1 COMPRESS_LZMA2=1 _SFXTOOLS=1"
		echo ===============================
		echo %%m-%%c
		echo ===============================

		rem PATH 和 INCLUDE/LIB 直接继承当前 VS Developer 环境
		set "%COMPILER%=1"
		nmake -nologo SFX_CRYPTO=1 SFX_VOLUMES=1 CPU=%%c MODULE_SUBNAME=%%m !COMPRESSION_METHODS! %BUILD_OPTIONS% %NMAKE_CMDS% || exit /b 1
	)
)

exit 0

:Error_Usage
ECHO Usage: "Make7zsd [/x86|/x64] [/deflate|/lzma|/lzma2|/ppmd|/all|/dialogs|/lzma2dialogs] [/size|/speed] [/clang] [-h | /?] [make_options]"
ECHO.
ECHO                 /x86     - Create 32-bit x86 applications
ECHO                 /x64     - Create 64-bit x64 applications
