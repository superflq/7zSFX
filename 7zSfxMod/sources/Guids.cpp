/*---------------------------------------------------------------------------*/
/* 7zSFX-cn: 26.06 兼容 —— 接口 IID 单点定义                                 */
/*                                                                           */
/* 26.06 规定 INITGUID 只能出现在一个编译单元（Common/MyInitGuid.h）。        */
/* 15.14 时代 stdafx.h 中包含 <initguid.h> 的做法会让每个编译单元            */
/* 重复定义接口 IID，导致 LNK2005。本文件是全项目唯一的 IID 定义点。          */
/* 依赖 stdafx.h 头文件链之外接口（IPassword/ICrypto）的 IID 也在此定义。     */
/*---------------------------------------------------------------------------*/
#include "Common/MyInitGuid.h"
#include "stdafx.h"

/* stdafx.h 链未包含、但模块代码会引用其 IID 的接口头 */
#include "7zip/IPassword.h"
#include "7zip/Crypto/MyAes.h" /* 26.06: ICryptoProperties 等声明于此 */
