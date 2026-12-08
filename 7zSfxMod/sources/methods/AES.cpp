/*---------------------------------------------------------------------------*/
/* File:        AES.cpp                                                      */
/* Created:     Sat, 13 Nov 2010 14:15:29 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Tue, 12 Jan 2016 07:31:15 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    1886                                                         */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"

#ifdef SFX_CRYPTO
	#include "7zip\Crypto\MyAes.cpp"
	#include "7zip\Crypto\7zAes.cpp"
	#include "7zip\Crypto\7zAesRegister.cpp"

	extern "C" {
		#include "../C/Aes.c"
		#include "../C/Sha256.c"
		#include "../C/Sha256Opt.c" /* 7zSFX-cn: 26.06 Sha256.c 引用 HW 版本 */
		#ifndef _SFX_MAINTAINER
			#include "../C/AesOpt.c"
		#endif // _SFX_MAINTAINER
	}
#endif // SFX_CRYPTO
