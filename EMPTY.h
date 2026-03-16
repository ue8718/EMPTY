// EMPTY.h : main header file for the EMPTY application
//
#if !defined(AFX_EMPTY_H_INCLUDED_)
#define AFX_EMPTY_H_INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
    #error include 'StdAfx.h' before including this file
#endif

#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CEMPTYApp
// See EMPTY.cpp for the implementation of this class
//

class CEMPTYApp : public CWinApp
{
public:
    CEMPTYApp();

    // Application path (same structure as CAM3XTESTApp)
    char szFilePathName[2048];
    char szIniFileName[2048];
    char titleName[512];
    char gInterfaceName[64];
    char gName[32];

    // USB VID/PID
    WORD gVid;
    WORD gPid;

// Overrides
    //{{AFX_VIRTUAL(CEMPTYApp)
    public:
    virtual BOOL InitInstance();
    //}}AFX_VIRTUAL

// Implementation
    //{{AFX_MSG(CEMPTYApp)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

extern CEMPTYApp theApp;

#endif
