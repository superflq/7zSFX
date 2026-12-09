/*---------------------------------------------------------------------------*/
/* File:        langstrs.cpp                                                 */
/* Created:     Wed, 10 Jan 2007 23:44:00 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Fri, 01 Apr 2016 20:44:42 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    3369                                                         */
/*---------------------------------------------------------------------------*/
/* 7zSFX-cn: 本文件已汉化。次级语言由俄语(0x0419)改为简体中文(0x0804)。       */
/* 字符串为 UTF-8 编码，由 Helpers.cpp 中 GetLanguageString() 按 UTF-8 解码。 */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"
#include "7zSfxModInt.h"
#include "langstrs.h"
#include "version.h"

/* RU-russian -> CN-simplified chinese */
/* 7zSFX-cn: 英文版（-DSFX_LANG_EN）将次级语言 ID 置 0，GetLanguageString()
 * 永远不会命中次级语言，从而始终显示英文主字符串列。 */
#ifdef SFX_LANG_EN
const UINT SfxSecondaryLangId = 0;
#else
const UINT SfxSecondaryLangId = 0x804;
#endif

LANGSTRING SfxLangStrings[] = {
// 模块版本信息
	{ STR_SFXVERSION,		"SFX module - Copyright (c) 2005-2016 Oleg Scherbakov\n"
							"\t" VERSION_SFX_TEXT_EN "\n"
							"\n7-Zip archiver - Copyright (c) 1999-2015 Igor Pavlov\n"
							"\t" VERSION_7ZIP_TEXT_EN "\n"
							"\nSupported methods and filters, build options:\n\t",
						"SFX 模块 - Copyright (c) 2005-2016 Oleg Scherbakov\n"
						"\t" VERSION_SFX_TEXT_RU "\n"
						"\n7-Zip 压缩工具 - Copyright (c) 1999-2015 Igor Pavlov\n"
						"\t" VERSION_7ZIP_TEXT_RU "\n"
						"\n支持的压缩方法与过滤器、构建选项：\n\t", NULL },
// 默认消息窗口标题。仅当模块无法识别自身 exe 文件名时才会显示。
// 实际上模块几乎总能识别自己的文件名，此时会显示不含扩展名的 exe 文件名；
// 若配置文件成功读取且指定了 "Title"，则显示 "Title" 的内容。
	{ STR_TITLE,			"7z SFX",
							"7z SFX", NULL },
	{ STR_ERROR_TITLE,		"7z SFX: error",
							"7z SFX: 错误", NULL },
// 此后缀会附加到错误窗口主标题之后
// 即窗口标题形如 "7-Zip SFX: error"
	{ STR_ERROR_SUFFIX,		": error",
							"：错误", NULL },
// 解压窗口的默认标题
	{ STR_EXTRACT_TITLE,	"Extracting",
							"正在解压", NULL },
// 无法获取 SFX 安装包的文件名。理论上永远不会出现，
// 我也不知道怎么模拟这种情况。
	{ ERR_MODULEPATHNAME,	"Could not get SFX filename.",
							"无法获取 SFX 压缩包的文件名。", NULL },
// 无法打开压缩包文件
// 可能因文件被其他程序占用、权限不足等原因触发
// 第二行将显示系统默认语言的系统错误文本
	{ ERR_OPEN_ARCHIVE,		"Could not open archive file \"%s\".",
							"无法打开压缩包文件 \"%s\"。", NULL },
// 压缩包损坏/未找到签名，即内部结构与 7-Zip SFX 格式不符
// 可能在制作粗糙或损坏的 7-Zip SFX 安装包上出现
	{ ERR_NON7Z_ARCHIVE,	"Non 7z archive.",
							"该文件不是 7z 压缩包。", NULL },
// 无法读取配置文件（或配置文件缺失）
	{ ERR_READ_CONFIG,		"Could not read SFX configuration or configuration not found.",
							"无法读取 SFX 配置文件，或配置文件不存在。", NULL },
	{ ERR_WRITE_CONFIG,		"Could not write SFX configuration.",
							"无法保存 SFX 配置文件。", NULL },
// 配置文件错误：缺少必要引号、不符合 参数="值" 格式、参数值不是 UTF-8 等
// "配置第 X 行有误"
	{ ERR_CONFIG_DATA,		"Error in line %d of configuration data:\n\n%s",
							"配置文件第 %d 行有误：\n\n%s", NULL },
// 无法创建文件夹"某某"
// 第二行将显示系统默认语言的系统错误文本
	{ ERR_CREATE_FOLDER,	"Could not create folder \"%s\".",
							"无法创建文件夹 \"%s\"。", NULL },
// 无法删除文件或文件夹"某某某某"
// 第二行将显示系统默认语言的系统错误文本
	{ ERR_DELETE_FILE,		"Could not delete file or folder \"%s\".",
							"无法删除文件或文件夹 \"%s\"。", NULL },
// 找不到 "AutoInstallX" 对应的命令
// 当用户在命令行指定 -aiX 或 -ai，
// 而配置文件中不存在相应编号 X（或不带编号）的 AutoInstall 时触发
	{ ERR_AUTOINSTALL_NOTFOUND,	"Could not find command for \"%s\".",
								"配置文件中未找到参数 \"%s\" 对应的命令。", NULL },
// 既没有指定 "RunProgram" 也没有 "AutoInstall"，而解压目标又是临时文件夹。
// 那想干什么呢？解压完就删掉吗？
	{ ERR_NO_SETUP_EXE,		"Could not find \"setup.exe\".",
							"未找到文件 \"setup.exe\"。", NULL },
// 执行"某程序"时发生错误
// 第二行将显示系统默认语言的系统错误文本
	{ ERR_EXECUTE,			"Error during execution \"%s\".",
							"执行 \"%s\" 时发生错误。", NULL },
// 解压内核错误
	{ ERR_7Z_UNSUPPORTED_METHOD,	"7-Zip: Unsupported method.",
									"7-Zip：不支持该压缩方法。", NULL },
	{ ERR_7Z_CRC_ERROR,				"7-Zip: CRC error.",
									"7-Zip：校验和（CRC）错误。", NULL },
	{ ERR_7Z_DATA_ERROR,			"7-Zip: Data error.\nThe archive is corrupted"
#ifdef SFX_CRYPTO
									", or invalid password was entered"
#endif // SFX_CRYPTO
									".",
									"7-Zip：数据错误。\n压缩包已损坏"
#ifdef SFX_CRYPTO
									"，或输入的密码不正确"
#endif // SFX_CRYPTO
									"。", NULL },
	{ ERR_7Z_INTERNAL_ERROR,		"7-Zip: Internal error, code %u.",
									"7-Zip：内部错误，错误代码 %u。", NULL },
	{ ERR_7Z_EXTRACT_ERROR1,		"7-Zip: Internal error, code 0x%08X.",
									"7-Zip：内部错误，错误代码 0x%08X。", NULL },
	{ ERR_7Z_EXTRACT_ERROR2,		"7-Zip: Extraction error.",
									"7-Zip：解压失败。", NULL },

	{ STR_EXTRACT_PATH_TITLE,		"Extraction path",
									"解压路径", NULL },
	{ STR_EXTRACT_PATH_TEXT,		"Extraction path:",
									"解压路径：", NULL },
	{ STR_CANCEL_PROMPT,			"Really cancel the installation?",
									"确定要取消安装吗？", NULL },
// 没有内置帮助内容（"HelpText" 参数）
	{ STR_DEFAULT_HELP_TEXT,	"No \"HelpText\" in the configuration file.",
								"配置文件中未指定 \"HelpText\" 参数。", NULL },
// 对话框按钮
	{ STR_BUTTON_OK,			"OK",		"确定", NULL },
	{ STR_BUTTON_CANCEL,		"Cancel",	"取消", NULL },
	{ STR_BUTTON_YES,			"Yes",		"是", NULL },
	{ STR_BUTTON_NO,			"No",		"否", NULL },
	{ STR_SECONDS,				" s",		" 秒", NULL },
// Added April 9, 2008
// 无法创建文件"某某"
// 第二行将显示系统默认语言的系统错误文本
	{ ERR_CREATE_FILE,		"Could not create file \"%s\".",
							"无法创建文件 \"%s\"。", NULL },

	{ ERR_OVERWRITE,		"Could not overwrite file \"%s\".",
							"无法覆盖文件 \"%s\"。", NULL },
	{ ERR_CONFIG_CMDLINE,	"Error in command line:\n\n%s",
							"命令行有误：\n\n%s", NULL },
	{ STR_BUTTON_BACK,		"Back",		"上一步", NULL },
	{ STR_BUTTON_NEXT,		"Next",		"下一步", NULL },
	{ STR_BUTTON_FINISH,	"Finish",	"完成", NULL },
	{ STR_BUTTON_CANCEL2,	"Cancel",	"取消", NULL },
#ifdef _SFX_USE_CUSTOM_EXCEPTIONS
	{ ERR_SFX_EXCEPTION,		"Application error:\n\nException code:\n\t0x%08x\nAddress:\n\t0x%08x\nException data:\n",
								"应用程序错误：\n\n异常代码：\n\t0x%08x\n地址：\n\t0x%08x\n异常数据：\n" },
#endif // _SFX_USE_CUSTOM_EXCEPTIONS

// Added June 6, 2010: warnings dialogs
#ifdef _SFX_USE_WARNINGS
	{ STR_WARNING_TITLE,		"7z SFX: warning",
								"7z SFX：警告", NULL },
	{ STR_WARNING_SUFFIX,		": warning",
								"：警告", NULL },
#ifdef _SFX_USE_CHECK_FREE_SPACE
	{ STR_DISK_FREE_SPACE,		"Not enough free space for extracting.\n\nDo you want to continue?",
								"磁盘空间不足，无法完成解压。\n\n仍要继续吗？", NULL },
#endif // _SFX_USE_CHECK_FREE_SPACE
#ifdef _SFX_USE_CHECK_RAM
	{ STR_PHYSICAL_MEMORY,		"Insufficient physical memory.\nExtracting may take a long time.\n\nDo you want to continue?",
								"物理内存不足。\n解压可能耗时较长。\n\n仍要继续吗？", NULL },
#endif // _SFX_USE_CHECK_FREE_SPACE
#endif // _SFX_USE_WARNINGS
#ifdef SFX_CRYPTO
	{ STR_PASSWORD_TEXT,		"Enter password:", "请输入密码：", NULL },
#endif // SFX_CRYPTO
#if defined(_SFX_USE_SFXAPI) || defined(_SFX_USE_COMPRESSED_CONFIG)
	{ STR_SFXAPI_PREPARE,		"Preparing...",	"正在准备……", NULL },
#endif // defined(_SFX_USE_SFXAPI) || defined(_SFX_USE_COMPRESSED_CONFIG)
	{ 0, "", "", NULL }
};
