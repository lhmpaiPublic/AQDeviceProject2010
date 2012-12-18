
#ifndef __AQDEVICE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __AQDEVICE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//
#define MAX_COMMANDDATA 2048
//FIRMWARE Update MAX_LEN(전체 길이)
#define MAX_FIRMWAREUPDATA 258
//펌웨어 업데이트 데이터 길이
#define MAX_FIRMWAREDATA 256
//
#define THREAD_LOOPTIME 200
//
#define EVENTTHREAD_LOOPTIME 100
//디버그 스래드
#if __DEBUGWRITE_
#define DEBUGWRITETHREAD_LOOPTIME 300
#endif//__DEBUGWRITE_
//
#define POLLINGSTARTLEN 3

//
#include "../HelpClass/TypeChangeHelp.h"
#include "../GlobalApi/GAFileStream.h"
#include "AQCmdformat.h"
#include "../AQNFCParser/AQNFCParser.h"
#include "DeviceCmd.h"
#define AQDC CDeviceCmd::getInstance()
#define AQDCParser CDeviceCmd::getParser()
#endif //__AQDEVICE_74F736E25AB94b5dA789E4730F58F2A1_H__