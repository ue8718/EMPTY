// debug_stub.cpp - Minimal stub implementations for debug functions
// used by AM3XVS shared source (usb_io.cpp) but not needed for EMPTY.

#include "StdAfx.h"
#include <stdio.h>
#include <stdarg.h>

// Stub for DbgPrint - outputs to OutputDebugString for debugging
VOID _cdecl DbgPrint(const CHAR *lpFmt, ...)
{
    char szBuf[2048];
    va_list args;
    va_start(args, lpFmt);
    _vsnprintf(szBuf, sizeof(szBuf) - 1, lpFmt, args);
    szBuf[sizeof(szBuf) - 1] = 0;
    va_end(args);

    OutputDebugStringA(szBuf);
    OutputDebugStringA("\n");
}

// Stub for SaveLineToFile - not used in EMPTY
unsigned __int64 SaveLineToFile(HWND hDlg, char *szFileName,
                                char *pData, void *debug_format)
{
    return 0;
}

// Stub for SaveLineToHtml - not used in EMPTY
BOOL SaveLineToHtml(HWND hDlg, char *szFileName,
                    char *pData, void *debug_format)
{
    return FALSE;
}

// Stub for SetMaxTestFileSize
void SetMaxTestFileSize(unsigned int size, unsigned int a, unsigned int b)
{
}

// Stub for AddFileNameIndex
void AddFileNameIndex(char *szFileName)
{
}

// Stub for WaitThreadExit - used by usb_io.cpp in CloseUsbMutex
void WaitThreadExit(void)
{
}
