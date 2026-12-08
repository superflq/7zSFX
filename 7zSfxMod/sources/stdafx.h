/*---------------------------------------------------------------------------*/
/* File:        stdafx.h                                                     */
/* Created:     Sun, 29 Oct 2006 13:32:00 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Sun, 06 Mar 2016 20:17:50 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    3417                                                         */
/*---------------------------------------------------------------------------*/
/* Revision:    1240                                                         */
/* Updated:     Mon, 22 Mar 2010 11:33:37 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Description: New file stamp.                                              */
/*---------------------------------------------------------------------------*/
#ifndef _STDAFX_H_INCLUDED_
#define _STDAFX_H_INCLUDED_

#include "config.h"

#if !defined(UNICODE) || !defined(_UNICODE)
	#error "UNICODE and _UNICODE must be defined"
#endif // UNICODE && _UNICODE

// 7zSFX-cn: 扩展编译器支持范围（VS2005 - VS2022+）
#define _MSC_VER_MIN	1400
#define _MSC_VER_MAX	1999

#if defined(_MSC_VER) && (_MSC_VER < _MSC_VER_MIN || _MSC_VER > _MSC_VER_MAX)
	#pragma message( "Warning: This MS compiler is not tested" )
	#undef _MSC_VER_OK
#else
	#define _MSC_VER_OK
#endif // _MSC_VER

#define WIN32_LEAN_AND_MEAN
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0500
#endif
#define _RICHEDIT_VER	0x0200

#if defined(_MSC_VER) && _MSC_VER == 1200
	#pragma warning(disable:4068)
#endif // _MSC_VER && _MSC_VER == 1200
#include <windows.h>
#if defined(_MSC_VER) && _MSC_VER == 1200
	#pragma warning(default:4068)
#endif // _MSC_VER && _MSC_VER == 1200

#if defined(_MSC_VER) && _MSC_VER == 1900
	#pragma warning(disable:28159)
//	#pragma warning(disable:28251)
#endif // _MSC_VER && _MSC_VER == 1900

#include <commctrl.h>
#include <shlobj.h>
#include <shellapi.h>
/* 7zSFX-cn: 26.06 下 INITGUID 只能在一个编译单元定义（见 sources/Guids.cpp），
 * 不能在 PCH 头中包含 <initguid.h>，否则每个 TU 重复定义接口 IID */
#include <richedit.h>


#include "Windows/PropVariant.h"
#include "Common/Common.h"
#include "7Zip/Common/FileStreams.h"
#include "7Zip/Common/StreamObjects.h"
#include "7Zip/Common/RegisterCodec.h"
#include "7Zip/Archive/IArchive.h"
#include "Common/Wildcard.h"

extern "C" {
	#include "../C/7zcrc.h"
}

/* 7zSFX-cn: 7-Zip 26.06 兼容层 -------------------------------------------------
 * 26.06 相对 15.14 的接口变化（本模块涉及的）：
 *  1) MyCom/MyUnknown 重构：MY_UNKNOWN_IMP* 宏被 Z7_COM_UNKNOWN_IMP_* 取代
 *  2) IArchive.h 不再提供 7zSD 作者改版的 INTERFACE_IArchiveOpenCallback 宏
 *  3) UString/AString::SetFromAscii 移除（strings.h 已改用 operator=）
 *  4) CMultiStream/CSubStreamInfo 移入 UI/Common 且接口重设计（已 vendor 至本目录）
 */
#ifndef MY_UNKNOWN_IMP1
	/* Z7_COM_UNKNOWN_IMP_* 的展开以 private: 结尾（AddRef/Release 故意私有），
	 * 旧版宏不改变访问段，故映射后在尾部重新打开 public: */
	#define MY_UNKNOWN_IMP1(i)          Z7_COM_UNKNOWN_IMP_1(i) public:
#endif
#ifndef INTERFACE_IArchiveOpenCallback
	#define INTERFACE_IArchiveOpenCallback(x) \
		STDMETHOD(SetTotal)(const UInt64 *files, const UInt64 *bytes) x; \
		STDMETHOD(SetCompleted)(const UInt64 *files, const UInt64 *bytes) x;
#endif
/* end 兼容层 */

#ifndef MUI_LANGUAGE_ID
	#define MUI_LANGUAGE_ID                     0x4      // Use traditional language ID convention
#endif // MUI_LANGUAGE_ID

#ifdef SFX_CRYPTO
	#include "../C/Sha256.h"
#endif // SFX_CRYPTO

#endif // _STDAFX_H_INCLUDED_
