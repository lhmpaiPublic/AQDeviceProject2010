
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQdeviceCmd::CAQdeviceCmd(void):
m_module(NULL),
bLoadModule(FALSE),
AQInstance(NULL),
mp_AQNFCManager(NULL),
mp_AQNFCDestroy(NULL),
mp_getInstance(NULL),
mp_ReleaseInstance(NULL),
mp_initDevice(NULL),
mp_SetFirstNFCCardModeSetting(NULL),
mp_SetFirstNFCReaderModeSetting(NULL),
mp_SetFirstNFCP2PModeSetting(NULL),
mp_SetNFCCardMode(NULL),
mp_SetNFCReaderMode(NULL),
mp_SetNFCP2PMode(NULL),
mp_ModeReset_init(NULL),
mp_GetNFCCommandErrorData(NULL),
mp_PollingStart(NULL),
mp_PollingReStart(NULL),
mp_PollingStop(NULL),
mp_SESSIONClose(NULL),
mp_AQDeviceVersion(NULL),
mp_NfcApduCommand(NULL),
mp_NDEFDataWrite(NULL),
mp_NDEFDataRead(NULL),
mp_JEWELTOPAZCmdResp(NULL),
mp_ISO15693CmdResp(NULL),
mp_ISO7816Open(NULL),
mp_ISO7816Close(NULL),
mp_ISO7816CmdResp(NULL),
mp_NFCIp1Send(NULL),
mp_NPPServer(NULL),
mp_NPPClient(NULL),
mp_MIFAREAuth(NULL),
mp_MIFARERead(NULL),
mp_MIFAREWrite(NULL),
mp_NDEFUriParser(NULL),
mp_NDEFMifareUriParser(NULL),
mp_NDEFMediaTextParser(NULL),
mp_NDEFMediaApplicationParser(NULL),
mp_ActiveUriDataWrite(NULL),
mp_ActiveMifareUriDataWrite(NULL),
mp_ActiveMediaTextDataWrite(NULL),
mp_ActiveMediaApplicationDataWrite(NULL),
mp_CommandNFCData(NULL),
mp_AQDeviceNFCData(NULL),
mp_NFCDataParser(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQdeviceCmd::~CAQdeviceCmd(void)
{
	Release();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAQdeviceCmd::Release(void)
{
	if( bLoadModule && m_module!=NULL)
	{
		ReleaseInstance();
		::FreeLibrary(m_module);
	}
	m_module=NULL;
	bLoadModule=FALSE;
	AQInstance=NULL;
	mp_AQNFCManager=NULL;
	mp_AQNFCDestroy=NULL;
	mp_getInstance=NULL;
	mp_ReleaseInstance=NULL;
	mp_initDevice=NULL;
	mp_SetFirstNFCCardModeSetting=NULL;
	mp_SetFirstNFCReaderModeSetting=NULL;
	mp_SetFirstNFCP2PModeSetting=NULL;
	mp_SetNFCCardMode=NULL;
	mp_SetNFCReaderMode=NULL;
	mp_SetNFCP2PMode=NULL;
	mp_ModeReset_init=NULL;
	mp_GetNFCCommandErrorData=NULL;
	mp_PollingStart=NULL;
	mp_PollingReStart=NULL;
	mp_PollingStop=NULL;
	mp_SESSIONClose=NULL;
	mp_AQDeviceVersion=NULL;
	mp_NfcApduCommand=NULL;
	mp_NDEFDataWrite=NULL;
	mp_NDEFDataRead=NULL;
	mp_JEWELTOPAZCmdResp=NULL;
	mp_ISO15693CmdResp=NULL;
	mp_ISO7816Open=NULL;
	mp_ISO7816Close=NULL;
	mp_ISO7816CmdResp=NULL;
	mp_NFCIp1Send=NULL;
	mp_NPPServer=NULL;
	mp_NPPClient=NULL;
	mp_MIFAREAuth=NULL;
	mp_MIFARERead=NULL;
	mp_MIFAREWrite=NULL;
	mp_NDEFUriParser=NULL;
	mp_NDEFMifareUriParser=NULL;
	mp_NDEFMediaTextParser=NULL;
	mp_NDEFMediaApplicationParser=NULL;
	mp_ActiveUriDataWrite=NULL;
	mp_ActiveMifareUriDataWrite=NULL;
	mp_ActiveMediaTextDataWrite=NULL;
	mp_ActiveMediaApplicationDataWrite=NULL;
	mp_CommandNFCData=NULL;
	mp_AQDeviceNFCData=NULL;
	mp_NFCDataParser=NULL;
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
BOOL CAQdeviceCmd::initAQdeviceCmd(HWND _hWnd, LPCTSTR dlllib)
{
	hWndp=_hWnd;
	if(bLoadModule==FALSE && dlllib && *dlllib)
	{
		if(m_module!=NULL)
		{
			::FreeLibrary(m_module);
		}
		m_module = ::LoadLibrary(dlllib);
		if(m_module) 
		{
			bLoadModule = TRUE;
			if(bLoadModule)
				getInstance();
		}
	}
	return bLoadModule;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 생성
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::AQNFCManager(LPVOID lpThreadParameter)
{
	FARPROC pfn = NULL;
	if(mp_AQNFCManager==NULL && bLoadModule)
	{
		if( m_module )
		{	
			mp_AQNFCManager = (type_AQNFCManager) GetProcAddressFunc(_T("AQNFCManager"));
		}
	}
	if(mp_AQNFCManager)
		return mp_AQNFCManager(lpThreadParameter);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|AQ NFc 객체 소멸
//|
//---------------------------------------------------------------
void CAQdeviceCmd::AQNFCDestroy()
{
	if(mp_AQNFCDestroy==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_AQNFCDestroy = (type_AQNFCDestroy) GetProcAddressFunc(_T("AQNFCDestroy"));
		}
	}
	if(mp_AQNFCDestroy)
		mp_AQNFCDestroy();
}
//--------------------------------------------------------------
//|
//|AQ Device Instance 객체 가져오기
//|
//---------------------------------------------------------------
void* CAQdeviceCmd::getInstance()
{
	FARPROC pfn = NULL;
	if(mp_getInstance==NULL && bLoadModule)
	{
		if( m_module )
		{	
			mp_getInstance = (type_getInstance) GetProcAddressFunc(_T("getInstance"));
		}
	}
	if(mp_getInstance)
		return mp_getInstance();
	//DebugEditCall(_T("instance null"));
	return NULL;
}
//--------------------------------------------------------------
//|
//|인스턴스 객체 소멸
//|
//---------------------------------------------------------------
void CAQdeviceCmd::ReleaseInstance()
{
	if(mp_ReleaseInstance==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_ReleaseInstance = (type_ReleaseInstance) GetProcAddressFunc("ReleaseInstance");
		}
	}
	if(mp_ReleaseInstance)
		mp_ReleaseInstance();
}
//--------------------------------------------------------------
//|
//|NFC 초기화 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc)
{
	if(mp_initDevice==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_initDevice = (type_initDevice) GetProcAddressFunc("initDevice");
		}
	}
	if(mp_initDevice)
		return mp_initDevice(lpThreadParameter, _readfunc, _p2pfunc, _cardfunc);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|카드 모드 세팅
//|
//---------------------------------------------------------------
void CAQdeviceCmd::SetFirstNFCCardModeSetting(AQPollingCardType::Enum cardmode)
{
	if(mp_SetFirstNFCCardModeSetting==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirstNFCCardModeSetting = (type_SetFirstNFCCardModeSetting) GetProcAddressFunc("SetFirstNFCCardModeSetting");
		}
	}
	if(mp_SetFirstNFCCardModeSetting)
		mp_SetFirstNFCCardModeSetting(cardmode);
}
//--------------------------------------------------------------
//|
//|Reader 모드 세팅
//|
//---------------------------------------------------------------
void CAQdeviceCmd::SetFirstNFCReaderModeSetting(AQPollingReaderType::Enum readermode)
{
	if(mp_SetFirstNFCReaderModeSetting==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirstNFCReaderModeSetting = (type_SetFirstNFCReaderModeSetting) GetProcAddressFunc("SetFirstNFCReaderModeSetting");
		}
	}
	if(mp_SetFirstNFCReaderModeSetting)
		mp_SetFirstNFCReaderModeSetting(readermode);
}
//--------------------------------------------------------------
//|
//|Card 모드 세팅
//|
//---------------------------------------------------------------
void CAQdeviceCmd::SetFirstNFCP2PModeSetting(AQPollingP2PType::Enum p2pmode)
{
	if(mp_SetFirstNFCP2PModeSetting==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetFirstNFCP2PModeSetting = (type_SetFirstNFCP2PModeSetting) GetProcAddressFunc("SetFirstNFCP2PModeSetting");
		}
	}
	if(mp_SetFirstNFCP2PModeSetting)
		mp_SetFirstNFCP2PModeSetting(p2pmode);
}
//--------------------------------------------------------------
//|
//|카드 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	if(mp_SetNFCCardMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCCardMode = (type_SetNFCCardMode) GetProcAddressFunc("SetNFCCardMode");
		}
	}
	if(mp_SetNFCCardMode)
		return mp_SetNFCCardMode(_cardfunc, cardtype);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|리더 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode)
{
	if(mp_SetNFCReaderMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCReaderMode = (type_SetNFCReaderMode) GetProcAddressFunc("SetNFCReaderMode");
		}
	}
	if(mp_SetNFCReaderMode)
		return mp_SetNFCReaderMode(_readfunc, readermode);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|P2P 모드 세팅
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	if(mp_SetNFCP2PMode==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SetNFCP2PMode = (type_SetNFCP2PMode) GetProcAddressFunc("SetNFCP2PMode");
		}
	}
	if(mp_SetNFCP2PMode)
		return mp_SetNFCP2PMode(_p2pfunc, p2ptype);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|디바이스 리셋 함수
//|
//---------------------------------------------------------------
BOOL CAQdeviceCmd::ModeReset_init()
{
	if(mp_ModeReset_init==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ModeReset_init = (type_ModeReset_init) GetProcAddressFunc("ModeReset_init");
		}
	}
	if(mp_ModeReset_init)
		return mp_ModeReset_init();
	return  FALSE;
}
//--------------------------------------------------------------
//|
//|에러 값 가져오는 함수
//|
//---------------------------------------------------------------
BOOL CAQdeviceCmd::GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen)
{
	if(mp_GetNFCCommandErrorData==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetNFCCommandErrorData = (type_GetNFCCommandErrorData) GetProcAddressFunc("GetNFCCommandErrorData");
		}
	}
	if(mp_GetNFCCommandErrorData)
		return mp_GetNFCCommandErrorData(ErrorData, ErrorDatalen);
	return  FALSE;
}
//NFC 함수
//--------------------------------------------------------------
//|
//|폴링 스타트 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::PollingStart(byte reader, byte p2p, byte card)
{
	if(mp_PollingStart==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_PollingStart = (type_PollingStart) GetProcAddressFunc("PollingStart");
		}
	}
	if(mp_PollingStart)
		return mp_PollingStart(reader, p2p, card);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|폴링 다시 스타트
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::PollingReStart()
{
	if(mp_PollingReStart==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_PollingReStart = (type_PollingReStart) GetProcAddressFunc("PollingReStart");
		}
	}
	if(mp_PollingReStart)
		return mp_PollingReStart();
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Polling Stop
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::PollingStop()
{
	if(mp_PollingStop==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_PollingStop = (type_PollingStop) GetProcAddressFunc("PollingStop");
		}
	}
	if(mp_PollingStop)
		return mp_PollingStop();
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Session close
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::SESSIONClose()
{
	if(mp_SESSIONClose==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_SESSIONClose = (type_SESSIONClose) GetProcAddressFunc("SESSIONClose");
		}
	}
	if(mp_SESSIONClose)
		return mp_SESSIONClose();
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|디바이스 버전 채크
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::AQDeviceVersion(byte* version, int& resplen)
{
	if(mp_AQDeviceVersion==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_AQDeviceVersion = (type_AQDeviceVersion) GetProcAddressFunc("AQDeviceVersion");
		}
	}
	if(mp_AQDeviceVersion)
		return mp_AQDeviceVersion(version, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Apdu cmdresp
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	if(mp_NfcApduCommand==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NfcApduCommand = (type_NfcApduCommand) GetProcAddressFunc("NfcApduCommand");
		}
	}
	if(mp_NfcApduCommand)
		return mp_NfcApduCommand(Apdudata, len, respdata, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Ndef data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NDEFDataWrite(byte* Ndefdata, int len)
{
	if(mp_NDEFDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFDataWrite = (type_NDEFDataWrite) GetProcAddressFunc("NDEFDataWrite");
		}
	}
	if(mp_NDEFDataWrite)
		return mp_NDEFDataWrite(Ndefdata, len);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Ndef data Read
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NDEFDataRead(byte* respdata, int& resplen)
{
	if(mp_NDEFDataRead==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFDataRead = (type_NDEFDataRead) GetProcAddressFunc("NDEFDataRead");
		}
	}
	if(mp_NDEFDataRead)
		return mp_NDEFDataRead(respdata, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|jewel
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
	if(mp_JEWELTOPAZCmdResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_JEWELTOPAZCmdResp = (type_JEWELTOPAZCmdResp) GetProcAddressFunc("JEWELTOPAZCmdResp");
		}
	}
	if(mp_JEWELTOPAZCmdResp)
		return mp_JEWELTOPAZCmdResp(_cmd, _data, len, respdata, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO15693 APDU Command
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
	if(mp_ISO15693CmdResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO15693CmdResp = (type_ISO15693CmdResp) GetProcAddressFunc("ISO15693CmdResp");
		}
	}
	if(mp_ISO15693CmdResp)
		return mp_ISO15693CmdResp(_cmd, payload, len, respdata, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO 7816 Open
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816Open(byte samIndex)
{
	if(mp_ISO7816Open==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816Open = (type_ISO7816Open) GetProcAddressFunc("ISO7816Open");
		}
	}
	if(mp_ISO7816Open)
		return mp_ISO7816Open(samIndex);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO 7816 Close
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816Close()
{
	if(mp_ISO7816Close==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816Close = (type_ISO7816Close) GetProcAddressFunc("ISO7816Close");
		}
	}
	if(mp_ISO7816Close)
		return mp_ISO7816Close();
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|ISO 7816 APDU Command
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(mp_ISO7816CmdResp==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ISO7816CmdResp = (type_ISO7816CmdResp) GetProcAddressFunc("ISO7816CmdResp");
		}
	}
	if(mp_ISO7816CmdResp)
		return mp_ISO7816CmdResp(cmddata, len, respdata, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|P2p 구현 함수
//Ip1타입 P2p
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
{
	if(mp_NFCIp1Send==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NFCIp1Send = (type_NFCIp1Send) GetProcAddressFunc("NFCIp1Send");
		}
	}
	if(mp_NFCIp1Send)
		return mp_NFCIp1Send(mi, _data, len);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|P2p Receive
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NPPServer()
{
	if(mp_NPPServer==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NPPServer = (type_NPPServer) GetProcAddressFunc("NPPServer");
		}
	}
	if(mp_NPPServer)
		return mp_NPPServer();
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|P2p Send
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::NPPClient(byte* _data, int len)
{
	if(mp_NPPClient==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NPPClient = (type_NPPClient) GetProcAddressFunc("NPPClient");
		}
	}
	if(mp_NPPClient)
		return mp_NPPClient(_data, len);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//Mifare
//--------------------------------------------------------------
//|
//|Mifare Data 인증 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
	if(mp_MIFAREAuth==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_MIFAREAuth = (type_MIFAREAuth) GetProcAddressFunc("MIFAREAuth");
		}
	}
	if(mp_MIFAREAuth)
		return mp_MIFAREAuth(sector, keykind, keydata, len);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Mifare Data Read 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
	if(mp_MIFARERead==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_MIFARERead = (type_MIFARERead) GetProcAddressFunc("MIFARERead");
		}
	}
	if(mp_MIFARERead)
		return mp_MIFARERead(sector, blocknum, respdata, resplen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Mifare Data Write 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	if(mp_MIFAREWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_MIFAREWrite = (type_MIFAREWrite) GetProcAddressFunc("MIFAREWrite");
		}
	}
	if(mp_MIFAREWrite)
		return mp_MIFAREWrite(sector, blocknum, _data, len);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Sam Count
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::GetSamCount(byte samIndex, int& _count)
{
	if(mp_GetSamCount==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_GetSamCount = (type_GetSamCount) GetProcAddressFunc("GetSamCount");
		}
	}
	if(mp_GetSamCount)
		return mp_GetSamCount(samIndex, _count);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Uri Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFUriParser(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFUriParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFUriParser = (type_NDEFUriParser) GetProcAddressFunc("NDEFUriParser");
		}
	}
	if(mp_NDEFUriParser)
		mp_NDEFUriParser(headertype, uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Mifare Uri Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFMifareUriParser(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFMifareUriParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFMifareUriParser = (type_NDEFMifareUriParser) GetProcAddressFunc("NDEFMifareUriParser");
		}
	}
	if(mp_NDEFMifareUriParser)
		mp_NDEFMifareUriParser(uridata, uridatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Media Type "text/" Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFMediaTextParser(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFMediaTextParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFMediaTextParser = (type_NDEFMediaTextParser) GetProcAddressFunc("NDEFMediaTextParser");
		}
	}
	if(mp_NDEFMediaTextParser)
		mp_NDEFMediaTextParser(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Media Type "application/" Parser 함수
//|
//---------------------------------------------------------------
void CAQdeviceCmd::NDEFMediaApplicationParser(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen)
{
	if(mp_NDEFMediaApplicationParser==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_NDEFMediaApplicationParser = (type_NDEFMediaApplicationParser) GetProcAddressFunc("NDEFMediaApplicationParser");
		}
	}
	if(mp_NDEFMediaApplicationParser)
		mp_NDEFMediaApplicationParser(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen, NfcParserData, NfcParserDatalen);
}
//--------------------------------------------------------------
//|
//|Uri Type Ndef Data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveUriDataWrite(NfcHeader::Enum headertype, byte* Ndefdata, int len)
{
	if(mp_ActiveUriDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveUriDataWrite = (type_ActiveUriDataWrite) GetProcAddressFunc("ActiveUriDataWrite");
		}
	}
	if(mp_ActiveUriDataWrite)
		return mp_ActiveUriDataWrite(headertype, Ndefdata, len);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Uri Type Ndef Data Mifare Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
{
	if(mp_ActiveMifareUriDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveMifareUriDataWrite = (type_ActiveMifareUriDataWrite) GetProcAddressFunc("ActiveMifareUriDataWrite");
		}
	}
	if(mp_ActiveMifareUriDataWrite)
		return mp_ActiveMifareUriDataWrite(sector, blocknum, _uridata, uridatalen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Ndef Media data text/ Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveMediaTextDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(mp_ActiveMediaTextDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveMediaTextDataWrite = (type_ActiveMediaTextDataWrite) GetProcAddressFunc("ActiveMediaTextDataWrite");
		}
	}
	if(mp_ActiveMediaTextDataWrite)
		return mp_ActiveMediaTextDataWrite(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|Ndef Media data application/ Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum  CAQdeviceCmd::ActiveMediaApplicationDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(mp_ActiveMediaApplicationDataWrite==NULL && bLoadModule)
	{
		if( m_module )
		{		
			mp_ActiveMediaApplicationDataWrite = (type_ActiveMediaApplicationDataWrite) GetProcAddressFunc("ActiveMediaApplicationDataWrite");
		}
	}
	if(mp_ActiveMediaApplicationDataWrite)
		return mp_ActiveMediaApplicationDataWrite(headertype, MimeString, MimeStringlen, payloaddata, payloaddatalen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
FARPROC CAQdeviceCmd::GetProcAddressFunc(LPCTSTR lpProcName)
{
	if(m_module==NULL) return NULL;
	TCHAR ProcName[MAX_PATH];
	ZeroMemory(ProcName, MAX_PATH*sizeof(TCHAR));
	memcpy(ProcName, lpProcName, lstrlen(lpProcName)*sizeof(TCHAR));
	FARPROC Farproc = NULL;
	Farproc = ::GetProcAddress(m_module,ProcName);
	if(Farproc==NULL)
	{
		//DebugEditCall(_T("FARPROC NULL"));
	}
	return Farproc;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen)
{
	if(mp_CommandNFCData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_CommandNFCData = (type_CommandNFCData) GetProcAddressFunc("CommandNFCData");
		}
	}
	if(mp_CommandNFCData)
		return mp_CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::AQDeviceNFCData(char* strData, int maxbuflen)
{
	if(mp_AQDeviceNFCData==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_AQDeviceNFCData = (type_AQDeviceNFCData) GetProcAddressFunc("AQDeviceNFCData");
		}
	}
	if(mp_AQDeviceNFCData)
		return mp_AQDeviceNFCData(strData, maxbuflen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CAQdeviceCmd::NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen)
{
	if(mp_NFCDataParser==NULL && bLoadModule)
	{
		if( m_module )
		{
			mp_NFCDataParser = (type_NFCDataParser) GetProcAddressFunc("NFCDataParser");
		}
	}
	if(mp_NFCDataParser)
		return mp_NFCDataParser(strData, strDatalen, parserpos, NFCParsebuf, NFCParselen);
	return  AQErrorCode::Any_E_NotLoadLib;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CAQdeviceCmd::DebugEditCall(CString str)
{
#if DEBUGVIEWER
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWndp, WM_COMMANDDEBUGSTRING,0,(LPARAM)data);
#endif//DEBUGVIEWER
}