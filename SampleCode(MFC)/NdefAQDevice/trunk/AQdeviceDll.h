// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

// 
extern "C" __declspec(dllimport) void*  _stdcall getInstance(void);
extern "C" __declspec(dllimport) void  _stdcall ReleaseInstance(void);
//디바이스 초기화
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc);

//Card Mode 처음 세팅 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall  SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte _cardtype);
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte _readermode);
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall  SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte _p2ptype);
//Card Mode 처음 세팅 함수
extern "C" __declspec(dllimport) void  _stdcall SetFirstNFCCardModeSetting(AQPollingCardType cardmode);
//Reader Mode 처음 세팅 함수
extern "C" __declspec(dllimport) void  _stdcall SetFirstNFCReaderModeSetting(AQPollingReaderType readermode);
//P2P Mode 처음 세팅 함수
extern "C" __declspec(dllimport) void  _stdcall SetFirstNFCP2PModeSetting(AQPollingP2PType p2pmode);

//디바이스 다시 초기화(시리얼 포트까지 초기화)
extern "C" __declspec(dllimport) BOOL  _stdcall ModeReset_init();
//
extern "C" __declspec(dllimport) BOOL  _stdcall GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen);

//NFC 함수
//Polling Start
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall PollingStart(byte reader, byte p2p, byte card);
//Polling ReStart
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall PollingReStart();
//Polling Stop
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall PollingStop();
//Session close
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SESSIONClose();
//SetParameter
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen);
//GetPrameter
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen);
//디바이스 버전 채크
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceVersion();
//Apdu cmdresp
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
//Ndef data Write
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NDEFDataWrite(byte* Ndefdata, int len);
//Ndef data Read
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NDEFDataRead(byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816Open(byte samIndex);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816Close();
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
//P2p 구현 함수
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NFCIp1Send(byte mi, byte* _data, int len);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NPPServer();
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall NPPClient(byte* _data, int len);
//Mifare
//키 인증 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
//Data Read 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
//Data Write 함수
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);

//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum  _stdcall AQDeviceNFCData(char* strData, int maxbuflen);
//
extern "C" __declspec(dllimport) AQErrorCode::Enum __stdcall  NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen);