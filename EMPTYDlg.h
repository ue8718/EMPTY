// EMPTYDlg.h : header file
// Template: Connection + Device Info only
//
#if !defined(AFX_EMPTYDLG_H_INCLUDED_)
#define AFX_EMPTYDLG_H_INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Resource.h"
#include "usb_io.h"

/////////////////////////////////////////////////////////////////////////////
// CEMPTYDlg dialog

class CEMPTYDlg : public CDialog
{
public:
    CEMPTYDlg(CWnd* pParent = NULL);

    enum { IDD = IDD_EMPTY_DIALOG };

// Device state
    BOOL        m_bConnected;

// System info from device
    stSystemInfo m_sysInfo;

// LED indicator
    CBrush      m_brLedGreen;
    CBrush      m_brLedRed;
    void        DrawLed();

// Operations
    BOOL ConnectDevice();
    void DisconnectDevice();
    void UpdateDeviceInfo();
    void UpdateConnectionStatus();
    void UpdateStatusBar(const char* szMsg);

// Overrides
    //{{AFX_VIRTUAL(CEMPTYDlg)
    protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    //}}AFX_VIRTUAL

// Implementation
protected:
    HICON m_hIcon;

    //{{AFX_MSG(CEMPTYDlg)
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnBtnConnect();
    afx_msg void OnBtnDisconnect();
    afx_msg void OnDestroy();
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};

#endif
