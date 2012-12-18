
// AQNfcProcSampleDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


// CAQNfcProcSampleDlg 대화 상자

namespace TMFlagH
{
	enum Enum{
		TMFH_0 = 0x0000,
		TMFH_1 = 0x0001,
		TMFH_2 = 0x0002,
		TMFH_3 = 0x0003,
		TMFH_4 = 0x0004,
		TMFH_5 = 0x0005,
		TMFH_6 = 0x0006,
		TMFH_7 = 0x0007,
		TMFH_8 = 0x0008,
		TMFH_9 = 0x0009
	};
}
namespace TMFlagL
{
	enum Enum{
		TMFL_0 = 0x0000,
		TMFL_1 = 0x0001,
		TMFL_2 = 0x0002,
		TMFL_3 = 0x0003,
		TMFL_4 = 0x0004,
		TMFL_5 = 0x0005,
		TMFL_6 = 0x0006,
		TMFL_7 = 0x0007,
		TMFL_8 = 0x0008,
		TMFL_9 = 0x0009
	};
}
class CAQNfcProcSampleDlg : public CDialog
{

	//AQ Device 객체
	CAQdeviceCmd AQDevice;
	//실행 상태 판단
	AQErrorCode::Enum bAQStart;
	//
	AQNfcStartMode::Enum NfcMode;

	int strSettingLength;
	CString strMaxData;
	//
	BOOL bP2pClientMode;


// 생성입니다.
public:
	CAQNfcProcSampleDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AQNFCPROCSAMPLE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	//이벤트에 대한 처리 메시지 함수
	afx_msg LRESULT OnIpcAtomMessage(WPARAM wParam, LPARAM lParam);
	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);

	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
	DWORD  ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);

	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);

	//
	BOOL NfcStartMode(BYTE StartMode);
	//AQ Nfc 기본 세팅
	BOOL initAQNafcModeul();
	//
	CString byteToHexbyteValue(byte* data, int len);
	//
	void  TransferMessage(CString dat, TMFlagL::Enum Wparaml=TMFlagL::TMFL_0, TMFlagH::Enum Wparamh=TMFlagH::TMFH_0);
	void  TransferMessage(void* dat, int len, TMFlagL::Enum Wparaml=TMFlagL::TMFL_0, TMFlagH::Enum Wparamh=TMFlagH::TMFH_0);
public:
	CListBox m_DataPrint;
	void SetListBoxHorizonalScroll();
	afx_msg void OnBnClickedNfcstart();
	afx_msg void OnBnClickedNfcmodeselect();
	afx_msg void OnBnClickedDataprintclear();
	afx_msg void OnBnClickedNfcstop();
	afx_msg void OnBnClickedNdefwrite();
	CComboBox m_modeString;
	CButton m_nfcstart;
	CButton m_nfcstop;
	CButton m_nfcselect;
	CButton m_ndefwrite;
};
