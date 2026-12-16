/*---------------------------------------------------------------------------*/
/* File:        archive.cpp                                                  */
/* Created:     Sat, 05 Mar 2016 22:41:49 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Last update: Fri, 01 Apr 2016 19:54:56 GMT                                */
/*              by Oleg N. Scherbakov, mailto:oleg@7zsfx.info                */
/* Revision:    27                                                           */
/*---------------------------------------------------------------------------*/
#include "stdafx.h"
#include "7zSfxModInt.h"

#ifdef SFX_CRYPTO
	bool		CSfxArchive::CPassword::m_fPasswordDefined = false;
	CSfxStringU	CSfxArchive::CPassword::m_strPassword;
	int			CSfxArchive::CPassword::m_nAttempts = 0;

	STDMETHODIMP CSfxArchive::CPassword::SetTotal(const UInt64 *files, const UInt64 *bytes) { return S_OK; }
	STDMETHODIMP CSfxArchive::CPassword::SetCompleted(const UInt64 *files, const UInt64 *bytes) { return S_OK; }
	HRESULT CSfxArchive::CPassword::GetTextPassword(BSTR *password)
	{
		if( IsDefined() != false || ((MiscFlags&MISCFLAGS_LATE_PASSWORD) == 0 && ShowDialog() != FALSE) )
			return StringToBstr(Get(), password);
		return E_FAIL;
	}
	BOOL CSfxArchive::CPassword::ShowDialog()
	{
		CSfxDialog_Password	passwdDialog;
		LPCWSTR pwd_text = (lpwszPasswordText != NULL) ? lpwszPasswordText : GetLanguageString(STR_PASSWORD_TEXT);
		if( passwdDialog.Show( SD_OKCANCEL, lpwszPasswordTitle, pwd_text, hwndExtractDlg ) != FALSE )
		{
			Set( passwdDialog.GetPassword() );
			return TRUE;
		}
		m_nAttempts++;
		return FALSE;
	}
#endif // SFX_CRYPTO

CSfxArchive::CSfxArchive()
{
	m_streamSpec = new CSfxInStream;
	m_stream = m_streamSpec;
	m_handler = new NArchive::N7z::CHandler;
	m_lpwszBatchInstall = L"\0";
	m_fUseAutoInstall = m_fAssumeYes = m_fNoRun = false;
}

UInt32 CSfxArchive::GetItemsCount()
{
	UInt32 num = 0;
	m_handler->GetNumberOfItems(&num);
	return num;
}

bool CSfxArchive::Init( LPCWSTR lpwszFileName )
{
	if( GetItemsCount() == 0 && m_streamSpec->GetStreamsCount() == 0 )
	{
		m_streamSpec->Seek( 0, STREAM_SEEK_SET, NULL );
		if( m_streamSpec->Open(lpwszFileName) == false )
			return false;
	}

	return true;
}

bool CSfxArchive::Open()
{
	HRESULT	result;

	if( GetItemsCount() > 0 )
		return true;

#ifdef SFX_CRYPTO
	CSfxArchive::CPassword * passwordCallback = new CSfxArchive::CPassword;
	m_stream->Seek( 0, STREAM_SEEK_SET, NULL );
	result = m_handler->Open( m_stream, &kMaxCheckStartPosition, passwordCallback );
#else
	result = m_handler->Open( m_stream, &kMaxCheckStartPosition, NULL );
#endif // SFX_CRYPTO
	if( result == S_OK )
		return true;
	return false;
}

// 7zSFX 0007: VolumeNameStyle 影响分卷命名（SfxInStream GetVolumesName），但分卷流在 Init()
// 阶段按默认方案（style 0）打开，此时配置尚未解析；配置解析完成后重开分卷流使方案 1 生效。
// CSfxInStream::Open 内部完成 Streams 清空、分卷重建与 CMultiStream::Init，无需额外 Seek。
// 已知限制：若压缩包内嵌配置再次改写 VolumeNameStyle（main.cpp Open 后重读配置），
// 此处不重开——该场景要求在归档打开成功后重试打开流，收益极低，维持最小改动。
bool CSfxArchive::ReopenStream( LPCWSTR lpwszFileName )
{
	return m_streamSpec->Open( lpwszFileName );
}

