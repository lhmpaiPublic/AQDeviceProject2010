
#ifndef __AQNFCPARSER_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQNFCPARSER_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus

class CAQNFCParser
{
private:
	HMODULE  m_module;
	BOOL   bLoadModule;
	HWND	hWndp;
	FARPROC GetProcAddressFunc(LPCTSTR lpProcName);

	//
	typedef void (WINAPI *type_CommandNFCData)(char*, int , byte* , int& );
	type_CommandNFCData mp_CommandNFCData;

	//
	typedef void (WINAPI *type_NfcUriRecordmakePayloadData)(NfcHeader::Enum , byte* , int , byte* , int& );
	type_NfcUriRecordmakePayloadData mp_NfcUriRecordmakePayloadData;

	//
	typedef void (WINAPI *type_NfcUriRecordmakePayloadDataUTF8Text)(NfcHeader::Enum , byte* , int , byte* , int , byte* , int& );
	type_NfcUriRecordmakePayloadDataUTF8Text mp_NfcUriRecordmakePayloadDataUTF8Text;

	//
	typedef void (WINAPI *type_NfcUriRecordmakePayloadDataUTF16Text)(NfcHeader::Enum , byte* , int , byte* , int , byte* , int& );
	type_NfcUriRecordmakePayloadDataUTF16Text mp_NfcUriRecordmakePayloadDataUTF16Text;

	//
	typedef void (WINAPI *type_NfcTnfMediaTypemakePayloadData)(NfcHeader::Enum , MediaMimetype::Enum , byte* , int , byte* , int , byte* , int& );
	type_NfcTnfMediaTypemakePayloadData mp_NfcTnfMediaTypemakePayloadData;

	//
	typedef void (WINAPI *type_NfcExternalRecordmakePayloadData)(NfcHeader::Enum , byte* , int ,  byte* , int , byte* , int& );
	type_NfcExternalRecordmakePayloadData mp_NfcExternalRecordmakePayloadData;

	//
	typedef void (WINAPI *type_NfcUriRecordmakeMifareWriteData)(byte* , int , byte* , int& );
	type_NfcUriRecordmakeMifareWriteData mp_NfcUriRecordmakeMifareWriteData;

	//
	typedef void (WINAPI *type_NfcUriRecordNdefmakeMifareWriteData)(byte* , int , byte* , int& );
	type_NfcUriRecordNdefmakeMifareWriteData mp_NfcUriRecordNdefmakeMifareWriteData;
	//
	typedef int (WINAPI *type_NFCDataParser)(byte* , int, int& , byte* , int& );
	type_NFCDataParser mp_NFCDataParser;
public:
	//积己磊
	CAQNFCParser(void);
	//家戈磊
	~CAQNFCParser(void);
	//
	BOOL initAQNFCParser(HWND _hWnd, LPCTSTR dlllib);
	//
	BOOL DllLoadOk();

	//
	void  CommandNFCData(char* strData, int maxbuflen, byte* NFCParsebuf, int& NFCParselen);
	//
	void NfcUriRecordmakePayloadData(NfcHeader::Enum headertype, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//
	void NfcUriRecordmakePayloadDataUTF8Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//
	void NfcUriRecordmakePayloadDataUTF16Text(NfcHeader::Enum headertype, byte* lang, int langlen, byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);

	//
	//
	void NfcTnfMediaTypemakePayloadData(NfcHeader::Enum headertype, MediaMimetype::Enum mime, byte* MimeString, int MimeStringlen, byte* payloaddata, int payloaddatalen, byte* NfcParserData, int& NfcParserDatalen);

	//
	//
	void NfcExternalRecordmakePayloadData(NfcHeader::Enum headertype, byte* tyep, int typelen,  byte* payload, int payloadlen, byte* NfcParserData, int& NfcParserDatalen);

	//
	void NfcUriRecordmakeMifareWriteData(byte* uridata, int uridatalen, byte* NfcParserData, int& NfcParserDatalen);
	//
	void NfcUriRecordNdefmakeMifareWriteData(byte* ndefdata, int ndefdatalen, byte* NfcParserData, int& NfcParserDatalen);
	// NDEF 颇教 窃荐
	BOOL NFCDataParser(byte* strData, int strDatalen, int& datapos, byte* NFCParsebuf, int& NFCParselen);
};
#ifdef __cplusplus
	}
#endif //__cplusplus
#endif// __AQNFCPARSER_74F736E25AB94b5dA789E4730F58F2A1_H__
