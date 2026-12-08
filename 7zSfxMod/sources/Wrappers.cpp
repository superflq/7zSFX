/*---------------------------------------------------------------------------*/
/* 7zSFX-cn: 26.06 兼容 —— CWrappers 单点编译                                */
/* LZMA2 / PPMd 解码器都会引用 CWrappers（CSeqInStreamWrap 等），             */
/* 必须只编译一次，故从 methods/*.cpp 中拆出。                                */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"

#include "7zip\Common\CWrappers.cpp"
