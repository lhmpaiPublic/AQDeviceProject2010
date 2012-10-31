
#include "stdAfx.h"
#include <tchar.h>
#define CARD_FILEDTIMEOUT 5000
#define P2P_ACTIVETIMEOUT 5000
#define  MAX_REGDATA 4096
#define  MAX_REGDATABIG 65536
#define  RESP_WAITTIMEOUT 1000
#define  RESPAGAIN_WAITTIMEOUT 1500

//싱글턴 객체
CDeviceCmd* CDeviceCmd::AQdeviceSingle=NULL;
CDeviceCmd* CDeviceCmd::getInstance()
{
	if(AQdeviceSingle==NULL)
	{
		AQdeviceSingle=new CDeviceCmd();
	}
	return AQdeviceSingle;
}
void CDeviceCmd::ReleaseInstance()
{
	if(AQdeviceSingle!=NULL)
	{
		delete AQdeviceSingle; AQdeviceSingle=NULL;
	}
}
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDeviceCmd::CDeviceCmd(void):
nfcopenfd(0x00),
RespFuncFlag(AQCmdKind::None),
NfcReceivelen(0),
bCardFieldOn(FALSE),
bNFCOpen(FALSE),
bISO7816Open(FALSE),
FieldOnTime(0),
PollingMode(AQPollingEventMode::PollingEventType_None),
bP2PDeActiveTime(FALSE),
P2PDeActiveTime(0),
readfunc(NULL),
p2pfunc(NULL),
cardfunc(NULL),
lpEventTaget(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDeviceCmd::~CDeviceCmd(void)
{
	Release();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::Release(void)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		if(NfcThread.IsRunning())
		{
			NfcThread.Release();
		}
		if(CmdEventThread.IsRunning())
		{
			CmdEventThread.Release();
		}
		PollingStop();
		NFCClose(); 
		RespFuncFlag=AQCmdKind::None;
	}
	//컴포트 닫기
	nfcserial.Close();
}
//--------------------------------------------------------------
//|
//|NFC 기능 생성 메니저
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::initAQNFC(LPVOID lpThreadParameter)
{
	AQErrorCode::Enum ErrorCode = AQErrorCode::Any_E_None;

	if(AQNDEFParser.initAQNFCParser((HWND)lpThreadParameter, _T("NFCParser.dll")))
	{
	}
	lpEventTaget=lpThreadParameter;
	//COM 포트 레지스트리 검색
	//에러 출력 데이터 버퍼
	memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
	RespErrorlen=0;
	vector<CString> valueString;
	GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
	ActiveComPort="";
	ErrorCode=AQErrorCode::Any_E_NotSerialPort;
	//스래드 작동
	NfcThread.Create(ThreadProcess, (LPVOID)this);
	CmdEventThread.Create(EventThreadProcess, (LPVOID)this);
	RespEvent.Create();
	EventRespEvent.Create();
	for (int i = (int) valueString.size()-1; i >=0; i--)
	{
		if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
		{
			//시리얼 통신
			CString comport = valueString[i];
			if(nfcserial.Open(comport))
			{
				//NFC Open
				ErrorCode=AQErrorCode::Any_E_NotNfcOpen;
				if(NFCOpen()==AQErrorCode::Any_Ok)
				{
					ActiveComPort=valueString[i];
					ErrorCode=AQErrorCode::Any_Ok;
					break;
				}
				else
				{
					CLeeEvent RespEvent;
					RespEvent.Create();
					RespEvent.WaitForEvent(RESPAGAIN_WAITTIMEOUT);
					if(NFCAgainOpen()==AQErrorCode::Any_Ok)
					{
						ActiveComPort=valueString[i];
						ErrorCode=AQErrorCode::Any_Ok;
						break;
					}
				}
			}
		}
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc)
{
	AQErrorCode::Enum ErrorCode = AQErrorCode::Any_E_None;

	if(AQNDEFParser.initAQNFCParser((HWND)lpThreadParameter, _T("NFCParser.dll")))
	{
	}

	lpEventTaget=lpThreadParameter;
	readfunc=_readfunc;
	p2pfunc=_p2pfunc;
	cardfunc=_cardfunc;
	//COM 포트 레지스트리 검색
	vector<CString> valueString;
	GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
	ActiveComPort="";
	ErrorCode=AQErrorCode::Any_E_NotSerialPort;
	//스래드 작동
	NfcThread.Create(ThreadProcess, (LPVOID)this);
	CmdEventThread.Create(EventThreadProcess, (LPVOID)this);
	RespEvent.Create();
	EventRespEvent.Create();
	for (int i = (int) valueString.size()-1; i >=0; i--)
	{
		if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
		{
			//시리얼 통신
			CString comport = valueString[i];
			if(nfcserial.Open(comport))
			{
				//NFC Open
				ErrorCode=AQErrorCode::Any_E_NotNfcOpen;
				if(NFCOpen()==AQErrorCode::Any_Ok)
				{
					ActiveComPort=valueString[i];
					ErrorCode=AQErrorCode::Any_Ok;
					break;
				}
				else
				{
					CLeeEvent RespEvent;
					RespEvent.Create();
					RespEvent.WaitForEvent(RESPAGAIN_WAITTIMEOUT);
					if(NFCAgainOpen()==AQErrorCode::Any_Ok)
					{
						ActiveComPort=valueString[i];
						ErrorCode=AQErrorCode::Any_Ok;
						break;
					}
				}
			}
		}
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen)
{
	BOOL b=FALSE;
	memset(&ErrorData[0], 0, ErrorDatalen);
	if(Resplen>0)
	{
		//보낼 데이터(Tag data
		memcpy(&ErrorData[4], &RespErrorData[0], RespErrorlen);
		ErrorDatalen=RespErrorlen;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::SetFirstNFCCardModeSetting(AQPollingCardType::Enum cardmode)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		PollingStop();PollingMode=AQPollingEventMode::PollingEventType_None;
	}
	//카드 NDEF 데이터를 바꿔야 하기 때문에 넘버가 틀릴 때 Card에 Write 하도록 구성(스래드 안에서 감지)
	if(PollingSettingStart(AQPollingReaderType::Reader_None, AQPollingP2PType::P2P_None,	cardmode)==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Card;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::SetFirstNFCReaderModeSetting(AQPollingReaderType::Enum readermode)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		PollingStop();PollingMode=AQPollingEventMode::PollingEventType_None;
	}
	if(PollingSettingStart(readermode, AQPollingP2PType::P2P_None,	AQPollingCardType::Card_None)==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Reader;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::SetFirstNFCP2PModeSetting(AQPollingP2PType::Enum p2pmode)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		PollingStop();PollingMode=AQPollingEventMode::PollingEventType_None;
	}
	if(PollingSettingStart(AQPollingReaderType::Reader_None, p2pmode,	AQPollingCardType::Card_None)==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_P2p;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		PollingStop();PollingMode=AQPollingEventMode::PollingEventType_None;
	}
	//Card 콜백함수
	cardfunc=_cardfunc;
	readfunc=NULL;
	p2pfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, AQPollingP2PType::P2P_None,	cardtype);
	//카드 NDEF 데이터를 바꿔야 하기 때문에 넘버가 틀릴 때 Card에 Write 하도록 구성(스래드 안에서 감지)
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Card;
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		PollingStop();PollingMode=AQPollingEventMode::PollingEventType_None;
	}
	//Reader 콜백함수
	readfunc=_readfunc;
	p2pfunc=NULL;
	cardfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(readermode, AQPollingP2PType::P2P_None,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_Reader;
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype)
{
	if(PollingMode!=AQPollingEventMode::PollingEventType_None)
	{
		PollingStop();PollingMode=AQPollingEventMode::PollingEventType_None;
	}
	//P2p 콜백 함수
	p2pfunc=_p2pfunc;
	readfunc=NULL;
	cardfunc=NULL;
	AQErrorCode::Enum ErrorCode = PollingSettingStart(AQPollingReaderType::Reader_None, p2ptype,	AQPollingCardType::Card_None);
	if(ErrorCode==AQErrorCode::Any_Ok)
	{
		PollingMode=AQPollingEventMode::PollingEventType_P2p;
	}
	return ErrorCode;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::ModeReset_init()
{
	BOOL b=FALSE;
	NFCClose();
	//컴포트 닫기
	nfcserial.Close();
	//
	NfcReceivelen=0;
	RespFuncFlag=AQCmdKind::None;
	bCardFieldOn=FALSE;
	memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
	memset(&RespData[0], NULL, MAX_COMMANDDATA);
	memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
	RespErrorlen=0;

	AQErrorCode::Enum ErrorCode=AQErrorCode::Any_E_NotSerialPort;
	//COM 포트 레지스트리 검색
	vector<CString> valueString;
	GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
	for (int i = (int) valueString.size()-1; i >=0; i--)
	{
		if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
		{
			//시리얼 통신
			CString comport = valueString[i];
			if(nfcserial.Open(comport))
			{
				//NFC Open
				ErrorCode=AQErrorCode::Any_E_NotNfcOpen;
				if(NFCOpen()==AQErrorCode::Any_Ok)
				{
					ActiveComPort=valueString[i];
					ErrorCode=AQErrorCode::Any_Ok;
					if(PollingMode!=AQPollingEventMode::PollingEventType_None)
					{
						if(PollingReStart()==AQErrorCode::Any_Ok)
						{

						}
					}
					b = TRUE;
					break;
				}
				else
				{
					CLeeEvent RespEvent;
					RespEvent.Create();
					RespEvent.WaitForEvent(RESPAGAIN_WAITTIMEOUT);
					if(NFCAgainOpen()==AQErrorCode::Any_Ok)
					{
						ActiveComPort=valueString[i];
						ErrorCode=AQErrorCode::Any_Ok;
						if(PollingMode!=AQPollingEventMode::PollingEventType_None)
						{
							if(PollingReStart()==AQErrorCode::Any_Ok)
							{

							}
						}
						b = TRUE;
						break;
					}
				}
			}
		}
	}
	return b;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceVersion(byte* version, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Verson
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::ReadReaderVersion, data, 0, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::ReadReaderVersion)
	{
		RespFuncFlag=AQCmdKind::None;
		resplen=0;
		if(RespData[0]<='9')
		{
			memset(&version[0], 0, resplen);
			memcpy(&version[0], &RespData[0], Resplen);
			resplen=Resplen;
		}
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQAuthSamInit(byte* SamAuth, int& SamAuthlen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//AQ Sam Init
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::AqSamInit, data, 0, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::AqSamInit)
	{
		RespFuncFlag=AQCmdKind::None;
		memset(&SamAuth[0], 0, SamAuthlen);
		memcpy(&SamAuth[0], &RespData[0], Resplen);
		SamAuthlen=Resplen;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	//Sam Verify
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::AqSamVerify, Authdata, Authlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::AqSamVerify)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCOpen()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NfcOpen)
	{
		// 오픈 fd 값 저장
		nfcopenfd = RespData[0];
		bNFCOpen=TRUE;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCAgainOpen()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESPAGAIN_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NfcOpen)
	{
		// 오픈 fd 값 저장
		nfcopenfd = RespData[0];
		bNFCOpen=TRUE;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCClose()
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Close
	data[0]=nfcopenfd;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcClose, data, 1, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NfcClose)
	{
		RespFuncFlag=AQCmdKind::None;
		bNFCOpen=FALSE;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte senddata[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	int sendcmdlen=0;
	switch(PollingMode)
	{
	case AQPollingEventMode::PollingEventType_Reader:
		{
			switch (param)
			{
			case SetParameterCmdType::setparametercmdreader_typea_dataratemax: break;
			case SetParameterCmdType::setparametercmdreader_typeb_afi: break;
			case SetParameterCmdType::setparametercmdreader_typeb_higherlayerdata: break;
			case SetParameterCmdType::setparametercmdreader_relica_polreqsyscode: break;
			default:return AQErrorCode::Any_E_None;
			}
			//readermode 값
			senddata[sendcmdlen++]=0x01;
			senddata[sendcmdlen++]=(param>>8)&0xFF;
			senddata[sendcmdlen++]=param&0xFF;	
			//data
			memcpy(&senddata[sendcmdlen], data, datalen);
			sendcmdlen+=datalen;
		}
		break;
	case AQPollingEventMode::PollingEventType_Card:
		{
			switch (param)
			{
			case SetParameterCmdType::setparametercmdcard_sak: break;
			case SetParameterCmdType::setparametercmdcard_atqa: break;
			case SetParameterCmdType::setparametercmdcard_applicationdata: break;
			default:return AQErrorCode::Any_E_None;
			}
			//cardmode 값
			senddata[sendcmdlen++]=0x04;
			senddata[sendcmdlen++]=(param>>8)&0xFF;
			senddata[sendcmdlen++]=param&0xFF;	
			//data
			memcpy(&senddata[sendcmdlen], data, datalen);
			sendcmdlen+=datalen;
		}
		break;
	case AQPollingEventMode::PollingEventType_P2p:
		{
			return AQErrorCode::Any_E_None;
		}
		break;
	default:return AQErrorCode::Any_E_None;
	}
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SetParameter, senddata, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::SetParameter)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte senddata[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	int sendcmdlen=0;
	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;
	switch(PollingMode)
	{
	case AQPollingEventMode::PollingEventType_Reader:
		{
			switch (param)
			{
			case GetParameterCmdType::getparametercmdreader_typea_dataratemax: break;
			case GetParameterCmdType::getparametercmdreader_typea_uid: break;
			case GetParameterCmdType::getparametercmdreader_typea_sak: break;
			case GetParameterCmdType::getparametercmdreader_typea_atqa: break;
			case GetParameterCmdType::getparametercmdreader_typea_aplicationdata: break;
			case GetParameterCmdType::getparametercmdreader_typea_fwisfgt: break;
			case GetParameterCmdType::getparametercmdreader_typeb_pup: break;
			case GetParameterCmdType::getparametercmdreader_typeb_applicationdata: break;
			case GetParameterCmdType::getparametercmdreader_typeb_higherlayerdata: break;
			case GetParameterCmdType::getparametercmdreader_pelica_systemcode: break;
			case GetParameterCmdType::getparametercmdreader_pelica_polreqsyscode: break;
			case GetParameterCmdType::getparametercmdreader_pelica_currentidm: break;
			case GetParameterCmdType::getparametercmdreader_pelica_currentpmm: break;
			default:return AQErrorCode::Any_E_None;
			}
			//readermode 값
			senddata[sendcmdlen++]=0x01;
			senddata[sendcmdlen++]=(param>>8)&0xFF;
			senddata[sendcmdlen++]=param&0xFF;			
		}
		break;
	case AQPollingEventMode::PollingEventType_Card:
		{
			return AQErrorCode::Any_E_None;
		}
		break;
	case AQPollingEventMode::PollingEventType_P2p:
		{
			return AQErrorCode::Any_E_None;
		}
		break;
	default:return AQErrorCode::Any_E_None;
	}
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::GetParameter, senddata, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::GetParameter)
	{
		resplen=Resplen-sendcmdlen;
		memcpy(&respdata[0], &RespData[sendcmdlen], resplen);		
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Open(byte samIndex)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//ISO7816 Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//SAM INDEX
	memcpy(&data[0], &samIndex, sendcmdlen);
	//NFC Open
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Open, data, sendcmdlen, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::Iso7816Open)
	{
		// 오픈 fd 값 저장
		memcpy(&Iso7816Opendata[0], &RespData[0], 2);
		bISO7816Open=TRUE;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}

// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816Close()
{
	if(bISO7816Open==FALSE)
	{
		return AQErrorCode::Any_E_NotNfc7816Open;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &Iso7816Opendata[1], sendcmdlen);

	//NFC Close
	data[0]=nfcopenfd;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816Close, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(&CommandData[0], CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::Iso7816Close)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 type을 저장 후 스타트(PollingReStart 호출 시 사용)
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingSettingStart(byte reader, byte p2p, byte card)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	PollingStartCommand[0]=reader;
	PollingStartCommand[1]=p2p;
	PollingStartCommand[2]=card;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|폴링 스타트 타입 저장 안함
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingStart(byte reader, byte p2p, byte card)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte StartCommand[POLLINGSTARTLEN+1];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	StartCommand[0]=reader;
	StartCommand[1]=p2p;
	StartCommand[2]=card;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, StartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingReStart()
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::PollingLoopStart)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::PollingStop()
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::PollingLoopStop, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);

	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::PollingLoopStop)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::SESSIONClose()
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::SessionClose, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::SessionClose)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::FELICACmdResp(FelicaCmdType::Enum _cmdtype, byte* _data, int len, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[0], &_cmdtype, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::FelicaCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::FelicaCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcApduCmdResp, Apdudata, len, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NfcApduCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[0], &_cmd, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::JewelTopazCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::JewelTopazCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[0], &_cmd, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &payload[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso15693CmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::Iso15693CmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen)
{
	if(bISO7816Open==FALSE)
	{
		return AQErrorCode::Any_E_NotNfc7816Open;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &Iso7816Opendata[1], sendcmdlen);
	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &cmddata[0], len);
	sendcmdlen+=len;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::Iso7816ApduCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::Iso7816ApduCmdResp)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NDEFDataWrite(byte* Ndefdata, int len)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataWrite, Ndefdata, len, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NdefDataWrite)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NDEFDataRead(byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Resp Data 초기화
	memset(respdata, NULL, resplen);
	resplen=0;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NdefDataRead, NULL, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NdefDataRead)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &mi, sendcmdlen);
	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NfcIp1Send, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NfcIp1Send)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NPPServer()
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppServer, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NppServer)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NPPClient(byte* _data, int len)
{
	byte lockNdef[] = {(byte)0x00, (byte)0x00, (byte)0x00, (byte)0x24,
		(byte)0xD2, (byte)0x17, (byte)0x0A, 
		(byte)0x61, (byte)0x70, (byte)0x70, (byte)0x6C, (byte)0x69, (byte)0x63, (byte)0x61, (byte)0x74,
		(byte)0x69, (byte)0x6F, (byte)0x6E, (byte)0x2F, (byte)0x61, (byte)0x71, (byte)0x2D, (byte)0x63,
		(byte)0x6F, (byte)0x6E, (byte)0x74, (byte)0x65, (byte)0x6E, (byte)0x74, (byte)0x73,
		(byte)0x70, (byte)0x68 ,(byte)0x6F ,(byte)0x6E ,(byte)0x65 ,(byte)0x2D ,(byte)0x63, (byte)0x74 ,(byte)0x72 ,(byte)0x6C};
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
 
	int sendcmdlen = 4;
	//길이 카피
	data[0] = (byte) ((len >> 24) & 0xFF);
	data[1] = (byte) ((len >> 16) & 0xFF);
	data[2] = (byte) ((len >> 8) & 0xFF);
	data[3] = (byte) (len & 0xFF);

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::NppClient, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::NppClient)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFAREAuth(byte sector, byte keykind, byte* keydata, int len)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = keykind;

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &keydata[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareAuth, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::MifareAuth)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = blocknum;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareRead, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::MifareRead)
	{
		memcpy(&respdata[0], &RespData[0], Resplen);
		resplen=Resplen;
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return AQErrorCode::Any_E_NotNfcOpen;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = blocknum;

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	makeCommandData(AQStxE::stx_aqformat, AQCmdKind::MifareWrite, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	RespEvent.WaitForEvent(RESP_WAITTIMEOUT);
	if(RespFuncFlag==AQCmdKind::MifareWrite)
	{
		RespFuncFlag=AQCmdKind::None;
		return RespErrorCode;
	}
	return AQErrorCode::Any_E_None;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
unsigned short CDeviceCmd::UpdateCrc(unsigned char ch, unsigned short* lpwCrc)
{
	ch = (ch^(unsigned char)((*lpwCrc) & 0x00FF));
	ch = (ch^(ch<<4));
	*lpwCrc = (*lpwCrc >> 8)^((unsigned short)ch << 8)^((unsigned short)ch<<3)^((unsigned short)ch>>4);
	return(*lpwCrc);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::ComputeCrc(byte *Data, int Length, byte& TransmitFirst, byte& TransmitSecond)
{
	unsigned char chBlock;
	unsigned short wCrc;
	wCrc = 0xFFFF; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	do {
		chBlock = *Data++;
		UpdateCrc(chBlock, &wCrc);
	} while (--Length);
	wCrc = ~wCrc; /* ISO/IEC 13239 (formerly ISO/IEC 3309) */
	TransmitFirst = (byte) (wCrc & 0xFF);
	TransmitSecond = (byte) ((wCrc >> 8) & 0xFF);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Command Data
UINT CDeviceCmd::makeCommandData(byte stx, byte cmd, byte* data, int datalen, byte* CommandData, int& CommandDatalen)
{
	memset(CommandData, NULL, CommandDatalen);
	//cmd len + data len
	CommandDatalen = (1+datalen)&0xFFFF;
	CommandData[0]=stx;
	//길이 카피
	CommandData[1] = (byte) ((CommandDatalen >> 8) & 0xFF);
	CommandData[2] = (byte) (CommandDatalen & 0xFF);

	//memcpy(&CommandData[1], &CommandDatalen, 2);
	//명령
	CommandData[3]=cmd;
	//검증 코드
	byte first, second;

	//data 카피
	memcpy(&CommandData[4], &data[0], datalen);
	//stx len + len len
	CommandDatalen+=3;
	//Crc 검증 코드
	ComputeCrc(&CommandData[1], CommandDatalen-1, first, second);
	//Serial Data Total len
	//검증 코드 추가
	CommandData[CommandDatalen++]=first;
	CommandData[CommandDatalen++]=second;
	return (CommandDatalen);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
int CDeviceCmd::GetNfcLoddingData(byte* data, int& datalen)
{
	if(NfcReceivelen>0)
	{
		memset(&data[0], NULL, datalen);
		//Resp 데이터 길이
		byte lenth[2];
		lenth[0]=NfcReceiveData[2];
		lenth[1]=NfcReceiveData[1];
		//데이터 길이 
		memcpy(&datalen, &lenth[0], 2);
		//stx len + len len 2 +  Crc len 추가
		datalen+=5;
		if(NfcReceivelen>=datalen)
		{
			memcpy(&data[0], &NfcReceiveData[0], datalen);
			//
			//남은 데이터 조정
			NfcReceivelen-=datalen;
			if(NfcReceivelen<4) NfcReceivelen=0;
			if(NfcReceivelen>0)
			{
				byte backdata[MAX_COMMANDDATA];
				memcpy(&backdata[0], &NfcReceiveData[datalen], NfcReceivelen);
				//조정 데이터 저장
				memcpy(&NfcReceiveData[0], &backdata[0], NfcReceivelen);
			}
			return datalen;
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcLoop()
{
	BOOL b = FALSE;
	if(NfcReceivelen==0)
	{
		if(nfcserial.IsOpened())
		{
			memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
			NfcReceivelen=MAX_COMMANDDATA;
			NfcReceivelen = nfcserial.ReadData(NfcReceiveData, NfcReceivelen);
			if(NfcReceivelen)
			{
				b = TRUE;
			}
		}
	}
	// 받은 데이터 길이
	int datalen=MAX_COMMANDDATA;
	byte data[MAX_COMMANDDATA];
	datalen = GetNfcLoddingData(&data[0], datalen);
	if(datalen>0)
	{
		RespErrorCode = NfcResponseLoop(RespFuncFlag, data, datalen);
		switch(RespFuncFlag)
		{
		case AQCmdKind::NfcOpen:
		case AQCmdKind::NfcClose:
		case AQCmdKind::PollingLoopStart:
		case AQCmdKind::PollingLoopStop:
		case AQCmdKind::NfcApduCmdResp:
		case AQCmdKind::SessionClose:
		case AQCmdKind::NdefDataWrite:
		case AQCmdKind::NdefDataRead:
		case AQCmdKind::FelicaCmdResp:
		case AQCmdKind::JewelTopazCmdResp:
		case AQCmdKind::Iso15693CmdResp:
		case AQCmdKind::Iso7816Open:
		case AQCmdKind::Iso7816Close:
		case AQCmdKind::Iso7816ApduCmdResp:
		case AQCmdKind::NfcIp1Send:
		case AQCmdKind::NppServer:
		case AQCmdKind::NppClient:
		case AQCmdKind::ReadReaderVersion:
		case AQCmdKind::MifareAuth:
		case AQCmdKind::MifareRead:
		case AQCmdKind::MifareWrite:
		case AQCmdKind::AqSamInit:
		case AQCmdKind::AqSamVerify:
			{
				RespEvent.SetEvent();
			}break;
		case AQCmdKind::EventData:
			{
				EventRespEvent.SetEvent();
			}break;
		default:
			{
				MessageBox(NULL, _T("default error"), _T("ok"), MB_OK);
			}break;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//Serial Polling Loop
AQErrorCode::Enum CDeviceCmd::NfcResponseLoop(AQCmdKind::Enum& func, byte* data, int readlen)
{
	Resplen=MAX_COMMANDDATA;
	byte crc[2];
	//검증 코드
	byte first, second;
	//Crc 검증 코드 stx len Crc len 빼기
	ComputeCrc(&data[1], readlen-3, first, second);
	//Crc 코드 추출
	memcpy(&crc, &data[readlen-2], 2);
	if(crc[0]==first && crc[1]==second)
	{
		memset(RespData, NULL, Resplen);
		//Resp 데이터 길이
		byte lenth[2];
		lenth[0]=data[2];
		lenth[1]=data[1];
		memcpy(&Resplen, &lenth[0], 2);
		//Response command
		func=(AQCmdKind::Enum)data[3];
		//순수 데이터 길이 cmd len , Resp len 데이터 길이 빼기
		Resplen-=2;
		if(Resplen<0)
		{
			return AQErrorCode::Any_E_NotNfcOpen;
		}
		memcpy(&RespData[0], &data[5], Resplen);
	}
	if(data[4]==AQErrorCode::Any_Ok)
	{
		return (AQErrorCode::Enum)data[4];
	}
	//에러 코드가 발생할 때 데이터를 모두 출력하게 한다
	memcpy(&RespErrorData[0], &data[0], readlen);
	RespErrorlen=readlen;
	return (AQErrorCode::Enum)data[4];
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcEventLoop()
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	if(RespFuncFlag==AQCmdKind::EventData)
	{
		int datalen = Resplen-2;
		byte* data=NULL;
		if(datalen>0)
		{
			data=&RespData[2];
		}
		switch(RespData[0])
		{
		case AQPollingEventMode::PollingEventType_Reader:
			{
				AQEventReaderKind::Enum readkind = (AQEventReaderKind::Enum)RespData[1];
				if(readfunc!=NULL)
				{
					readfunc(lpEventTaget, readkind, &data[0], datalen);
					if(AQEventReaderKind::TargetDiscovered==readkind)
					{
						SESSIONClose();
					}
					else if(AQEventReaderKind::TargetEventLost==readkind)
					{
						PollingReStart();
					}
				}
			}break;
		case AQPollingEventMode::PollingEventType_P2p:
			{
				AQEventP2PKind::Enum p2pkind = (AQEventP2PKind::Enum)RespData[1];
				if(p2pfunc!=NULL)
				{
					p2pfunc(lpEventTaget, p2pkind, &data[0], datalen);
				}
			}break;
		case AQPollingEventMode::PollingEventType_Card:
			{
				AQEventCardKind::Enum cardkind = (AQEventCardKind::Enum)RespData[1];
				if(cardfunc!=NULL)
				{
					cardfunc(lpEventTaget, cardkind, &data[0], datalen);
				}
			}break;
		}
		RespFuncFlag=AQCmdKind::None;
		return TRUE;
	}
	return FALSE;
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::ThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->NfcThread.IsRunning() && aqdevice->NfcThread.WaitForThread(THREAD_LOOPTIME)==FALSE)
	{
		aqdevice->NfcLoop();
	}
	aqdevice->NfcThread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::EventThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->CmdEventThread.IsRunning() && aqdevice->CmdEventThread.WaitForThread(EVENTTHREAD_LOOPTIME)==FALSE)
	{
		aqdevice->NfcEventLoop();
	}
	aqdevice->CmdEventThread.SetCloseEvent();
	return 0;
}

//
const CString CDeviceCmd::mau = "00A404000BD4100000004151436F0001";
const CString CDeviceCmd::mode_w_cmd = "00F10100020202";
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
size_t CDeviceCmd::GetFindRegKeyEnumValue(HKEY hRKey, TCHAR *pRegName, vector<CString>& valueString)
{
	TCHAR    lpValue[MAX_REGDATA];
	TCHAR*    lpOutput=NULL;
	TCHAR    lpTmpData[10];
	DWORD    i, k;
	LONG     Result;
	DWORD    Size;
	HKEY     key=NULL;

	DWORD    Type;
	BYTE*     Data=NULL;
	TCHAR pBackGegName[MAX_REGDATA];
	ZeroMemory(pBackGegName,MAX_REGDATA);
	_tcscpy_s(pBackGegName, MAX_REGDATA, pRegName);
	if (RegOpenKeyEx(hRKey,pBackGegName,0,KEY_READ,&key) == ERROR_SUCCESS) 
	{
		// 값중에서 찾고자하는 값과 일치하는 것을 리스트에 추가합니다.
		Result=ERROR_SUCCESS;
		for (i=0;Result==ERROR_SUCCESS;i++) 
		{
			Size=MAX_REGDATA;
			Result=RegEnumValue(key,i,lpValue,&Size,NULL,NULL,NULL,NULL);
			if (Result==ERROR_SUCCESS)
			{
				Size=MAX_REGDATABIG;
				Data = new BYTE[Size+1];
				ZeroMemory(Data, (Size+1)*sizeof(BYTE));
				RegQueryValueEx(key,lpValue,NULL,&Type,Data,&Size);
				lpOutput = new TCHAR[(Size*3)+1];
				ZeroMemory(lpOutput, ((Size*3)+1)*sizeof(TCHAR));
				switch (Type) 
				{
				case REG_DWORD:
					wsprintf(lpOutput,TEXT("%d"),*(LPDWORD)Data);
					break;
				case REG_EXPAND_SZ:
				case REG_SZ:
					wsprintf(lpOutput,TEXT("%s"),Data);
					break;
				case REG_BINARY:
					lpOutput[0]=0;
					for(k=0; k < Size; k++)
					{
						if (k > 0) _tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), TEXT(" "));
						wsprintf(lpTmpData,TEXT("%002X"),Data[k]);
						_tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), lpTmpData);
					}
					break;
				default:
					wsprintf(lpOutput,TEXT("[%d]"),Type);
					lpOutput[0]=0;
					for(k=0; k < Size; k++)
					{
						if (k > 0) _tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), TEXT(" "));
						wsprintf(lpTmpData,TEXT("%02X"),Data[k]);
						_tcscat_s(lpOutput, ((Size*3)+1)*sizeof(TCHAR), lpTmpData);
					}
					break;
				}
				valueString.push_back(lpOutput);
				if(Data)
				{
					delete Data; Data = NULL;
				}
				if(lpOutput)
				{
					delete lpOutput; lpOutput=NULL;
				}
			}
		} 
		RegCloseKey(key);
	}
	return valueString.size();
}
//--------------------------------------------------------------
//|
//| Ndef data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveUriDataWrite(NfcHeader::Enum headertype, byte* _uridata, int uridatalen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcUriRecordmakePayloadData(headertype, _uridata, uridatalen, Ndefdata, Ndefdatalen);
		switch(PollingMode)
		{
		case AQPollingEventMode::PollingEventType_Card:
			{
				return NDEFDataWrite(Ndefdata, Ndefdatalen);
			}
			break;
		case AQPollingEventMode::PollingEventType_P2p:
			{

				return NPPClient(Ndefdata, Ndefdatalen);
			}
			break;
		}
	}
	return AQErrorCode::Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| Ndef Mifare data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen)
{
	//마이패어 Write
	if(PollingMode==AQPollingEventMode::PollingEventType_Reader)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcUriRecordmakeMifareWriteData(_uridata, uridatalen, Ndefdata, Ndefdatalen);
		return MIFAREWrite(sector, blocknum, Ndefdata, Ndefdatalen);
	}
	return AQErrorCode::Any_E_NotConnected;
}

//--------------------------------------------------------------
//|
//| Ndef Media "text/" data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveMediaTextDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcTnfMediaTypemakePayloadData(headertype, MediaMimetype::mime_text, MimeString, MimeStringlen, payloaddata, payloaddatalen, Ndefdata, Ndefdatalen);
		switch(PollingMode)
		{
		case AQPollingEventMode::PollingEventType_Card:
			{
				return NDEFDataWrite(Ndefdata, Ndefdatalen);
			}
			break;
		case AQPollingEventMode::PollingEventType_P2p:
			{

				return NPPClient(Ndefdata, Ndefdatalen);
			}
			break;
		}
	}
	return AQErrorCode::Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| Ndef Media "text/" data Write
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::ActiveMediaApplicationDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen)
{
	if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
	{
		int Ndefdatalen=MAX_COMMANDDATA;
		byte Ndefdata[MAX_COMMANDDATA];
		AQNDEFParser.NfcTnfMediaTypemakePayloadData(headertype, MediaMimetype::mime_application, MimeString, MimeStringlen, payloaddata, payloaddatalen, Ndefdata, Ndefdatalen);
		switch(PollingMode)
		{
		case AQPollingEventMode::PollingEventType_Card:
			{
				return NDEFDataWrite(Ndefdata, Ndefdatalen);
			}
			break;
		case AQPollingEventMode::PollingEventType_P2p:
			{

				return NPPClient(Ndefdata, Ndefdatalen);
			}
			break;
		}
	}
	return AQErrorCode::Any_E_NotConnected;
}
byte samselect[13]={0x00, 0xA4, 0x04, 0x00, 0x08, 0xD4, 0x10, 0x09, 0x31, 0x37, 0x00, 0x00, 0x01};
byte samcount[5]={0x00, 0xCA, 0x00, 0x02, 0x04};
//--------------------------------------------------------------
//|
//| Sam count 확인
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::GetSamCount(byte samIndex, int& _count)
{
	BOOL b=FALSE;
	if(ISO7816Open(samIndex)==AQErrorCode::Any_Ok)
	{
		byte RespData[MAX_COMMANDDATA];
		int  RespDatalen=MAX_COMMANDDATA;
		if(ISO7816CmdResp(samselect, 13, RespData, RespDatalen)==AQErrorCode::Any_Ok)
		{
			if(ISO7816CmdResp(samcount, 5, RespData, RespDatalen)==AQErrorCode::Any_Ok)
			{
				byte count[4];
				count[0]=RespData[4];
				count[1]=RespData[3];
				count[2]=RespData[2];
				count[3]=RespData[1];
				memcpy(&_count, count, 4);
				b=TRUE;
			}
		}
		ISO7816Close();
	}
	if(b)
		return AQErrorCode::Any_Ok;
	return AQErrorCode::Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| integer 리틀엔디안 빅엔디안 변경 byte type으로
//|
//---------------------------------------------------------------
void CDeviceCmd::integerEndianChangebyte(int _value, byte* _data)
{
	_data[0]=(byte)((_value&0xFF000000)>>24);
	_data[1]=(byte)((_value&0x00FF0000)>>16);
	_data[2]=(byte)((_value&0x0000FF00)>>8);
	_data[3]=(byte)(_value&0x000000FF);
}
//--------------------------------------------------------------
//|
//| byte type 리틀엔디안 빅엔디안 변경 integer type으로
//|
//---------------------------------------------------------------
void CDeviceCmd::byteEndianChangeinteger(byte* _data, int& _value)
{
	_value=0;
	_value |= (((int)_data[0])<<24)&0xFF000000;
	_value |= (((int)_data[1])<<16)&0x00FF0000;
	_value |= (((int)_data[2])<<8)&0x0000FF00;
	_value |= ((int)_data[3])&0x000000FF;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::shortEndianChangebyte(int _value, byte* _data)
{
	_data[0]=(byte)((_value&0x0000FF00)>>8);
	_data[1]=(byte)(_value&0x000000FF);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CDeviceCmd::byteEndianChangeshort(byte* _data, int& _value)
{
	_value=0;
	_value |= (((int)_data[0])<<8)&0x0000FF00;
	_value |= ((int)_data[1])&0x000000FF;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen) 
{ 
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{
		AQNDEFParser.CommandNFCData(strData, maxbuflen, NFCParsebuf, NFCParselen);
		return AQErrorCode::Any_Ok;
	}
	return AQErrorCode::Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::AQDeviceNFCData(char* strData, int maxbuflen) 
{ 
	if(strlen(strData) > 0 && AQNDEFParser.DllLoadOk())
	{
		if(PollingMode==AQPollingEventMode::PollingEventType_Card||PollingMode==AQPollingEventMode::PollingEventType_P2p)
		{
			int Ndefdatalen=MAX_COMMANDDATA;
			byte Ndefdata[MAX_COMMANDDATA];
			AQNDEFParser.CommandNFCData(strData, maxbuflen, Ndefdata, Ndefdatalen);
			switch(PollingMode)
			{
			case AQPollingEventMode::PollingEventType_Card:
				{
					return NDEFDataWrite(Ndefdata, Ndefdatalen);
				}
				break;
			case AQPollingEventMode::PollingEventType_P2p:
				{

					return NPPClient(Ndefdata, Ndefdatalen);
				}
				break;
			}
		}
	}
	return AQErrorCode::Any_E_NotConnected;
}
//--------------------------------------------------------------
//|
//| // NDEF 파싱 함수
//|
//---------------------------------------------------------------
AQErrorCode::Enum CDeviceCmd::NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen)
{
	if(AQNDEFParser.DllLoadOk())
	{
		BOOL b = AQNDEFParser.NFCDataParser(strData, strDatalen, parserpos, NFCParsebuf, NFCParselen);
		if(b)
			return AQErrorCode::Any_Ok;
		else
			return AQErrorCode::Any_E_None;
	}
	return AQErrorCode::Any_E_NotConnected;
}