/*---------------------------------------------------------------------------*/
/* File:        config.cpp                                                   */
/* Created:     Tue, 23 Feb 2010 05:32:49 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Fri, 11 Mar 2016 16:45:19 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    2209                                                         */
/*---------------------------------------------------------------------------*/
/* Revision:    28                                                           */
/* Updated:     Mon, 22 Mar 2010 11:11:30 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Description: New file stamp.                                              */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"
#include "7zSfxModInt.h"

#ifdef _MSC_VER
	// 静态链接 CRT（libcmt.lib）：避免依赖 VCRUNTIME140.dll / VCRUNTIME140_1.dll / UCRT，
	// 使模块在未安装 VC++ 运行库的裸机 Windows 上可直接运行（-MT + -Zl 组合下由此 pragma 指定 CRT 库）
	#pragma comment( lib, "libcmt.lib" )

	#if _MSC_VER == 1900
// sample new & delete operators
void* __CRTDECL operator new[](size_t const size)
{
	return operator new(size);
}

void __CRTDECL operator delete(void* block, size_t)
{
	operator delete(block);
}

void __CRTDECL operator delete[](void* block)
{
	operator delete(block);
}

void __CRTDECL operator delete[](void* block, size_t)
{
	operator delete[](block);
}

	#endif // _MSC_VER == 1900
#endif // _MSC_VER
