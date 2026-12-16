/*---------------------------------------------------------------------------*/
/* File:        cmdline.cpp                                                  */
/* Created:     Sun, 06 Mar 2016 01:44:14 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Thu, 17 Mar 2016 06:22:46 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    12                                                           */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"
#include "7zSfxModInt.h"

extern LPCWSTR lpwszCmdLine1End;

// 7zSFX 0007: ParseConfigOverride 返回哨兵具名化——PCO_ERROR 表示配置解析失败，NULL 表示未匹配
static const LPCWSTR PCO_ERROR = (LPCWSTR)1;

#define IsCommandLineSwitch( lpwszCommandLine, lpwszSwitch )	\
	(IsSubString( lpwszCommandLine+1, lpwszSwitch ) != NULL )

LPCWSTR ParseConfigOverride( LPCWSTR lpwszCommandLine )
{
	static LPCWSTR ConfigParams[] = {
		CFG_TITLE,
		CFG_ERRORTITLE,
#ifdef _SFX_USE_WARNINGS
		CFG_WARNINGTITLE,
#endif // _SFX_USE_WARNINGS
		CFG_GUIMODE,
		CFG_GUIFLAGS,
		CFG_MISCFLAGS,
		CFG_BEGINPROMPT,
		CFG_INSTALLPATH,
		CFG_EXTRACT_TITLE,
		CFG_EXTRACT_CANCELTEXT,
		CFG_EXTRACT_DIALOGTEXT,
		CFG_EXTRACT_DIALOGWIDTH,
		CFG_SELFDELETE,
		CFG_EXTRACT_PATH_TITLE,
		CFG_EXTRACT_PATH_TEXT,
		CFG_HELP_TEXT,
		CFG_OVERWRITE_MODE,
		CFG_CANCEL_PROMPT,
		CFG_EXTRACTPATH_WIDTH,
		CFG_FINISHMESSAGE,
		CFG_EXECUTEFILE,
		CFG_EXECUTEPARAMETERS,
		CFG_DIRECTORY,
		CFG_PROGRESS,
		CFG_SETENVIRONMENT,
#ifdef _SFX_USE_BEGINPROMPTTIMEOUT
		CFG_BEGINPROMPTTIMEOUT,
#endif // _SFX_USE_BEGINPROMPTTIMEOUT
#ifdef SFX_CRYPTO
		CFG_PASSWORD_TITLE,
		CFG_PASSWORD_TEXT,
#endif // SFX_CRYPTO
#ifdef _SFX_USE_VOLUME_NAME_STYLE
		CFG_VOLUME_NAME_STYLE,
#endif // _SFX_USE_VOLUME_NAME_STYLE
#ifdef _SFX_USE_CONFIG_EARLY_EXECUTE
		CFG_EXECUTE_ON_LOAD,
		CFG_PREEXTRACT,
#endif // _SFX_USE_CONFIG_EARLY_EXECUTE
#ifdef _SFX_USE_EXTRACT_MASK
		CFG_EXTRACTMASK_INCLUDE,
		CFG_EXTRACTMASK_EXCLUDE,
#endif // _SFX_USE_EXTRACT_MASK
		NULL
	};

	LPCWSTR * pParams = ConfigParams;
	while( *pParams != NULL )
	{
		LPCWSTR p = lpwszCommandLine;
		int nLen = lstrlen(*pParams);
		if( MyStrincmp( lpwszCommandLine, *pParams, nLen ) == 0 && lpwszCommandLine[nLen] == L'=' )
		{
			CSfxStringU str = lpwszCommandLine;
			LPCWSTR p = str;
			bool inQuotes=false;
			while( *p )
			{
				if( *p <= L' ' && inQuotes == false )
					break;
				if( *p == L'\"' )
				{
					if( inQuotes == false )
						inQuotes = true;
					else
						inQuotes = false;
				}
				else
				{
					if( p[0] == L'\\' && p[1] == L'\"' )
						p++;
				}
				p++;
			}
			int nSwitchLen = (int)(p-(LPCWSTR)str);
			str.ReleaseBuffer( nSwitchLen );
			CSfxStringA	aStr= SfxUnicodeStringToMultiByte( str, CP_UTF8 );
			if( GetTextConfig( aStr, true ) == false )
				return PCO_ERROR;	// 7zSFX 0007: 原魔法哨兵 (LPCWSTR)1
			return lpwszCommandLine + nSwitchLen;
		}
		pParams++;
	}
	return NULL;
}

void OverrideConfigParam( LPCWSTR lpwszName, LPCWSTR lpwszValue )
{
	CSfxStringU strParam = lpwszName;
	strParam += L"=\"";
	while( *lpwszValue > L' ' ) strParam += *lpwszValue++;
	strParam += L"\"";
	ParseConfigOverride( strParam );
}

LPCWSTR ParseCommandLineParameters()
{
	LPCWSTR		str;
	str = gSfxArchive.GetCommandLine();
#ifdef _SFX_USE_ENVIRONMENT_VARS
	CSfxStringU	tmpstr;
	LPCWSTR lpwszCmdLineStart = str;
	LPCWSTR lpwszCmdLineEnd = str + lstrlen(str);
	LPCWSTR lpwszCmdLine1End = NULL;
	SKIP_WHITESPACES_W( lpwszCmdLineStart );
#endif // _SFX_USE_ENVIRONMENT_VARS

	while( true )
	{
		while( ((unsigned)*str) > L' ' ) str++;
		SKIP_WHITESPACES_W( str );
		if( str[0] != L'/' && str[0] != L'-' )
			break;
		// '-!'
		if( str[1] == L'!' )
		{
#ifdef _SFX_USE_ENVIRONMENT_VARS
			lpwszCmdLine1End = str;
#endif // _SFX_USE_ENVIRONMENT_VARS
			str += 2;
			break;
		}

		// 'ai', 'aiX, 'aiXXX'
		if( IsCommandLineSwitch( str, L"ai" ) != FALSE )
		{
			// first check batch mode
			if( (str[3] >= L'0' && str[3] <= L'9') ||	// 7zSFX 0007: 窄字符字面量统一加 L 前缀
				(str[3] >= L'a' && str[3] <= L'z') ||
				(str[3] >= L'A' && str[3] <= L'Z') )
			{
				gSfxArchive.SetBatchInstall( str+3 );
				gSfxArchive.SetAutoInstall(true);
				gSfxArchive.SetAssumeYes(true);
				continue;
			}
			// sample autoinstall
			if( ((unsigned)str[3]) <= L' ' )
			{
				gSfxArchive.SetBatchInstall( L"\0" );
				gSfxArchive.SetAutoInstall(true);
				gSfxArchive.SetAssumeYes(true);
				continue;
			}
			break;
		}

		// 'om' - Overwrite mode
		if( IsCommandLineSwitch( str, L"om" ) != FALSE )
		{
			// 7zSFX 0007: 校验取值域 0/1/2/8(8=OVERWRITE_FLAG_SKIP_LOCKED)，空值/越界不覆盖配置
			// 7zSFX 0008: 允许文档化的组合形式(如 -om2+8 / -om1-8)：首位 0/1/2/8，
			// 后跟零或多组 [+-]{0,1,2,8}，与 UpdateOverwriteMode 的解析能力对齐
			int nPos = 3;
			if( str[nPos] == L'0' || str[nPos] == L'1' || str[nPos] == L'2' || str[nPos] == L'8' )
			{
				nPos++;
				for(;;)
				{
					if( str[nPos] == L'+' || str[nPos] == L'-' )
						nPos++;
					if( str[nPos] == L'0' || str[nPos] == L'1' || str[nPos] == L'2' || str[nPos] == L'8' )
					{
						nPos++;
						continue;
					}
					break;
				}
				if( ((unsigned)str[nPos]) <= L' ' )
				{
					OverrideConfigParam( CFG_OVERWRITE_MODE,str+3 );
					continue;
				}
			}
			break;
		}

		// 'gm' - GUI mode
		if( IsCommandLineSwitch( str, L"gm" ) != FALSE )
		{
			if( str[3] >= L'0' && str[3] <= (L'0'+GUIMODE_MAX) && str[4] <= L' ' )
			{
				OverrideConfigParam( CFG_GUIMODE,str+3 );
				continue;
			}
			break;
		}

		// 'gf' - GUI flags
		if( IsCommandLineSwitch( str, L"gf" ) != FALSE )
		{
			// 7zSFX 0007: 校验值为十进制数字(可带 +/- 前缀，同 UpdateFlagsCommon)，空值/非法值不覆盖配置
			// 7zSFX 0008: 修正过度收紧——UpdateFlagsCommon 支持任意多组 [+-]数字 序列
			// (文档示例 -gf+256-8 / -gf64+8 / -gf-8+256)，校验须与其解析能力一致
			int nPos = 3, nGroups = 0;
			for(;;)
			{
				if( str[nPos] == L'+' || str[nPos] == L'-' )
					nPos++;
				int nDigits = 0;
				while( str[nPos] >= L'0' && str[nPos] <= L'9' ) { nPos++; nDigits++; }
				if( nDigits == 0 )
					break;
				nGroups++;
			}
			if( nGroups > 0 && ((unsigned)str[nPos]) <= L' ' )
			{
				OverrideConfigParam( CFG_GUIFLAGS,str+3 );
				continue;
			}
			break;
		}

		// 'mf' - Misc flags
		if( IsCommandLineSwitch( str, L"mf" ) != FALSE )
		{
			// 7zSFX 0007: 校验值为十进制数字(可带 +/- 前缀，同 UpdateFlagsCommon)，空值/非法值不覆盖配置
			// 7zSFX 0008: 同 -gf，允许多组 [+-]数字 序列
			int nPos = 3, nGroups = 0;
			for(;;)
			{
				if( str[nPos] == L'+' || str[nPos] == L'-' )
					nPos++;
				int nDigits = 0;
				while( str[nPos] >= L'0' && str[nPos] <= L'9' ) { nPos++; nDigits++; }
				if( nDigits == 0 )
					break;
				nGroups++;
			}
			if( nGroups > 0 && ((unsigned)str[nPos]) <= L' ' )
			{
				OverrideConfigParam( CFG_MISCFLAGS,str+3 );
				continue;
			}
			break;
		}

		// 'sd' - self delete
		if( IsCommandLineSwitch( str, L"sd" ) != FALSE )
		{
			if( (str[3] == L'0' || str[3] == L'1') && ((unsigned)str[4]) <= L' ' )
			{
				OverrideConfigParam( CFG_SELFDELETE,str+3 );
				continue;
			}
			break;
		}

		// 'nr' - no run
		if( IsCommandLineSwitch( str, L"nr" ) != FALSE )
		{
			if( ((unsigned)str[3]) <= L' ' )
			{
				gSfxArchive.SetNoRun(true);
				continue;
			}
			break;
		}

		// 'fm' - finish message
		if( IsCommandLineSwitch( str, L"fm" ) != FALSE )
		{
			if( str[3] >= L'0' && str[3] <= L'9' )
			{
				FinishMessage = StringToLong( str+3 );
				continue;
			}
			break;
		}

#ifdef _SFX_USE_BEGINPROMPTTIMEOUT
		// 'bpt' - BeginPrompt timeout
		if( IsCommandLineSwitch( str, L"bpt" ) != FALSE )
		{
			// 7zSFX 0007: 校验值为十进制数字，空值/非法值不覆盖配置
			// 7zSFX 0008: 允许负值(-999~999 为文档化语义，与配置文件及对话框钳制一致)
			int nPos = 4, nDigits = 0;
			if( str[nPos] == L'-' )
				nPos++;
			while( str[nPos] >= L'0' && str[nPos] <= L'9' ) { nPos++; nDigits++; }
			if( nDigits > 0 && ((unsigned)str[nPos]) <= L' ' )
			{
				OverrideConfigParam( CFG_BEGINPROMPTTIMEOUT,str+4 );
				continue;
			}
			break;
		}
#endif // _SFX_USE_BEGINPROMPTTIMEOUT
#ifdef SFX_CRYPTO
		if( str[1] == L'p' || str[1] == L'P' )
		{
			// 7zSFX 0007: -p 边界校验——值缺失(串尾)或值以 '-' 开头时无效不吞并，
			// 该 token 将保留到尾部并最终作为目标程序参数传递(与旧版吞并置空密码的行为不同)；
			// -ppwd、-p"pwd"、-p pwd 等既有形式不受影响(引号形式由 LoadQuotedString 处理)
			if( str[2] != L'\0' && str[2] != L'-' )
			{
				CSfxStringU password;
				str = LoadQuotedString( str+2, password )-1;
				CSfxArchive::CPassword::Set( password );
				continue;
			}
		}
#endif // SFX_CRYPTO

		// assume 'yes'
		if( (str[1] == L'y' || str[1] == L'Y') && ((unsigned)str[2]) <= L' ' )
		{
			gSfxArchive.SetAssumeYes(true);
			continue;
		}

		if( (str[1] == L'?' || str[1] == L'h' || str[1] == L'H') && ((unsigned)str[2]) <= L' ' )
		{
			gSfxArchive.SetShowHelp(true);
			continue;
		}
		LPCWSTR pnext = ParseConfigOverride( str+1 );
		if( pnext != NULL )
		{
			if( pnext == PCO_ERROR )	// 7zSFX 0007: 原魔法哨兵 (LPCWSTR)1
				return NULL;
			str = pnext;
			continue;
		}
		break;
	}

#ifdef _SFX_USE_ENVIRONMENT_VARS
	if( lpwszCmdLine1End == NULL ) lpwszCmdLine1End = str;
	if( lpwszCmdLineStart != lpwszCmdLine1End )
	{
		tmpstr = CSfxStringU(lpwszCmdLineStart).Left((int)(lpwszCmdLine1End-lpwszCmdLineStart));
		tmpstr.Trim();
		SfxAddEnvironmentVarWithAlias( SFX_ENV_VAR_CMDLINE_1, (LPCWSTR)tmpstr );
	}
	else
		SfxAddEnvironmentVarWithAlias( SFX_ENV_VAR_CMDLINE_1, L"" );
	tmpstr = CSfxStringU(str).Left((int)(lpwszCmdLineEnd-str));
	tmpstr.Trim();
	SfxAddEnvironmentVarWithAlias( SFX_ENV_VAR_CMDLINE_2, (LPCWSTR)tmpstr );
#endif // _SFX_USE_ENVIRONMENT_VARS

	return str;
}