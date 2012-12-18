
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//Reader Event Func
typedef DWORD (WINAPI *READEREVENTFUNC)(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
typedef READEREVENTFUNC READEREVENTFUNC_ROUTINE;
//P2P Event Func
typedef DWORD (WINAPI *P2PEVENTFUNC)(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
typedef P2PEVENTFUNC P2PEVENTFUNC_ROUTINE;
//Card Event Func
typedef DWORD (WINAPI *CARDEVENTFUNC)(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
typedef CARDEVENTFUNC CARDEVENTFUNC_ROUTINE;
//Update Event Func
typedef DWORD (WINAPI *FIRMWAREUPDATEEVENTFUNC)(LPVOID lpThreadParameter, FirmUpdateEventKind::Enum updatekind, byte* eventdata, int eventdatalen);
typedef FIRMWAREUPDATEEVENTFUNC FIRMWAREUPDATEEVENTFUNC_ROUTINE;
class CDeviceCmd
{
	//모듈 NFC Open 상태 설정
	AQErrorCode::Enum OpenState;
	//싱글턴 객체
	static CDeviceCmd* AQdeviceSingle;

	static const CString mau;
	static const CString mode_w_cmd;
	//Reader Func
	READEREVENTFUNC_ROUTINE readfunc;
	//P2P Func
	P2PEVENTFUNC_ROUTINE p2pfunc;
	//Reader Func
	CARDEVENTFUNC_ROUTINE cardfunc;
	//이벤트를 받을 클래스 객체
	LPVOID lpEventTaget;

	//PollingStartMode 상태 플래그
	AQPollingEventMode::Enum PollingMode;
	//NFC Open fd
	byte nfcopenfd;
	//시리얼 통신 클래스
	CSerial nfcserial;
	//Resp Func Code
	AQCmdKind::Enum RespFuncFlag;
	//Resp Error Code
	AQErrorCode::Enum RespErrorCode;
	// 받은 데이터 길이
	byte NfcReceiveData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int NfcReceivelen;
	// 받은 데이터 길이
	byte RespData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int Resplen;
	// 받은 데이터 길이
	byte RespErrorData[MAX_COMMANDDATA];
	int RespErrorlen;
	//
	int MakeNdefdatalen;
	byte MakeNdefdata[MAX_COMMANDDATA];
	//Resp 이벤트를 받기 위한 스래드
	//NFC Event thread에서 이벤트 사용(응답 이벤트 Open, 등등 함수 타입으로 만든 객체에서 대기 상황에서 호출)
	CEvent RespEvent;
	//NFC Event thread Command에 대한 모든 이벤트를 받는다
	CThread NfcThread;
	//AQ 디바이스에 Target 이 진입했을 때 이벤트 처리를 위한 스래드
	//NfcThread 스래드를 세우면 안되므로 독립적 스래드로 처리하기 위한 객체
	CThread CmdEventThread;
	//CmdEventThread 객체에서 사용하는 이벤트 객체
	CEvent EventRespEvent;

	//메시지 이벤트 윈도우 핸들
	//HWND hWnd;

	//
	CAQNFCParser AQNDEFParser;
	static CAQNFCParser* AQNDEFParserSingle;
	
	//시리얼 컴포트 저장
	CString ActiveComPort;
	//폴링 스타트 타입 저장(ReStart 때 세팅 값 사용)
	byte PollingStartCommand[POLLINGSTARTLEN+1];
	//
	//ISO 7816 Open
	BOOL bISO7816Open;
	//ISO 7816이 오픈 되었을 때 ID 값
	byte Iso7816Opendata[2];

	//시리얼 포트 찾기
	//
	static size_t GetFindRegKeyEnumValue(HKEY hRKey, TCHAR *pRegName, vector<CString>& valueString);
	//Crc c 코드
	unsigned short UpdateCrc(unsigned char ch, unsigned short* lpwCrc);
	void ComputeCrc(byte *Data, int Length, byte& TransmitFirst, byte& TransmitSecond);
	//Command Data
	UINT makeCommandData(byte stx, byte cmd, byte* data, int datalen, byte* CommandData, int& CommandDatalen);
	//실제 파서할 데이터 추출 함수
	int GetNfcLoddingData(byte* data, int& datalen);
	//이벤트 루프
	BOOL NfcLoop();
	//이벤트 루프
	BOOL NfcEventLoop();
	//Serial Polling Loop
	AQErrorCode::Enum NfcResponseLoop(AQCmdKind::Enum& func, byte* data, int readlen);
	
	//클래스 객체를 초기 상태로 복귀
	void Release(void);

	//NFC Open
	AQErrorCode::Enum NFCOpen();
	//NFC Open Faile call
	AQErrorCode::Enum NFCAgainOpen();
	//NFC Close
	AQErrorCode::Enum NFCClose();
	//Polling Start
	AQErrorCode::Enum PollingSettingStart(byte reader, byte p2p, byte card);

	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	//Event thread 함수
	static  DWORD WINAPI EventThreadProcess(LPVOID lpArg);

	//integer 리틀엔디안 빅엔디안 변경 byte type으로
	void integerEndianChangebyte(int _value, byte* _data);
	//byte type 리틀엔디안 빅엔디안 변경 integer type으로
	void byteEndianChangeinteger(byte* _data, int& _value);
	//short 리틀엔디안 빅엔디안 변경 byte type으로
	void shortEndianChangebyte(int _value, byte* _data);
	//byte type 리틀엔디안 빅엔디안 변경 short type으로
	void byteEndianChangeshort(byte* _data, int& _value);
public:
	//AQ device 클래스 인스턴스 생성
	static CDeviceCmd* getInstance();
	//AQ device 클래스 인스턴스 생성
	static CAQNFCParser* getParser();
	//AQ device 클래스 인스턴스 객체 소멸
	static void ReleaseInstance();
	//생성자
	CDeviceCmd(void);
	//소멸자
	~CDeviceCmd(void);
	//NFC 기능 생성 메니저
	AQErrorCode::Enum initAQNFC(LPVOID lpThreadParameter);
	//디바이스 초기화
	AQErrorCode::Enum initDevice(LPVOID lpThreadParameter, READEREVENTFUNC_ROUTINE _readfunc, P2PEVENTFUNC_ROUTINE _p2pfunc, CARDEVENTFUNC_ROUTINE _cardfunc);

	//Card Mode 처음 세팅 함수
	void SetFirstNFCCardModeSetting(AQPollingCardType::Enum cardmode);
	//Reader Mode 처음 세팅 함수
	void SetFirstNFCReaderModeSetting(AQPollingReaderType::Enum readermode);
	//P2P Mode 처음 세팅 함수
	void SetFirstNFCP2PModeSetting(AQPollingP2PType::Enum p2pmode);

	//Card Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCCardMode(CARDEVENTFUNC_ROUTINE _cardfunc, byte cardtype);
	//Reader Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCReaderMode(READEREVENTFUNC_ROUTINE _readfunc, byte readermode);
	//P2P Mode 처음 세팅 함수
	AQErrorCode::Enum SetNFCP2PMode(P2PEVENTFUNC_ROUTINE _p2pfunc, byte p2ptype);

	//디바이스 다시 초기화(시리얼 포트까지 초기화)
	BOOL ModeReset_init();
	//에러 상태 체크 함수
	BOOL GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen);

	//NFC 함수
	//Polling Start
	AQErrorCode::Enum PollingStart(byte reader, byte p2p, byte card);
	//Polling ReStart
	AQErrorCode::Enum PollingReStart();
	//Polling Stop
	AQErrorCode::Enum PollingStop();
	//Session close
	AQErrorCode::Enum SESSIONClose();
	//Paramter Set
	AQErrorCode::Enum SetParameter(SetParameterCmdType::Enum param, byte* data, int datalen);
	//Parameter get
	AQErrorCode::Enum GetParameter(GetParameterCmdType::Enum param, byte* respdata, int& resplen);
	//디바이스 버전 채크
	AQErrorCode::Enum AQDeviceVersion(byte* version, int& resplen);
	//AQ Sam 인증값 초기화 함수
	AQErrorCode::Enum AQAuthSamInit(byte* SamAuth, int& SamAuthlen);
	//AQ Sam 서버 인증 확인
	AQErrorCode::Enum AQAuthVerify(byte* Authdata, int Authlen, byte* respdata, int& resplen);
	//Apdu cmdresp
	AQErrorCode::Enum NfcApduCommand(byte* Apdudata, int len, byte* respdata, int& resplen);
	//Card Mode 사용 함수
	//Ndef data Write
	AQErrorCode::Enum NDEFDataWrite(byte* Ndefdata, int len);
	//Ndef data Read
	AQErrorCode::Enum NDEFDataRead(byte* respdata, int& resplen);
	//
	AQErrorCode::Enum FELICACmdResp(FelicaCmdType::Enum _cmdtype, byte* _data, int len, byte* respdata, int& resplen);
	//
	AQErrorCode::Enum JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len, byte* respdata, int& resplen);
	//
	AQErrorCode::Enum ISO15693CmdResp(byte _cmd, byte* payload, int len, byte* respdata, int& resplen);
	//
	AQErrorCode::Enum ISO7816Open(byte samIndex);
	//
	AQErrorCode::Enum ISO7816Close();
	//
	AQErrorCode::Enum ISO7816CmdResp(byte* cmddata, int len, byte* respdata, int& resplen);
	//P2p 구현 함수
	//
	AQErrorCode::Enum NFCIp1Send(byte mi, byte* _data, int len);
	//
	AQErrorCode::Enum NPPServer();
	//
	AQErrorCode::Enum NPPClient(byte* _data, int len);
	//Mifare
	//키 인증 함수
	AQErrorCode::Enum MIFAREAuth(byte sector, byte keykind, byte* keydata, int len);
	//Data Read 함수
	AQErrorCode::Enum MIFARERead(byte sector, byte blocknum, byte* respdata, int& resplen);
	//Data Write 함수
	AQErrorCode::Enum MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);

	//Ndef Uri data Write
	AQErrorCode::Enum ActiveUriDataWrite(NfcHeader::Enum headertype, byte* Ndefdata, int len);
	//Ndef Mifare Uri data Write
	AQErrorCode::Enum ActiveMifareUriDataWrite(byte sector, byte blocknum, byte* _uridata, int uridatalen);
	
	//Ndef Media data text/ Write
	AQErrorCode::Enum ActiveMediaTextDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
	//Ndef Media data application/ Write
	AQErrorCode::Enum ActiveMediaApplicationDataWrite(NfcHeader::Enum headertype, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen);
	//External data Write
	AQErrorCode::Enum ActiveExternalDataWrite(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen);
	//Sam count 확인
	AQErrorCode::Enum GetSamCount(byte samIndex, int& _count);
	//
	AQErrorCode::Enum CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
	//
	AQErrorCode::Enum AQDeviceNFCData(char* strData, int maxbuflen);
	// NDEF 파싱 함수
	AQErrorCode::Enum NFCDataParser(byte* strData, int strDatalen, int& parserpos, byte* NFCParsebuf, int& NFCParselen);
private:
	//NFC Open Error 시 펌웨어 업데이트 진행중 상태 체크
	CEvent FirmUpdatePollingEvent;
	//
	FWUpdateCmdEvent::Enum FirmUpdateState;
	//
	char FirmwareFileName[MAX_PATH];
	//Reader Func
	FIRMWAREUPDATEEVENTFUNC_ROUTINE firmwareupdatefunc;
	//Resp Func Code
	FWUpdateCmdEvent::Enum RespFirmUpdateFlag;
	//Firmware update 스래드
	CThread FirmwareUpdateThread;
	//Firware update 이벤트
	CEvent FirmwareUpdateRespEvent;
	//Firmware Update thread 함수
	static  DWORD WINAPI FirmwareUpdateThreadProcess(LPVOID lpArg);
	//
	AQErrorCode::Enum FirmwareResponseLoop(FWUpdateCmdEvent::Enum& func, byte* data, int readlen);
	//
	int GetFirmwareUpdateLoddingData(byte* data, int& datalen);
	//이벤트 루프
	void FirmwareUpdateLoop();
	//firmware update Crc c 코드
	void FirmwareUpdateComputeCrc(byte *Data, int Length, byte& crcdate);
	//firmware update command data
	UINT makeFirmwareUpdateCommandData(byte stx, byte cmd, byte* data, int datalen, byte ext, byte* CommandData, int& CommandDatalen);

public:
	//Firmware Update 세팅 함수
	AQErrorCode::Enum SetFirmwareUpdateMode(FIRMWAREUPDATEEVENTFUNC_ROUTINE _firmwareupdatefunc, char* filename, int filenamelen);
	//Firmware Update 요청 함수
	AQErrorCode::Enum FWUpdateRequest();
	//
	AQErrorCode::Enum FWUpdateStart();
	//
	AQErrorCode::Enum FWUpdateRun(byte* data, int len);
	//
	AQErrorCode::Enum FWUpdateStop();
private:
	struct EventData
	{
		EventData(byte* _data, int _len):
		data(NULL),
		datalen(0)
		{
			if(_data && _len > 0)
			{
				data = new byte[_len+1];
				if(data)
				{
					memset(data, 0, _len+1);
					memcpy(data, _data, _len);
					datalen = _len;
				}
			}
		}
		void deletedata()
		{
			if(data)
			{
				delete data; datalen = 0;
			}
		}
		byte* data;
		int datalen;
	};
	queue<EventData> EventQ;
private:
#if __DEBUGWRITE_
		struct DebugWriteData
		{
			DebugWriteData(CString _str, byte* _data, int _len):
		data(NULL),
			datalen(0),
			inout(_T(""))
		{
			if(_data && _len > 0)
			{
				data = new byte[_len+1];
				if(data)
				{
					memset(data, 0, _len+1);
					memcpy(data, _data, _len);
					datalen = _len;
				}
			}
			inout = _str;
		}
		void deletedata()
		{
			if(data)
			{
				delete data; datalen = 0;
			}
		}
		byte* data;
		int datalen;
		CString inout;
		};
		queue<DebugWriteData> DebugQ;
		//AQ Device 프로토콜(시리얼 통신 전송 및 수신) 데이터 출력
		CThread DebugWriteThread;
		//문서 출력을 위한 스래드 객체
		static  DWORD WINAPI DebugWriteProcess(LPVOID lpArg);
		//
		void DebugTextWrite();
#endif//
};
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
