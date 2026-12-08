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
	// 使用当前 Visual Studio/Windows SDK 提供的 CRT 导入库，不再依赖作者本地 S:/Develop 目录
	#pragma comment( lib, "msvcrt.lib" )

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
