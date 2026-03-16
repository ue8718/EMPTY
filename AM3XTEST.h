// AM3XTEST.h - Compatibility shim for EMPTY project
//
// This header provides the declarations that AM3XVS shared source files
// (usb_io.cpp, file.cpp) expect from AM3XTEST.h, without pulling in
// the full CAM3XTESTApp class or AM3XVS-specific resources.
//

#if !defined(AFX_AM3XTEST_H__EMPTY_COMPAT_)
#define AFX_AM3XTEST_H__EMPTY_COMPAT_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
    #error include 'stdafx.h' before including this file for PCH
#endif

// Type definitions that usb_io.h structs depend on
// (These are also in standard.h, but AM3XTEST.h provides them too)
#ifndef __STANDARD
typedef unsigned long   Uint32;
typedef unsigned int    Uint;
typedef signed long     Sint32;
typedef unsigned short  Uint16;
typedef signed short    Sint16;
typedef unsigned char   Uint8;
typedef signed char     Sint8;
typedef long long       Sint64;
typedef unsigned long long Uint64;
#endif

// Enums used by usb_io.h and related headers
typedef enum _enumPaperSize
{
    ePS_A3 = 0,
    ePS_A4,
    ePS_A5,
    ePS_A6,
    ePS_B4,
    ePS_B5,
    ePS_B6,
    ePS_C4,
    ePS_C5,
    ePS_C6,
    ePS_LETTER,
    ePS_LEGAL,
    ePS_LEGAL13,
    ePS_B5JIS,
    ePS_COM6,
    ePS_COM9,
    ePS_COM10,
    ePS_OFICIOII,
    ePS_EXECUTIVE,
    ePS_STATEMENT,
    ePS_FOLIO,
    ePS_DL,
    ePS_MONARCH,
    ePS_16K,
    ePS_POSTCARD,
    ePS_BUSINESS,
    ePS_JIS_HAGAKI,
    ePS_JIS_OUFUKI,
    ePS_YOUKEI2,
    ePS_YOUKEI4,
    ePS_A4_LEF,
    ePS_B5_LEF,
    ePS_A5_LEF,
    ePS_DLT,
    ePS_LETTER_LEF,
    ePS_POSTCARD_LEF,
    ePS_16K_LEF,
    ePS_8K,
    ePS_UNKNOWN,
    ePAPER_SIZE_NUM
} enumPaperSize;

typedef enum
{
    eFAX_STD = 0,
    eFAX_FINE,
    eFAX_S_FINE,
    eFAX_PHOTO
} enumFaxQuality;

typedef enum
{
    eBrightnessDark = 0,
    eBrightnessNormal,
    eBrightnessDarkLight
} enumFaxBrightness;

// Note: The actual app class is CEMPTYApp (not CAM3XTESTApp).
// usb_io.cpp does not reference CAM3XTESTApp directly, so no shim is needed.

#endif // AFX_AM3XTEST_H__EMPTY_COMPAT_
