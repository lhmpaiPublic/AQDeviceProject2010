
// AQNfcProcSampleDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQNfcProcSample.h"
#include "AQNfcProcSampleDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CAQNfcProcSampleDlg 대화 상자




CAQNfcProcSampleDlg::CAQNfcProcSampleDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAQNfcProcSampleDlg::IDD, pParent),
	bAQStart(AQErrorCode::Any_E_None),
	NfcMode(AQNfcStartMode::Mode_None),
	bP2pClientMode(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAQNfcProcSampleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DATAPRINT, m_DataPrint);
	DDX_Control(pDX, IDC_MODESTRING, m_modeString);
	DDX_Control(pDX, IDC_NFCSTART, m_nfcstart);
	DDX_Control(pDX, IDC_NFCSTOP, m_nfcstop);
	DDX_Control(pDX, IDC_NFCMODESELECT, m_nfcselect);
	DDX_Control(pDX, IDC_NDEFWRITE, m_ndefwrite);
}

BEGIN_MESSAGE_MAP(CAQNfcProcSampleDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	//프로세서 간 통신
	ON_MESSAGE(WM_IPCATOM, OnIpcAtomMessage)
	ON_BN_CLICKED(IDC_NFCSTART, &CAQNfcProcSampleDlg::OnBnClickedNfcstart)
	ON_BN_CLICKED(IDC_NFCMODESELECT, &CAQNfcProcSampleDlg::OnBnClickedNfcmodeselect)
	ON_BN_CLICKED(IDC_DATAPRINTCLEAR, &CAQNfcProcSampleDlg::OnBnClickedDataprintclear)
	ON_BN_CLICKED(IDC_NFCSTOP, &CAQNfcProcSampleDlg::OnBnClickedNfcstop)
	ON_BN_CLICKED(IDC_NDEFWRITE, &CAQNfcProcSampleDlg::OnBnClickedNdefwrite)
END_MESSAGE_MAP()


// CAQNfcProcSampleDlg 메시지 처리기

BOOL CAQNfcProcSampleDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	m_modeString.SetItemHeight(-1,25);
	m_modeString.AddString("Reader");
	m_modeString.AddString("Card");
	m_modeString.AddString("P2P");
	m_modeString.SetCurSel(0);

	strMaxData = _T("");
	strSettingLength = 0;
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CAQNfcProcSampleDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CAQNfcProcSampleDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CAQNfcProcSampleDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQNfcProcSampleDlg::CardEventFunc(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	CAQNfcProcSampleDlg* mdlg = (CAQNfcProcSampleDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD  CAQNfcProcSampleDlg::CardEventMessage(AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case AQEventCardKind::FieldOn:
		{
			TransferMessage(_T("FieldOn"));
		}break;
	case AQEventCardKind::CardDeactivated:
		{
			TransferMessage(_T("CardDeactivated"));
		}break;
	case AQEventCardKind::CardActivated:
		{
			TransferMessage(_T("CardActivated"));
		}break;
	case AQEventCardKind::FieldOff:
		{
			TransferMessage(_T("FieldOff"));
		}break;
	case AQEventCardKind::Transaction:
		{
			TransferMessage(_T("Transaction"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQNfcProcSampleDlg::ReaderEventFunc(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	CAQNfcProcSampleDlg* mdlg = (CAQNfcProcSampleDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
DWORD  CAQNfcProcSampleDlg::ReaderEventMessage(AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen)
{
	AQErrorCode::Enum error;
	switch(readkind)
	{
	case AQEventReaderKind::TargetDiscovered:
		{
			TransferMessage(_T("TargetDiscovered"));

			ReaderModeDiscovered::Enum targettype = (ReaderModeDiscovered::Enum)eventdata[0];
			switch(targettype)
			{
			case ReaderModeDiscovered::TypeA:
				{
					TransferMessage(_T("TypeA"));
				}break;
			case ReaderModeDiscovered::MifareEtcTag:
				{
					TransferMessage(_T("MifareEtcTag"));

					// 받은 데이터 길이
					byte RespData[MAX_COMMANDDATA];
					//받은 데이터 길이
					int Resplen=MAX_COMMANDDATA;
					memset(&RespData[0], NULL, MAX_COMMANDDATA);
					int datapos = 0;
					error = AQDevice.MIFARERead(0, 4, &RespData[datapos], Resplen);
					if(error!=AQErrorCode::Any_Ok)
					{
						break;
					}
					if(RespData[0] == 0x03)
					{
						datapos+=Resplen;
						int readlen = RespData[1]+3;
						for (int i = 8; ; i+=4)
						{
							error = AQDevice.MIFARERead(0, i, &RespData[datapos], Resplen);
							if(error!=AQErrorCode::Any_Ok)
							{
								break;
							}
							datapos+=Resplen;
							if(datapos > readlen)
								break;
						}
						if(error==AQErrorCode::Any_Ok)
						{
							UINT len = datapos;
							TransferMessage(&RespData[0], len, TMFlagL::TMFL_0, TMFlagH::TMFH_6);
						}
					}
					else
					{
						TransferMessage(_T("Not Mifare Format!!"));
					}

				}break;
			case ReaderModeDiscovered::Mifare1k4k:
				{
					TransferMessage(_T("Mifare1k4k"));
				}break;
			case ReaderModeDiscovered::TypeB:
				{
					TransferMessage(_T("TypeB"));
				}break;
			case ReaderModeDiscovered::Felica:
				{
					TransferMessage(_T("Felica"));
				}break;
			case ReaderModeDiscovered::JewelTopaz:
				{
					TransferMessage(_T("JewelTopaz"));
				}break;
			case ReaderModeDiscovered::Iso15693:
				{
					TransferMessage(_T("JewelTopaz"));
				}break;
			}
		}break;
	case AQEventReaderKind::TargetEventLost:
		{
			//DebugEditCall(_T("TargetEventLost"));
			if(AQDevice.PollingReStart()!=AQErrorCode::Any_Ok)
			{
				//전체 디바이스 Rest
				if(AQDevice.ModeReset_init())
				{
				}
			}
			TransferMessage(_T("TagLost"));
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
DWORD WINAPI CAQNfcProcSampleDlg::P2pEventFunc(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	CAQNfcProcSampleDlg* mdlg = (CAQNfcProcSampleDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CAQNfcProcSampleDlg::P2pEventMessage(AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case AQEventP2PKind::NfcActivated:
		{
			TransferMessage(_T("NfcActivated"));
		}break;
	case AQEventP2PKind::NfcDeactivated:
		{
			TransferMessage(_T("NfcDeactivated"));
		}break;
	case AQEventP2PKind::NfcReciveData:
		{
			TransferMessage(_T("NfcReciveData"));
		}break;
	case AQEventP2PKind::NfcNppData:
		{
			TransferMessage(_T("NfcNppData"));

			if(eventdatalen>=0)
			{
				//길이 카피
				int ndeflen=0;
				byte bklen[4];

				//P2P Server 수신 데이터 길이
				bklen[3] =  eventdata[0];
				bklen[2] =  eventdata[1];
				bklen[1] =  eventdata[2];
				bklen[0] =  eventdata[3];
				memcpy(&ndeflen, bklen, 4);

				TransferMessage(&eventdata[4], ndeflen, TMFlagL::TMFL_0, TMFlagH::TMFH_5);
			}
		}break;
	case AQEventP2PKind::Llcp_Activated:
		{
			TransferMessage(_T("Llcp_Activated"));
		}break;
	case AQEventP2PKind::Llcp_DeActivated:
		{
			TransferMessage(_T("Llcp_DeActivated"), TMFlagL::TMFL_0, TMFlagH::TMFH_7);
		}break;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CAQNfcProcSampleDlg::OnIpcAtomMessage(WPARAM wParam, LPARAM lParam)
{
	AQErrorCode::Enum error;
	switch (HIWORD(wParam))
	{
	case TMFlagH::TMFH_0:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			//출력 카운트
			static UINT logcount = 0;
			CString str;
			str.Format(_T("%08X : %s"), logcount++, (char*)vc_b);

			//Listbox 스크롤 길이 계산을 위한 값
			if(strSettingLength < str.GetLength())
			{
				strMaxData = str;
			}
			//Listbox에 추가
			m_DataPrint.AddString(str);
			//스크롤 길이 설정
			SetListBoxHorizonalScroll();

		}break;
	case TMFlagH::TMFH_1:
		{
			if(bAQStart==AQErrorCode::Any_Ok)
			{
				TCHAR buf[MAX_COMMANDDATA];
				memset(buf, 0, MAX_COMMANDDATA);
				UINT u = GlobalGetAtomName((ATOM)wParam, buf, MAX_COMMANDDATA);
			}
		}break;
	case TMFlagH::TMFH_2:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			switch(NfcMode&0xF0)
			{
			case AQNfcStartMode::CardMode:
				{
					error = AQDevice.AQDeviceNFCData((char*)vc_b, MAX_COMMANDDATA);
					if(error==AQErrorCode::Any_Ok)
					{
						TransferMessage(_T("Card Mode Data Write 성공"));
					}
					else
					{
						TransferMessage(_T("Card Mode Data Write 실패"));
					}
				}break;
			case AQNfcStartMode::P2PMode:
				{
					error = AQDevice.AQDeviceNFCData((char*)vc_b, MAX_COMMANDDATA);
					if(error==AQErrorCode::Any_Ok)
					{
						bP2pClientMode = TRUE;
						TransferMessage(_T("P2P Client Mode Data Write 성공"));
					}
					else
					{
						bP2pClientMode = FALSE;
						TransferMessage(_T("P2P Client Mode Data Write 실패"));
					}
				}break;
			default:
				{
					TransferMessage(_T("write 가능한 Mode가 아니다"));
				}break;
			}
		}break;
	case TMFlagH::TMFH_5:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			TransferMessage(_T("P2p NDEF Data Parser"));
			int lenless = len;
			int pos = 0;
			CString strvalue;
			strvalue.Format(_T("받은Hex Data : %s"), byteToHexbyteValue(&vc_b[pos], lenless));
			TransferMessage(strvalue);
			while (TRUE)
			{
				int temppos = 0;
				byte ParserTemp11[MAX_COMMANDDATA];
				int ParserTemp11len=MAX_COMMANDDATA;
				AQErrorCode::Enum er = AQDevice.NFCDataParser(&vc_b[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
				if(er == AQErrorCode::Any_Ok)
				{
					TransferMessage((char*)ParserTemp11);
					lenless -= temppos;
					pos += temppos;
					if(lenless<=0)
					{
						break;
					}
				}
				else
				{
					TransferMessage(_T("Not Ndef Format Data!!"));
					break;
				}
			}
		}break;
	case TMFlagH::TMFH_6:
		{
			// 받은 데이터 길이
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			if(vc_b[0] == 0x03)
			{
				//타입 카드 Read 했을 경우
				int lenless = vc_b[1];
				int pos = 2;

				CString strvalue;
				strvalue.Format(_T("받은Hex Data : %s"), byteToHexbyteValue(&vc_b[pos], lenless));
				TransferMessage(strvalue);

				while (TRUE)
				{
					int temppos = 0;
					byte ParserTemp11[MAX_COMMANDDATA];
					int ParserTemp11len=MAX_COMMANDDATA;
					AQErrorCode::Enum er = AQDevice.NFCDataParser(&vc_b[pos], lenless, temppos, ParserTemp11, ParserTemp11len);
					if(er == AQErrorCode::Any_Ok)
					{
						TransferMessage(ParserTemp11, ParserTemp11len);
						lenless -= temppos;
						pos += temppos;
						if(lenless<=0)
						{
							break;
						}
					}
					else
					{
						TransferMessage(_T("Not Ndef Format Data!!"));
						break;
					}
				}
			}
			else
			{
				TransferMessage(_T("Not Ultralight Mifare Format Data!!"));
			}

		}break;
	case TMFlagH::TMFH_7:
		{
			byte vc_b[MAX_COMMANDDATA]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

			TransferMessage(vc_b, len);

			CString str(vc_b);
			if(str.Compare(_T("Llcp_DeActivated"))==0)
			{
				switch(NfcMode&0xF0)
				{
				case AQNfcStartMode::P2PMode:
					{
						if(bP2pClientMode)
						{
							CString TagSample = _T("URLN,secnfc://,ad:galaxy note");
							TransferMessage(TagSample, TMFlagL::TMFL_0, TMFlagH::TMFH_2);
						}
						else
						{
							//P2P 서버모드 세팅
							AQErrorCode::Enum error = AQDevice.NPPServer();
							if(error == AQErrorCode::Any_Ok)
							{
								TransferMessage(_T("P2P Server Ok"));

							}
							else
							{
								TransferMessage(_T("P2P Server Fail"));
							}
						}
					}break;
				}
			}
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CAQNfcProcSampleDlg::NfcStartMode(BYTE StartMode)
{
	NfcMode = AQNfcStartMode::Mode_None;
	bP2pClientMode = FALSE;
	// TODO: 여기에 구현 코드를 추가합니다.
	switch(StartMode)
	{
	case AQNfcStartMode::ReaderMode_TypeA:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeA)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::ReaderMode_TypeA;
				TransferMessage(_T("ReaderMode_TypeA"));
			}
		}break;
	case AQNfcStartMode::ReaderMode_TypeB:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_TypeB)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::ReaderMode_TypeB;
				TransferMessage(_T("ReaderMode_TypeB"));
			}
		}break;
	case AQNfcStartMode::ReaderMode_Felica212:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Felica212)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::ReaderMode_Felica212;
				TransferMessage(_T("ReaderMode_Felica212"));
			}
		}break;
	case AQNfcStartMode::ReaderMode_Felica424:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Felica424)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::ReaderMode_Felica424;
				TransferMessage(_T("ReaderMode_Felica424"));
			}
		}break;
	case AQNfcStartMode::ReaderMode_Iso15693:
		{
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, AQPollingReaderType::Reader_Iso15693)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::ReaderMode_Iso15693;
				TransferMessage(_T("ReaderMode_Iso15693"));
			}
		}break;
	case AQNfcStartMode::P2PMode_106Kpassive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_106Kpassive)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::P2PMode_106Kpassive;
				TransferMessage(_T("P2PMode_106Kpassive"));

				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("P2P Server Ok"));
				}
				else
				{
					TransferMessage(_T("P2P Server Fail"));
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_212Kpassive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_212Kpassive)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::P2PMode_212Kpassive;
				TransferMessage(_T("P2PMode_212Kpassive"));

				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("P2P Server Ok"));
				}
				else
				{
					TransferMessage(_T("P2P Server Fail"));
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_424Kpassive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_424Kpassive)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::P2PMode_424Kpassive;
				TransferMessage(_T("P2PMode_424Kpassive"));

				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("P2P Server Ok"));
				}
				else
				{
					TransferMessage(_T("P2P Server Fail"));
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_106Kactive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_106Kactive)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::P2PMode_106Kactive;
				TransferMessage(_T("P2PMode_106Kactive"));

				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("P2P Server Ok"));
				}
				else
				{
					TransferMessage(_T("P2P Server Fail"));
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_212Kactive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_212Kactive)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::P2PMode_212Kactive;
				TransferMessage(_T("P2PMode_212Kactive"));

				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("P2P Server Ok"));
				}
				else
				{
					TransferMessage(_T("P2P Server Fail"));
				}
			}
		}break;
	case AQNfcStartMode::P2PMode_424Kactive:
		{
			if(AQDevice.SetNFCP2PMode(P2pEventFunc, AQPollingP2PType::P2P_424Kactive)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::P2PMode_424Kactive;
				TransferMessage(_T("P2PMode_424Kactive"));

				AQErrorCode::Enum error = AQDevice.NPPServer();
				if(error == AQErrorCode::Any_Ok)
				{
					TransferMessage(_T("P2P Server Ok"));
				}
				else
				{
					TransferMessage(_T("P2P Server Fail"));
				}
			}
		}break;
	case AQNfcStartMode::CardMode_Hostcard:
		{
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Hostcard)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::CardMode_Hostcard;
				TransferMessage(_T("CardMode_Hostcard"));
			}
		}break;
	case AQNfcStartMode::CardMode_Swpcard:
		{
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Swpcard)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::CardMode_Swpcard;
				TransferMessage(_T("CardMode_Swpcard"));
			}
		}break;
	case AQNfcStartMode::CardMode_Wicard:
		{
			if(AQDevice.SetNFCCardMode(CardEventFunc, AQPollingCardType::Card_Wicard)==AQErrorCode::Any_Ok)
			{
				NfcMode = AQNfcStartMode::CardMode_Wicard;
				TransferMessage(_T("CardMode_Wicard"));
			}
		}break;
	}
	return  NfcMode != AQNfcStartMode::Mode_None;
}
BOOL CAQNfcProcSampleDlg::initAQNafcModeul()
{
#ifdef _DEBUG
	if(AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll_Logfile.dll")))
	{
#else
	if(AQDevice.initAQdeviceCmd(m_hWnd, _T("AQdeviceDll.dll")))
	{
#endif
		bAQStart = AQDevice.AQNFCManager(this);
	}
	switch(bAQStart)
	{
	case AQErrorCode::Any_Ok:
		{
			TransferMessage(_T("NFC init Ok"));
		}
		break;
	case AQErrorCode::Any_E_NotNfcOpen:
		{
			TransferMessage(_T("NFC Open Fail"));
		}
		break;
	case AQErrorCode::Any_E_NotSerialPort:
		{
			TransferMessage(_T("Serial Connect Fault"));
		}
		break;
	case AQErrorCode::Any_E_NotLoadLib:
		{
			TransferMessage(_T("Not Lib Find"));
		}
		break;
	}
	return bAQStart==AQErrorCode::Any_Ok;
}
void CAQNfcProcSampleDlg::OnBnClickedNfcstart()
{
	if(bAQStart==AQErrorCode::Any_Ok)
		return;
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(initAQNafcModeul())
	{
		TransferMessage(_T("NfcStart SUCCEEDED"));
		m_nfcstart.EnableWindow(FALSE);
	}
	else
	{
		TransferMessage(_T("NfcStart FILED"));
	}
}

void CAQNfcProcSampleDlg::OnBnClickedNfcmodeselect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	switch(m_modeString.GetCurSel())
	{
	case 0:
		{
			//리더모드 스타트
			if(NfcStartMode(AQNfcStartMode::ReaderMode_TypeA))
			{
				TransferMessage(_T("Reader Mode Setting Ok"));
			}			
		}
		break;
	case 1:
		{
			//카드 모드 스타트
			if(NfcStartMode(AQNfcStartMode::CardMode_Hostcard))
			{
				TransferMessage(_T("Card Mode Setting Ok"));
			}			
		}
		break;
	case 2:
		{
			//P2P 모드 스타트
			if(NfcStartMode(AQNfcStartMode::P2PMode_424Kpassive))
			{
				TransferMessage(_T("P2P Mode Setting Ok"));
			}			
		}
		break;
	}
}

void CAQNfcProcSampleDlg::OnBnClickedDataprintclear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_DataPrint.ResetContent();
}

void CAQNfcProcSampleDlg::OnBnClickedNfcstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bAQStart==AQErrorCode::Any_Ok)
	{
		m_nfcstart.EnableWindow(FALSE);
		m_nfcstop.EnableWindow(FALSE);
		m_nfcselect.EnableWindow(FALSE);
		m_ndefwrite.EnableWindow(FALSE);
		AQDevice.Release(); bAQStart = AQErrorCode::Any_E_None;
		m_nfcstart.EnableWindow(TRUE);
		m_nfcstop.EnableWindow(TRUE);
		m_nfcselect.EnableWindow(TRUE);
		m_ndefwrite.EnableWindow(TRUE);

		TransferMessage(_T("NfcStop"));
	}
}

void CAQNfcProcSampleDlg::OnBnClickedNdefwrite()
{
	//URI 타입 Write (NDEF 포맷으로 데이터 write)
	//전송할 데이터가 2개 이상(URLN으로 시작하여 (,)콤마로 개수 구분)
	CString TagSample = _T("URLN,secnfc://,ad:galaxy note");
	//CString TagSample = _T("URLN4L,http://www.google.co.kr,http://www.imyq.co.kr");
	//CString TagSample = _T("URLN4L,http://www.google.co.kr,http://www.imyq.co.kr");
	//전송할 데이터가 1개일 경우(URLBASE로 시작 1개의 uri wirte)
	//CString TagSample = _T("URLBASE,http://www.google.co.kr");

	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//NFC Tag Write 
	TransferMessage(TagSample, TMFlagL::TMFL_0, TMFlagH::TMFH_2);

//직접 써도 됨
// 	switch(NfcMode)
// 	{
// 	case AQNfcStartMode::CardMode_Hostcard:
// 		{
// 			error = AQDevice.AQDeviceNFCData(TagSample.GetBuffer(0), MAX_COMMANDDATA);
// 			if(error==AQErrorCode::Any_Ok)
// 			{
// 				TransferMessage(_T("Card Mode Data Write 성공"));
// 			}
// 			else
// 			{
// 				TransferMessage(_T("Card Mode Data Write 실패"));
// 			}
// 		}break;
// 	default:
// 		{
// 			TransferMessage(_T("Card Mode가 아니다"));
// 		}break;
// 	}
}

void CAQNfcProcSampleDlg::SetListBoxHorizonalScroll()
{
	int listitemlen = m_DataPrint.GetCount();
	if(strMaxData.GetLength())
	{
		strSettingLength = strMaxData.GetLength();
		int nMaxLength = m_DataPrint.GetDC()->GetTextExtent(strMaxData).cx;
		strMaxData = _T("");
		m_DataPrint.SetHorizontalExtent(nMaxLength);
	}
	m_DataPrint.SetCurSel(listitemlen-1);
}
static char hexChar[] = {
	0x30 , 0x31 , 0x32 , 0x33 ,
	0x34 , 0x35 , 0x36 , 0x37 ,
	0x38 , 0x39 , 0x41 , 0x42 ,
	0x43 , 0x44 , 0x45 , 0x46 
};
CString CAQNfcProcSampleDlg::byteToHexbyteValue(byte* data, int len) 
{
	CString hex="";
	for (int i = 0, h = 0; i < len; i++, h+=2) {
		hex += hexChar[(data[i]&0xF0)>>4];
		hex += hexChar[(data[i]&0x0F)];
	}
	return hex;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CAQNfcProcSampleDlg::TransferMessage(CString dat, TMFlagL::Enum Wparaml, TMFlagH::Enum Wparamh)
{
	UINT len = dat.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], dat.GetBuffer(0), len);
	PostMessage(WM_IPCATOM,MAKEWPARAM(Wparaml, Wparamh),(LPARAM)data);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void  CAQNfcProcSampleDlg::TransferMessage(void* dat, int len, TMFlagL::Enum Wparaml, TMFlagH::Enum Wparamh)
{
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], dat, len);
	PostMessage(WM_IPCATOM,MAKEWPARAM(Wparaml, Wparamh),(LPARAM)data);
}