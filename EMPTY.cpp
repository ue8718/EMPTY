// EMPTY.cpp : Defines the class behaviors for the application.
//

#include "StdAfx.h"
#include "EMPTY.h"
#include "EMPTYDlg.h"
#include "usb_io.h"
#include "threads.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Global USB handles (same as AM3XTEST.cpp)
HANDLE m_hUSB = NULL;
HANDLE m_hPrint = NULL;
HANDLE m_hDbgIn = NULL;
HANDLE m_hDbgOut = NULL;
BOOL   gGetDeviceHandle = FALSE;
BOOL   g_enable_print = FALSE;
HANDLE gDeviceHandle = INVALID_HANDLE_VALUE;
BOOL   gReadPrinter = FALSE;

/////////////////////////////////////////////////////////////////////////////
// CEMPTYApp

BEGIN_MESSAGE_MAP(CEMPTYApp, CWinApp)
    //{{AFX_MSG_MAP(CEMPTYApp)
    //}}AFX_MSG
    ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
CEMPTYApp::CEMPTYApp()
{
    memset(szFilePathName, 0, sizeof(szFilePathName));
    memset(szIniFileName, 0, sizeof(szIniFileName));
    memset(titleName, 0, sizeof(titleName));
    memset(gInterfaceName, 0, sizeof(gInterfaceName));
    memset(gName, 0, sizeof(gName));
    gVid = 0;
    gPid = 0;
}

/////////////////////////////////////////////////////////////////////////////
CEMPTYApp theApp;

/////////////////////////////////////////////////////////////////////////////
BOOL CEMPTYApp::InitInstance()
{
    // Get exe path (same as AM3XTEST)
    GetModuleFileName(NULL, szFilePathName, sizeof(szFilePathName));
    int i;
    for (i = strlen(szFilePathName) - 4; i > 0; i--)
        if (szFilePathName[i] == '\\')
            break;
    szFilePathName[i + 1] = 0;

    // Use am3xtest.ini (shared with AM3XVS)
    wsprintf(szIniFileName, "%s\\am3xtest.ini", szFilePathName);

    // Initialize threading subsystem and USB mutex
    TSprolog();
    OpenUsbMutex();

    // Read VID/PID from am3xtest.ini
    char szTemp[128];
    GetPrivateProfileString("Basic", "VID", "0638", szTemp, sizeof(szTemp), szIniFileName);
    gVid = (WORD)strtol(szTemp, NULL, 16);
    GetPrivateProfileString("Basic", "PID", "0", szTemp, sizeof(szTemp), szIniFileName);
    gPid = (WORD)strtol(szTemp, NULL, 16);
    GetPrivateProfileString("Basic", "InterfaceName", "Utility", gInterfaceName, sizeof(gInterfaceName), szIniFileName);
    GetPrivateProfileString("Basic", "Model", "SCAN", gName, sizeof(gName), szIniFileName);

    sprintf(titleName, "EMPTY - Template Tool");

    // Create and show main dialog
    CEMPTYDlg dlg;
    m_pMainWnd = &dlg;
    INT_PTR nResponse = dlg.DoModal();

    if (nResponse == -1)
    {
        MessageBox(NULL,
            "Failed to create main dialog.\n"
            "Please check that the application resources are intact.",
            "EMPTY Error", MB_OK | MB_ICONERROR);
    }

    // Cleanup (same as AM3XVS)
    if (m_hUSB)
    {
        close_usb(m_hUSB, m_hDbgIn, m_hDbgOut);
        m_hUSB = NULL;
        m_hDbgIn = NULL;
        m_hDbgOut = NULL;
    }
    CloseDeviceMutex();
    CloseUsbMutex();
    TSepilog();

    return FALSE;
}
