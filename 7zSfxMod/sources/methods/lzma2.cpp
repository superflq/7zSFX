/*---------------------------------------------------------------------------*/
/* File:        lzma2.cpp                                                    */
/* Created:     Thu, 03 May 2007 10:26:00 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Mon, 22 Mar 2010 11:26:07 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    1055                                                         */
/*---------------------------------------------------------------------------*/
/* Revision:    1055                                                         */
/* Updated:     Mon, 22 Mar 2010 11:26:07 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Description: New file stamp.                                              */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"

#ifdef COMPRESS_LZMA2
	#include "7zip\Compress\LZMA2Decoder.cpp"
	#include "7zip\Compress\LZMA2Register.cpp"

	extern "C" {
		#ifndef COMPRESS_LZMA
			#include "../C/LzmaDec.c"
		#endif
		#include "../C/Lzma2Dec.c"
		/* 7zSFX-cn: 26.06 LZMA2Decoder 使用 Lzma2DecMt。
		 * 本模块按单线程构建（makefile -DZ7_ST）：Lzma2DecMt.c 只走 ST 路径。
		 * 不能编入 MtDec.h/CMtDec —— 它在 C 模式合法（tag 与 typedef 同名共存），
		 * 但被 #include 进 extern "C" 的 C++ 编译单元时会触发
		 * C2371（struct CMtDec 前向声明 与 typedef CMtDec 冲突），
		 * 故 MT 相关代码（MtDec.c/Threads.c）在此被 Z7_ST 整体编译为空，无需包含。 */
		#include "../C/Lzma2DecMt.c"
	}
#endif