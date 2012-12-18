// AQdeviceDll.cpp : DLL 응용 프로그램을 위해 내보낸 함수를 정의합니다.
//

#include "stdafx.h"

namespace AQNfcStartMode
{
	enum Enum{
		Mode_None = 0x00,
		ReaderMode = 0x10,
		ReaderMode_TypeA = 0x11,
		ReaderMode_TypeB = 0x12,
		ReaderMode_Felica212 = 0x13,
		ReaderMode_Felica424 = 0x14,
		ReaderMode_Iso15693 = 0x15,
		P2PMode = 0x40,
		P2PMode_106Kpassive = 0x41,
		P2PMode_212Kpassive = 0x42,
		P2PMode_424Kpassive = 0x43,
		P2PMode_106Kactive = 0x44,
		P2PMode_212Kactive = 0x45,
		P2PMode_424Kactive = 0x46,
		CardMode = 0x80,
		CardMode_Hostcard = 0x81,
		CardMode_Swpcard = 0x82,
		CardMode_Wicard = 0x83
	};
}
//NFC P2P Start Kind(종류) Server, Client
namespace P2PStartKind
{
	//NFC Polling P2P 타입
	enum Enum{
		P2PKind_None = 0x00,
		P2PKind_ServerSet = 0x01,
		P2PKind_ClientSet = 0x02,
	};
}
namespace AQNFCWriteType
{
	enum Enum{
		NFCWrite_NdefDataWrite = 0x20,
		NFCWrite_MifareWrite = 0x32,
		NFCWrite_NppClient = 0x53,
		NFCWrite_None = 0xFF
	};
}
namespace AQErrorCode
{
	enum Enum{
		Any_Ok =  0x00,
		Any_E_NotConnected=0x01,
		Any_E_CmdParUnknown=0x02,
		Any_E_Nok=0x03,
		Any_E_NoPipeAvailable=0x04,
		Any_E_RegParUnknown=0x05,
		Any_E_PipeNotOpened=0x06,
		Any_E_CmdNotSupported=0x07,
		Any_E_Inhibited=0x08,
		Any_E_Timeout=0x09,
		Any_E_RegAccessDenied=0x0A,
		Any_E_PipeAccessDenied=0x0B,
		Any_E_CrcError=0x80,
		Any_E_SamCount=0x81,
		Any_E_SamExpired=0x82,
		Any_E_SamLicense=0x83,
		Any_E_SamInvalid=0x84,
		Any_E_SamEmpty=0x85,
		Any_E_SamInvalidLicense=0x86,
		Any_E_NotNfcOpen=0xF1,
		Any_E_NotNfc7816Open=0xF2,
		Any_E_NotSerialPort=0xF3,
		Any_E_NotLoadLib=0xF4,
		Any_E_None=0xFF
	};
}
//NFC Polling Reader 타입
namespace AQPollingReaderType
{
	//NFC Polling Reader 타입
	enum Enum{
		//Reader Mode Setting
		Reader_None = 0x00,
		Reader_TypeA = 0x01,
		Reader_TypeB = 0x02,
		Reader_Felica212 = 0x04,
		Reader_Felica424 = 0x08,
		Reader_Iso15693 = 0x10
	};
}
//NFC Polling P2P 타입
namespace AQPollingP2PType
{
	//NFC Polling P2P 타입
	enum Enum{
		P2P_None = 0x00,
		P2P_106Kpassive = 0x01,
		P2P_212Kpassive = 0x02,
		P2P_424Kpassive = 0x04,
		P2P_106Kactive = 0x08,
		P2P_212Kactive = 0x10,
		P2P_424Kactive = 0x20
	};
}
//NFC Polling Card 타입
namespace AQPollingCardType
{
	//NFC Polling Card 타입
	enum Enum{
		//Card Emulation Mode Setting
		Card_None = 0x00,
		Card_Hostcard = 0x01,
		Card_Swpcard = 0x02,
		Card_Wicard = 0x04
	};
}
//NFC ReaderMode Event Discovered TargetType
namespace ReaderModeDiscovered
{
	//NFC ReaderMode Event Discovered TargetType
	enum Enum{
		TypeA=0x01,
		MifareEtcTag=0x02,
		Mifare1k4k=0x04,
		TypeB=0x08,
		Felica=0x10,
		JewelTopaz=0x20,
		Iso15693=0x40
	};
}
//NFC ReaderMode Event Discovered TargetType
namespace P2pNfcActivatedMode
{
	//NFC ReaderMode Event Discovered TargetType
	enum Enum{
		PassiveMode=0x00,
		ActiveMode=0x01
	};
}
//NFC ReaderMode Event Kind
namespace AQEventReaderKind
{
	//NFC ReaderMode Event Kind
	enum Enum{
		TargetDiscovered = 0x10,
		TargetEventLost = 0x11
	};
}
//NFC P2PMode Event Kind
namespace AQEventP2PKind
{
	//NFC P2PMode Event Kind
	enum Enum{
		NfcActivated=0x10,
		NfcDeactivated=0x11,
		NfcReciveData=0x12,
		NfcNppData=0x13,
		Llcp_Activated=0x14,
		Llcp_DeActivated=0x15
	};
}
//NFC CardMode Event Kind
namespace AQEventCardKind
{
	//NFC CardMode Event Kind
	enum Enum{
		FieldOn = 0x11,
		CardDeactivated = 0x12,
		CardActivated = 0x13,
		FieldOff = 0x14,
		Transaction = 0x15
	};
}
//Nfc Header index
namespace NfcHeader
{
	enum Enum{
		header_full=0x00,
		header_first=0x01,
		header_middle=0x02,
		header_last=0x03
	};
}
//Media Mime Type
namespace MediaMimetype
{
	enum Enum{
		mime_text=0x00,
		mime_application=0x01
	};
}
//Reader Event Func
typedef DWORD (WINAPI *READEREVENTFUNC)(LPVOID lpThreadParameter, AQEventReaderKind::Enum readkind, byte* eventdata, int eventdatalen);
typedef READEREVENTFUNC READEREVENTFUNC_ROUTINE;
//P2P Event Func
typedef DWORD (WINAPI *P2PEVENTFUNC)(LPVOID lpThreadParameter, AQEventP2PKind::Enum p2pkind, byte* eventdata, int eventdatalen);
typedef P2PEVENTFUNC P2PEVENTFUNC_ROUTINE;
//Card Event Func
typedef DWORD (WINAPI *CARDEVENTFUNC)(LPVOID lpThreadParameter, AQEventCardKind::Enum cardkind, byte* eventdata, int eventdatalen);
typedef CARDEVENTFUNC CARDEVENTFUNC_ROUTINE;
