/*---------------------------------------------------------------------------*/
/* File:        ExtractEngine.cpp                                            */
/* Created:     Wed, 05 Oct 2005 07:36:00 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Thu, 17 Mar 2016 05:51:18 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    3816                                                         */
/*---------------------------------------------------------------------------*/
/* Revision:    1706                                                         */
/* Updated:     Sun, 06 Jun 2010 08:51:01 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Description: Add check free space on destination drive                    */
/*---------------------------------------------------------------------------*/
/* Revision:    1630                                                         */
/* Updated:     Mon, 22 Mar 2010 11:14:29 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Description: New file stamp.                                              */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"
#include "7zSfxModInt.h"
#include "ExtractEngine.h"

CSfxExtractEngine * SfxExtractEngine;

Int32 CSfxExtractEngine::m_ErrorCode = NArchive::NExtract::NOperationResult::kOK;
HANDLE CSfxExtractEngine::m_hExtractThread;

// 7zSFX 0006: 对话框创建尝试结束的信号，避免工作线程在 hwndExtractDlg 上无限死等
// 主线程 ExtractDialog() 返回后置 TRUE（无论成功/失败）；工作线程收到后不再等待
static volatile bool s_fExtractDialogDone = false;

using namespace NWindows;


STDMETHODIMP CSfxExtractEngine::SetTotal( UInt64 size )
{
#ifdef _SFX_USE_CHECK_FREE_SPACE
	UInt64 ui64Free;
	if( (MiscFlags&MISCFLAGS_NO_CHECK_DISK_FREE) == 0 &&
			::GetDiskFreeSpaceEx( extractPath, (PULARGE_INTEGER)&ui64Free, NULL, NULL ) != FALSE && ui64Free < size )
	{
		if( ShowSfxWarningDialog( GetLanguageString(STR_DISK_FREE_SPACE) ) != IDOK )
		{
			// 7zSFX 0007: 用户选择取消后置全局取消标志，解压线程在 SetCompleted/GetStream
			// 检查点（E_ABORT）逐文件中止；m_ErrorCode 仍走 seCreateFile 静默分支，不弹重复错误框
			fCancelExtract = TRUE;
			m_ErrorCode = SfxErrors::seCreateFile; // fake error code for prevent "Internal error" dialog
			return E_FAIL;
		}
		MiscFlags |= MISCFLAGS_NO_CHECK_DISK_FREE;
	}
#endif // _SFX_USE_CHECK_FREE_SPACE
	::SendMessage( hwndExtractDlg, WM_7ZSFX_SETTOTAL, 0, (LPARAM)&size );
	return S_OK;
}

STDMETHODIMP CSfxExtractEngine::SetCompleted( const UInt64 *completeValue )
{
	if( fCancelExtract != FALSE )
		return E_ABORT;
	if( completeValue != NULL )
		::SendMessage( hwndExtractDlg, WM_7ZSFX_SETCOMPLETED, 0, (LPARAM)completeValue );
//#if defined(_DEBUG)
//		Sleep( 20 );
//#endif
	return S_OK;
}

STDMETHODIMP CSfxExtractEngine::PrepareOperation( Int32 askExtractMode )
{
  m_extractMode = FALSE;
  
  if( askExtractMode == NArchive::NExtract::NAskMode::kExtract )
	  m_extractMode = TRUE;

  return S_OK;
}

STDMETHODIMP CSfxExtractEngine::SetOperationResult( Int32 resultEOperationResult )
{
	if( resultEOperationResult != NArchive::NExtract::NOperationResult::kOK )
	{
		m_ErrorCode = resultEOperationResult;
		return E_FAIL;
	}

	if( m_outFileStream != NULL )
		m_outFileStreamSpec->SetLastWriteTime( &m_processedFileInfo.UTCLastWriteTime );
	m_outFileStream.Release();
	if( m_extractMode != FALSE )
		SetFileAttributes( m_diskFilePath, m_processedFileInfo.Attributes );
	return S_OK;
}

STDMETHODIMP CSfxExtractEngine::SayInternalError( Int32 errc, DWORD dwLastError )
{
	::SetLastError( dwLastError );
	if( errc == SfxErrors::seCreateFile )
		SfxErrorDialog( TRUE, ERR_CREATE_FILE, (LPCWSTR)m_diskFilePath );
	else
	{
		if( errc == SfxErrors::seOverwrite )
			SfxErrorDialog( TRUE, ERR_OVERWRITE, (LPCWSTR)m_diskFilePath );
	}
	return SetOperationResult( errc );
}

STDMETHODIMP CSfxExtractEngine::GetStream( UInt32 index, ISequentialOutStream **outStream, Int32 askExtractMode )
{
	if( fCancelExtract != FALSE )
		return E_ABORT;
	*outStream = NULL;
	if( askExtractMode != NArchive::NExtract::NAskMode::kExtract )
		 return S_OK;

	m_outFileStream.Release();

	NCOM::CPropVariant propVariantName;
	RINOK( gSfxArchive.GetProperty(index, kpidPath, &propVariantName) );
	CSfxStringU fullPath;
	if( propVariantName.vt == VT_EMPTY || propVariantName.vt != VT_BSTR )
	{
		return SetOperationResult( SfxErrors::sePropVariant1 );
	}

	fullPath = propVariantName.bstrVal;
	m_diskFilePath = m_directoryPath + fullPath;

	NCOM::CPropVariant propVariant;
	RINOK(gSfxArchive.GetProperty(index, kpidAttrib, &propVariant));

	if (propVariant.vt == VT_EMPTY)
		m_processedFileInfo.Attributes = 0;
	else
	{
		if (propVariant.vt != VT_UI4)
			return SetOperationResult( SfxErrors::sePropVariant2 );
		m_processedFileInfo.Attributes = propVariant.ulVal;
	}

	RINOK(gSfxArchive.GetProperty(index, kpidIsDir, &propVariant));
	m_processedFileInfo.IsDirectory = (propVariant.boolVal != VARIANT_FALSE) ? TRUE : FALSE;

	/*
	BOOL isAnti = FALSE;
	{
		NCOM::CPropVariant propVariantTemp;
		RINOK(m_archiveHandler->GetProperty(index, kpidIsAnti,&propVariantTemp));
		if (propVariantTemp.vt == VT_BOOL)
			isAnti = (propVariantTemp.boolVal != VARIANT_FALSE) ? TRUE : FALSE;
	}
	if( isAnti != FALSE )
	{
		return SetOperationResult( SfxErrors::seAnti );
	}*/

	RINOK(gSfxArchive.GetProperty(index, kpidMTime, &propVariant));
	SYSTEMTIME	currTime;
	switch( propVariant.vt )
	{
	case VT_EMPTY:
		::GetLocalTime( &currTime );
		::SystemTimeToFileTime( &currTime, &m_processedFileInfo.UTCLastWriteTime );
		break;
	case VT_FILETIME:
		m_processedFileInfo.UTCLastWriteTime = propVariant.filetime;
		break;
	default:
		return SetOperationResult( SfxErrors::sePropVariant3 );
	}

	if( m_processedFileInfo.IsDirectory != FALSE )
	{
		if( CreateFolderTree( (LPCWSTR)m_diskFilePath ) == FALSE )
			return SetOperationResult( SfxErrors::seCreateFolder );
		return S_OK;
	}
		
	switch( GetOverwriteMode( m_diskFilePath, &m_processedFileInfo.UTCLastWriteTime ) )
	{
	case SFX_OM_SKIP:
		return S_OK;
	case SFX_OM_ERROR:
		return SayInternalError( SfxErrors::seOverwrite, ::GetLastError() );
	}

	m_outFileStreamSpec = new COutFileStream;
	CMyComPtr<ISequentialOutStream> outStreamLoc(m_outFileStreamSpec);
	if( m_outFileStreamSpec->Create_ALWAYS( m_diskFilePath ) /* 7zSFX-cn: 26.06 API */ == false )
	{
		DWORD dwLastError = ::GetLastError();
		CSfxStringU filePath = m_diskFilePath;
		int nPos = GetDirectorySeparatorPos( filePath );
		if( nPos < 0 )
			return SayInternalError( SfxErrors::seCreateFile, dwLastError );
		filePath.ReleaseBuffer( nPos );
		if( CreateFolderTree( (LPCWSTR)filePath ) == FALSE )
			return SetOperationResult( SfxErrors::seCreateFolder );
		if( m_outFileStreamSpec->Create_ALWAYS( m_diskFilePath ) /* 7zSFX-cn: 26.06 API */ == false )
			return SayInternalError( SfxErrors::seCreateFile, ::GetLastError() );
	}
	m_outFileStream = outStreamLoc;
	*outStream = outStreamLoc.Detach();

	return S_OK;
}

HRESULT CSfxExtractEngine::Extract(LPCWSTR lpwszFolderName)
{
	SetDirectory( lpwszFolderName );

	SfxExtractEngine = this;
	DWORD dwThreadId;
	m_ErrorCode = NArchive::NExtract::NOperationResult::kOK;
	m_hExtractThread = ::CreateThread( NULL, 0, (LPTHREAD_START_ROUTINE)CSfxExtractEngine::ExtractThread, this, 0, &dwThreadId );

	if (m_hExtractThread != NULL)
	{
		if (GUIMode != GUIMODE_HIDDEN)
		{
			s_fExtractDialogDone = false;
			ExtractDialog();
			// 7zSFX 0006: 无论对话框创建成功与否，都通知工作线程停止等待
			s_fExtractDialogDone = true;
		}
		::WaitForSingleObject(m_hExtractThread, INFINITE);
	}

	// 7zSFX 0007: 先取线程退出码再关闭句柄，防止句柄泄漏；
	// m_hExtractThread 置 NULL 防重复关闭（OnCancel 路径此时对话框已结束，不再取用该句柄）
	BOOL fThreadCreated = (m_hExtractThread != NULL) ? TRUE : FALSE;
	BOOL fExitCodeValid = FALSE;
	DWORD dwExitCode = 0;
	if( fThreadCreated != FALSE )
	{
		fExitCodeValid = ::GetExitCodeThread( m_hExtractThread, &dwExitCode );
		::CloseHandle( m_hExtractThread );
		m_hExtractThread = NULL;
	}

	hwndExtractDlg = NULL;
	if( m_ErrorCode != NArchive::NExtract::NOperationResult::kOK )
	{
		switch( m_ErrorCode )
		{
		case NArchive::NExtract::NOperationResult::kUnsupportedMethod:
			SfxErrorDialog( FALSE, ERR_7Z_UNSUPPORTED_METHOD );
			break;
		case NArchive::NExtract::NOperationResult::kCRCError:
			SfxErrorDialog( FALSE, ERR_7Z_CRC_ERROR );
			break;
		case NArchive::NExtract::NOperationResult::kDataError:
			SfxErrorDialog( FALSE, ERR_7Z_DATA_ERROR );
			break;
		case SfxErrors::seCreateFolder:
		case SfxErrors::seCreateFile:
		case SfxErrors::seOverwrite:
#ifdef SFX_CRYPTO
		case SfxErrors::seNoPassword:
#endif // SFX_CRYPTO
			break;
		default:
			SfxErrorDialog( FALSE, ERR_7Z_INTERNAL_ERROR, m_ErrorCode );
		}
		return E_FAIL;
	}

	if( fCancelExtract == FALSE )
	{
		// 7zSFX 0007: 退出码已在关闭句柄前取得（fExitCodeValid），此处仅判结果
		if( fExitCodeValid == FALSE || dwExitCode != S_OK )
		{
			if( (dwExitCode&((FACILITY_WIN32 << 16) | 0x80000000)) != ((FACILITY_WIN32 << 16) | 0x80000000) )
				SfxErrorDialog( FALSE, ERR_7Z_EXTRACT_ERROR1, dwExitCode );
			else
			{
				if( (dwExitCode&0xffff) != ERROR_OUTOFMEMORY || MiscFlags != -1 )
				{
					::SetLastError( dwExitCode&0xffff );
					SfxErrorDialog( TRUE, ERR_7Z_EXTRACT_ERROR2, dwExitCode );
				}
			}
			return E_FAIL;
		}
	}
	else
		return E_FAIL;

	return S_OK;
}

HRESULT WINAPI CSfxExtractEngine::ExtractThread(CSfxExtractEngine *pThis)
{
	if( GUIMode != GUIMODE_HIDDEN )
	{
		// 7zSFX 0006: 原无界死等——对话框创建失败时主线程与工作线程互锁；
		// 现在等待「句柄有效」或「主线程已结束对话框尝试」，再加 30 秒超时兜底
		DWORD dwWaitStart = ::GetTickCount();
		while( hwndExtractDlg == NULL && s_fExtractDialogDone == false &&
			   ::GetTickCount() - dwWaitStart < 30000 )
			Sleep( 20 );
	}
	HRESULT result = E_FAIL;
	UInt32 * indices = NULL;
	UInt32 num_indices = (UInt32)-1;
#ifdef _SFX_USE_EXTRACT_MASK
	if( pThis->m_numIndices > 0 && pThis->m_indices != NULL )
	{
		indices = pThis->m_indices;
		num_indices = pThis->m_numIndices;
	}
#endif // _SFX_USE_EXTRACT_MASK

	result = gSfxArchive.GetHandler()->Extract( indices, num_indices, 0, pThis );
	if( GUIMode != GUIMODE_HIDDEN && hwndExtractDlg != NULL )
		::EndDialog( hwndExtractDlg, 0 );

	return result;
}

#ifdef SFX_CRYPTO
STDMETHODIMP CSfxExtractEngine::CryptoGetTextPassword(BSTR *password)
{
	if( CSfxArchive::CPassword::GetTextPassword(password) != S_OK )
		return SetOperationResult( SfxErrors::seNoPassword );
	return S_OK;
}
#endif // SFX_CRYPTO

#ifdef _SFX_USE_EXTRACT_MASK
	#ifdef _SFX_USE_PREFIX_PLATFORM
		void CleanupExtractMaskPlatform( LPCWSTR lpwszConfigName )
		{
			LPCWSTR lpwszValue;
			int from = 0;
			while( (lpwszValue = GetTextConfigValue( lpwszConfigName, &from )) != NULL )
			{
				CSfxStringU tmp = lpwszValue;
				ReplaceVariablesEx(tmp);
				if( (lpwszValue = IsPrefixCurrentPlatform((LPCWSTR)tmp)) == NULL )
					gConfig.Delete(from);
				else
				{
					gConfig[from].String = lpwszValue;
					from++;
				}
			}
		}
	#endif // _SFX_USE_PREFIX_PLATFORM

	BOOL IsExtractCadidate( UInt32 index, LPCWSTR lpwszMaskName )
	{
		if( MyStringCompareNoCase(lpwszMaskName,CFG_EXTRACTMASK_INCLUDE) != 0 )
			return FALSE;
		return TRUE;
	}
#endif // _SFX_USE_EXTRACT_MASK

HRESULT ExtractArchive( const CSfxStringU &folderName )
{
	HRESULT hr = S_OK;
	MiscFlags &= ~(MISCFLAGS_LATE_PASSWORD);
	if( gSfxArchive.Open() == false )
	{
#ifdef SFX_CRYPTO
		SfxErrorDialog( FALSE,
			(CSfxArchive::CPassword::IsDefined() == false && CSfxArchive::CPassword::GetAttempts() == 0 ) ? ERR_NON7Z_ARCHIVE : ERR_7Z_DATA_ERROR );
#else
		SfxErrorDialog( FALSE, ERR_NON7Z_ARCHIVE );
#endif // SFX_CRYPTO
		return E_FAIL;
	}

	if( CreateFolderTree( (LPCWSTR)folderName ) == FALSE )
		return E_FAIL;

	// 7zSFX 0007: 有意不 delete——进程生命周期内至多创建一次，SfxExtractEngine 全局指针
	// 与对话框线程仍可能引用该对象，交由进程退出统一回收
	CSfxExtractEngine * extractEngine = new CSfxExtractEngine;

#ifdef _SFX_USE_EXTRACT_MASK
	#ifdef _SFX_USE_PREFIX_PLATFORM
		CleanupExtractMaskPlatform( CFG_EXTRACTMASK_INCLUDE );
		CleanupExtractMaskPlatform( CFG_EXTRACTMASK_EXCLUDE );
	#endif // _SFX_USE_PREFIX_PLATFORM
	LPCWSTR lpwsz1stMask = CFG_EXTRACTMASK_EXCLUDE;
	LPCWSTR lpwsz2ndMask = CFG_EXTRACTMASK_INCLUDE;
	if( MiscFlags&MISCFLAGS_EXTRACTMASK_INVERT )
	{
		// Inverting: first 'include', late 'exclude'
		lpwsz1stMask = CFG_EXTRACTMASK_INCLUDE;
		lpwsz2ndMask  = CFG_EXTRACTMASK_EXCLUDE;
	}
	if( GetTextConfigValue(lpwsz2ndMask) == NULL )
	{
		CTextConfigPair defMask;
		defMask.ID = lpwsz2ndMask;
		defMask.String = L"*";
		gConfig.Add( defMask );
	}

	UInt32 i, j, num_items = gSfxArchive.GetItemsCount();
	UInt32 * indices = new UInt32[num_items];
	for( i = j = 0; i < num_items; i++ )
	{
		NWindows::NCOM::CPropVariant prop;
		if( gSfxArchive.GetProperty(i, kpidPath, &prop) != S_OK || prop.vt != VT_BSTR )
			continue;

		CSfxStringU pathName = prop.bstrVal;
		LPCWSTR lpwszValue;
		BOOL mask_founded = FALSE;

		int from = 0;
		while( mask_founded == FALSE && (lpwszValue = GetTextConfigValue( lpwsz1stMask, &from )) != NULL )
		{
			from++;
			if( DoesWildcardMatchName(CSfxStringU(lpwszValue),pathName) != false )
			{
				if( IsExtractCadidate(i,lpwsz1stMask) != FALSE )
					indices[j++] = i;
				mask_founded = TRUE;
			}
		}

		from = 0;
		while( mask_founded == FALSE && (lpwszValue = GetTextConfigValue( lpwsz2ndMask, &from )) != NULL )
		{
			from++;
			if( DoesWildcardMatchName(CSfxStringU(lpwszValue),pathName) != false )
			{
				if( IsExtractCadidate(i,lpwsz2ndMask) != FALSE )
					indices[j++] = i;
				mask_founded = TRUE;
			}
		}
		// 7zSFX 0007: 移除 INVERT 模式的 second-mask fall-through（上游遗留缺陷）。
		// 原逻辑在 2ndMask==EXCLUDE（即仅 MiscFlags=32 时）把未命中任何掩码的文件无条件
		// 加入解压列表，与文档语义矛盾：docs/parameters.html 规定 mf32 下缺省 Exclude 自动
		// 使用 "*"（未命中 Include 的文件应被排除），默认模式（2ndMask==INCLUDE）本来就不
		// 会进入该分支，删除后默认模式行为不变。
		// if( mask_founded == FALSE &&
		// 		MyStringCompareNoCase(lpwsz2ndMask,CFG_EXTRACTMASK_EXCLUDE) == 0 &&
		// 			IsExtractCadidate(i,CFG_EXTRACTMASK_INCLUDE) != FALSE )
		// 	indices[j++] = i;
	}
	extractEngine->SetIndices( indices, j );
	if( j > 0 )
		hr = extractEngine->Extract( folderName );
	delete indices;
#else
	hr = extractEngine->Extract( folderName );
#endif // _SFX_USE_EXTRACT_MASK

	return hr;
}
