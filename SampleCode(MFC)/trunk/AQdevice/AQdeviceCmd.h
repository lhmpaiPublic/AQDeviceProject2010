
#ifndef __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus
class CAQdeviceCmd
{
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;
public:

private:
	void *AQInstance;
	//AQ NFc 객체 생성
	typedef AQErrorCode::Enum (WINAPI *type_AQNFCManager)(LPVOID);
	type_AQNFCManager mp_AQNFCManager;
	//AQ NFc 객체 소멸
	typedef void (WINAPI *type_AQNFCDestroy)();
	type_AQNFCDestroy mp_AQNFCDestroy;
	//인스턴스 객체 생성
	typedef void* (WINAPI *type_getInstance)();
	type_getInstance mp_getInstance;
	//인스턴스 객체 소멸
	typedef void (WINAPI *type_ReleaseInstance)();
	type_ReleaseInstance mp_ReleaseInstance;
	//NFC 초기화 함수
	typedef AQErrorCode::Enum (WINAPI *type_initDevice)(LPVOID , READEREVENTFUNC_ROUTINE , P2PEVENTFUNC_ROUTINE , CARDEVENTFUNC_ROUTINE );
	type_initDevice mp_initDevice;
	//카드 모드 세팅
	typedef void (WINAPI *type_SetFirstNFCCardModeSetting)(AQPollingCardType::Enum);
	type_SetFirstNFCCardModeSetting mp_SetFirstNFCCardModeSetting;
	//카드 모드 세팅
	typedef void (WINAPI *type_SetFirstNFCReaderModeSetting)(AQPollingReaderType::Enum);
	type_SetFirstNFCReaderModeSetting mp_SetFirstNFCReaderModeSetting;
	//카드 모드 세팅
	typedef void (WINAPI *type_SetFirstNFCP2PModeSetting)(AQPollingP2PType::Enum);
	type_SetFirstNFCP2PModeSetting mp_SetFirstNFCP2PModeSetting;
	//카드 모드 세팅
	typedef AQErrorCode::Enum (WINAPI *type_SetNFCCardMode)(CARDEVENTFUNC_ROUTINE, byte);
	type_SetNFCCardMode mp_SetNFCCardMode;
	//카드 모드 세팅
	typedef AQErrorCode::Enum (WINAPI *type_SetNFCReaderMode)(READEREVENTFUNC_ROUTINE, byte);
	type_SetNFCReaderMode mp_SetNFCReaderMode;
	//카드 모드 세팅
	typedef AQErrorCode::Enum (WINAPI *type_SetNFCP2PMode)(P2PEVENTFUNC_ROUTINE, byte);
	type_SetNFCP2PMode mp_SetNFCP2PMode;
	//디바이스 리셋 함수
	typedef BOOL (WINAPI *type_ModeReset_init)();
	type_ModeReset_init mp_ModeReset_init;
	//에러 값 가져오는 함수
	typedef BOOL (WINAPI *type_GetNFCCommandErrorData)(byte* , UINT&);
	type_GetNFCCommandErrorData mp_GetNFCCommandErrorData;
	//NFC 함수
	//polling start
	typedef AQErrorCode::Enum (WINAPI *type_PollingStart)(byte , byte , byte);
	type_PollingStart mp_PollingStart;
	//polling ReStart
	typedef AQErrorCode::Enum (WINAPI *type_PollingReStart)();
	type_PollingReStart mp_PollingReStart;
	//polling Stop
	typedef AQErrorCode::Enum (WINAPI *type_PollingStop)();
	type_PollingStop mp_PollingStop;
	//Session close
	typedef AQErrorCode::Enum (WINAPI *type_SESSIONClose)();
	type_SESSIONClose mp_SESSIONClose;
	//버전 체크
	typedef AQErrorCode::Enum (WINAPI *type_AQDeviceVersion)(byte*, int&);
	type_AQDeviceVersion mp_AQDeviceVersion;
	//APDU Command
	typedef AQErrorCode::Enum (WINAPI *type_NfcApduCommand)(byte* , int , byte* , int&);
	type_NfcApduCommand mp_NfcApduCommand;
	//Ndef Card Mode Write
	typedef AQErrorCode::Enum (WINAPI *type_NDEFDataWrite)(byte* , int);
	type_NDEFDataWrite mp_NDEFDataWrite;
	//Ndef Card Mode Read
	typedef AQErrorCode::Enum (WINAPI *type_NDEFDataRead)(byte* , int&);
	type_NDEFDataRead mp_NDEFDataRead;
	//Jewel
	typedef AQErrorCode::Enum (WINAPI *type_JEWELTOPAZCmdResp)(byte , byte* , int , byte* , int&);
	type_JEWELTOPAZCmdResp mp_JEWELTOPAZCmdResp;
	//ISO 15693
	typedef AQErrorCode::Enum (WINAPI *type_ISO15693CmdResp)(byte , byte* , int , byte* , int&);
	type_ISO15693CmdResp mp_ISO15693CmdResp;
	//ISO 7816 Open
	typedef AQErrorCode::Enum (WINAPI *type_ISO7816Open)(byte);
	type_ISO7816Open mp_ISO7816Open;
	//ISO 7816 Close
	typedef AQErrorCode::Enum (WINAPI *type_ISO7816Close)();
	type_ISO7816Close mp_ISO7816Close;
	//ISO 7816 Apdu Command
	typedef AQErrorCode::Enum (WINAPI *type_ISO7816CmdResp)(byte* , int , byte* , int&);
	type_ISO7816CmdResp mp_ISO7816CmdResp;
	//P2P IP1타입
	typedef AQErrorCode::Enum (WINAPI *type_NFCIp1Send)(byte , byte* , int);
	type_NFCIp1Send mp_NFCIp1Send;
	//P2P Receive
	typedef AQErrorCode::Enum (WINAPI *type_NPPServer)();
	type_NPPServer mp_NPPServer;
	//P2P Send 함수
	typedef AQErrorCode::Enum (WINAPI *type_NPPClient)(byte* , int);
	type_NPPClient mp_NPPClient;
	//Mifare 인증 함수
	typedef AQErrorCode::Enum (WINAPI *type_MIFAREAuth)(byte , byte , byte* , int);
	type_MIFAREAuth mp_MIFAREAuth;
	//Mifare Read 함수
	typedef AQErrorCode::Enum (WINAPI *type_MIFARERead)(byte , byte , byte* , int&);
	type_MIFARERead mp_MIFARERead;
	//Mifare Write 함수
	typedef AQErrorCode::Enum (WINAPI *type_MIFAREWrite)(byte , byte , byte* , int&);
	type_MIFAREWrite mp_MIFAREWrite;
	//Sam Count
	typedef AQErrorCode::Enum (WINAPI *type_GetSamCount)(byte, int&);
	type_GetSamCount mp_GetSamCount;

	//Uri Parser 함수
	typedef void (WINAPI *type_NDEFUriParser)(NfcHeader::Enum, byte*, int, byte*, int&);
	type_NDEFUriParser mp_NDEFUriParser;
	//Mifare Uri Parser 함수
	typedef void (WINAPI *type_NDEFMifareUriParser)(byte*, int, byte*, int&);
	type_NDEFMifareUriParser mp_NDEFMifareUriParser;
	//Media Type "text/" Parser 함수
	typedef void (WINAPI *type_NDEFMediaTextParser)(NfcHeader::Enum, byte*, int, byte*, int, byte*, int&);
	type_NDEFMediaTextParser mp_NDEFMediaTextParser;
	//Media Type "application/" Parser 함수
	typedef void (WINAPI *type_NDEFMediaApplicationParser)(NfcHeader::Enum, byte*, int, byte*, int, byte*, int&);
	type_NDEFMediaApplicationParser mp_NDEFMediaApplicationParser;
	//Uri Type Ndef Data Write
	typedef AQErrorCode::Enum (WINAPI *type_ActiveUriDataWrite)(NfcHeader::Enum, byte*, int);
	type_ActiveUriDataWrite mp_ActiveUriDataWrite;
	//Uri Type Ndef Data Mifare Write
	typedef AQErrorCode::Enum (WINAPI *type_ActiveMifareUriDataWrite)(byte, byte, byte*, int);
	type_ActiveMifareUriDataWrite mp_ActiveMifareUriDataWrite;
	//Ndef Media data text/ Write
	typedef AQErrorCode::Enum (WINAPI *type_ActiveMediaTextDataWrite)(NfcHeader::Enum, byte*, int, byte*, int);
	type_ActiveMediaTextDataWrite mp_ActiveMediaTextDataWrite;
	//Ndef Media data application/ Write
	typedef AQErrorCode::Enum (WINAPI *type_ActiveMediaApplicationDataWrite)(NfcHeader::Enum, byte*, int, byte*, int);
	type_ActiveMediaApplicationDataWrite mp_ActiveMediaApplicationDataWrite;
	//
	typedef AQErrorCode::Enum (WINAPI *type_CommandNFCData)(char*, int , byte* , int& );
	type_CommandNFCData mp_CommandNFCData;
	//
	typedef AQErrorCode::Enum (WINAPI *type_AQDeviceNFCData)(char*, int );
	type_AQDeviceNFCData mp_AQDeviceNFCData;
	//
	typedef AQErrorCode::Enum (WINAPI *type_NFCDataParser)(byte* , int , int& , byte* , int& );
	type_NFCDataParser mp_NFCDataParser;


	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);
	void DebugEditCall(CString str);
public:
	//생성자
	CAQdeviceCmd(void);
	//소멸자
	~CAQdeviceCmd(void);
	//
	BOOL initAQdeviceCmd(HWND _hWnd, LPCTSTR dlllib);
	//
	void Release(void);
	//AQ NFc 객체 생성
	AQErrorCode::Enum AQNFCManager(LPVOID lpThreadParameter);
	//인스턴스 객체 소멸
	void  AQNFCDestroy(void);
	//AQ Device Instance 객체 가져오기
	void* getInstance();
	//인스턴스 객체 소멸
	void ReleaseInstance();
	//NFC 초기화 함수
	AQErrorCode::Enum initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc);
	//카드 모드 세팅
	void SetFirstNFCCardModeSetting(AQPollingCardType::Enum cardmode);
	//Reader 모드 세팅
	void SetFirstNFCReaderModeSetting(AQPollingReaderType::Enum readermode);
	//Card 모드 세팅
	void SetFirstNFCP2PModeSetting(AQPollingP2PType::Enum p2pmode);
	//Card Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype);
	//Reader Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode);
	//P2P Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);
	//디바이스 리셋 함수
	BOOL ModeReset_init();
	//에러 값 가져오는 함수
	BOOL GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen);
	//NFC 함수
	//폴링 스타트 함수
	AQErrorCode::Enum PollingStart(byte reader, byte p2p, byte card);
	//폴링 다시 스타트
	AQErrorCode::Enum PollingReStart();
	//Polling Stop
	AQErrorCode::Enum PollingStop();
	//Session close
	AQErrorCode::Enum SESSIONClose();
	//디바이스 버전 채크
	AQErrorCode::Enum  AQDeviceVersion(byte* version, int& resplen);
	//Apdu cmdresp
	AQErrorCode::Enum  NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
	//Ndef data Write
	AQErrorCode::Enum  NDEFDataWrite(byte* Ndefdata, int len);
	//Ndef data Read
	AQErrorCode::Enum  NDEFDataRead(byte* respdata, int& resplen);
	//jewel
	AQErrorCode::Enum  JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
	//ISO15693 APDU Command
	AQErrorCode::Enum  ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
	//ISO 7816 Open
	AQErrorCode::Enum  ISO7816Open(byte samIndex);
	//ISO 7816 Close
	AQErrorCode::Enum  ISO7816Close();
	//ISO 7816 APDU Command
	AQErrorCode::Enum  ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//P2p 구현 함수
	//Ip1타입 P2p
	AQErrorCode::Enum  NFCIp1Send(byte mi, byte* _data, int len);
	//P2p Receive
	AQErrorCode::Enum  NPPServer();
	//P2p Send
	AQErrorCode::Enum  NPPClient(byte* _data, int len);
	//Mifare
	//키 인증 함수
	AQErrorCode::Enum  MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
	//Data Read 함수
	AQErrorCode::Enum  MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
	//Data Write 함수
	AQErrorCode::Enum  MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);
	//Sam Count
	AQErrorCode::Enum GetSamCount(byte samIndex, int& _count);

	//Uri Parser 함수
	void  NDEFUriParser(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Mifare Uri Parser 함수
	void NDEFMifareUriParser(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Media Type "text/" Parser 함수
	void NDEFMediaTextParser(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Media Type "application/" Parser 함수
	void NDEFMediaApplicationParser(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);
	//Uri Type Ndef Data Write
	AQErrorCode::Enum ActiveUriDataWrite(NfcHeader::Enum headertype, byte* Ndefdata, int len);
	//Uri Type Ndef Data Mifare Write
	AQErrorCode::Enum ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen);
	//Ndef Media data text/ Write
	AQErrorCode::Enum ActiveMediaTextDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
	//Ndef Media data application/ Write
	AQErrorCode::Enum ActiveMediaApplicationDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);

	//
	AQErrorCode::Enum  CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
	//
	AQErrorCode::Enum  AQDeviceNFCData(char* strData, int maxbuflen);
	// NDEF 파싱 함수
	AQErrorCode::Enum NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen);
};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQDEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
