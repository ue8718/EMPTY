// EMPTYDlg.cpp : implementation file
// Template: Connection + Device Info only
//

#include "StdAfx.h"
#include "EMPTY.h"
#include "EMPTYDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CEMPTYApp theApp;

// Global USB handles (declared in EMPTY.cpp)
extern HANDLE m_hUSB;
extern HANDLE m_hDbgIn;
extern HANDLE m_hDbgOut;

/////////////////////////////////////////////////////////////////////////////
// CEMPTYDlg dialog

CEMPTYDlg::CEMPTYDlg(CWnd* pParent /*=NULL*/)
    : CDialog(CEMPTYDlg::IDD, pParent)
    , m_bConnected(FALSE)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    memset(&m_sysInfo, 0, sizeof(m_sysInfo));
    m_brLedGreen.CreateSolidBrush(RGB(0, 200, 0));
    m_brLedRed.CreateSolidBrush(RGB(220, 0, 0));
}

void CEMPTYDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CEMPTYDlg, CDialog)
    //{{AFX_MSG_MAP(CEMPTYDlg)
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_CTLCOLOR()
    ON_WM_DESTROY()
    ON_BN_CLICKED(IDC_BTN_CONNECT, OnBtnConnect)
    ON_BN_CLICKED(IDC_BTN_DISCONNECT, OnBtnDisconnect)
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
BOOL CEMPTYDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);
    SetWindowText(theApp.titleName);

    // VID/PID from am3xtest.ini
    char szBuf[16];
    sprintf(szBuf, "%04X", theApp.gVid);
    SetDlgItemText(IDC_EDIT_VID, szBuf);
    sprintf(szBuf, "%04X", theApp.gPid);
    SetDlgItemText(IDC_EDIT_PID, szBuf);

    UpdateConnectionStatus();
    DrawLed();  // Initial LED state (red = disconnected)
    UpdateStatusBar("Ready.");

    return TRUE;
}

void CEMPTYDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialog::OnPaint();
        DrawLed();
    }
}

HCURSOR CEMPTYDlg::OnQueryDragIcon()
{
    return (HCURSOR)m_hIcon;
}

/////////////////////////////////////////////////////////////////////////////
// Device Connection (uses global handles from EMPTY.cpp)

BOOL CEMPTYDlg::ConnectDevice()
{
    if (m_bConnected)
        return TRUE;

    UpdateStatusBar("Connecting to device...");

    // Read VID/PID from edit fields
    char szVid[16], szPid[16];
    GetDlgItemText(IDC_EDIT_VID, szVid, sizeof(szVid));
    GetDlgItemText(IDC_EDIT_PID, szPid, sizeof(szPid));
    WORD vid = (WORD)strtoul(szVid, NULL, 16);
    WORD pid = (WORD)strtoul(szPid, NULL, 16);

    // Open USB (global handles)
    open_usb(&m_hUSB, &m_hDbgIn, &m_hDbgOut, vid, pid,
             theApp.gInterfaceName, 0);

    if (m_hUSB == NULL && m_hDbgIn == NULL)
    {
        // Retry with INI VID/PID
        if (vid != theApp.gVid || pid != theApp.gPid)
        {
            open_usb(&m_hUSB, &m_hDbgIn, &m_hDbgOut,
                     theApp.gVid, theApp.gPid,
                     theApp.gInterfaceName, 0);
        }
    }

    if (m_hUSB != NULL || m_hDbgIn != NULL)
    {
        m_bConnected = TRUE;

        // Read system info
        HANDLE f_in  = m_hDbgIn  ? m_hDbgIn  : m_hUSB;
        HANDLE f_out = m_hDbgOut ? m_hDbgOut : m_hUSB;

        read_cmd_data(f_in, f_out, (char*)&m_sysInfo,
                      sizeof(stSystemInfo), SCSI_RDTC_SYS_INFO, 0, FALSE);

        UpdateDeviceInfo();
        UpdateConnectionStatus();

        char szMsg[256];
        unsigned short curVid = 0, curPid = 0;
        GetCurrentID(&curVid, &curPid);
        sprintf(szMsg, "Connected! VID=%04X PID=%04X", curVid, curPid);
        UpdateStatusBar(szMsg);

        return TRUE;
    }
    else
    {
        m_bConnected = FALSE;
        UpdateConnectionStatus();
        UpdateStatusBar("Connection failed. Check device is plugged in.");
        MessageBox("Cannot find device.\nPlease check USB connection and VID/PID settings.",
                   "Connection Failed", MB_OK | MB_ICONWARNING);
        return FALSE;
    }
}

void CEMPTYDlg::DisconnectDevice()
{
    if (m_hUSB || m_hDbgIn || m_hDbgOut)
    {
        close_usb(m_hUSB, m_hDbgIn, m_hDbgOut);
        m_hUSB = NULL;
        m_hDbgIn = NULL;
        m_hDbgOut = NULL;
    }

    m_bConnected = FALSE;
    memset(&m_sysInfo, 0, sizeof(m_sysInfo));

    UpdateConnectionStatus();
    UpdateDeviceInfo();
    UpdateStatusBar("Disconnected.");
}

void CEMPTYDlg::UpdateDeviceInfo()
{
    if (m_bConnected)
    {
        SetDlgItemText(IDC_STATIC_VENDOR_VAL, (char*)m_sysInfo.venderName);
        SetDlgItemText(IDC_STATIC_MODEL_VAL, (char*)m_sysInfo.modelName);
        SetDlgItemText(IDC_STATIC_FW_VAL, (char*)m_sysInfo.sysVersion);
        SetDlgItemText(IDC_STATIC_SN_VAL, (char*)m_sysInfo.serialNumber);

        char szBuf[32];
        sprintf(szBuf, "%d", m_sysInfo.asic);
        SetDlgItemText(IDC_STATIC_ASIC_VAL, szBuf);
        sprintf(szBuf, "%d", m_sysInfo.mbVer);
        SetDlgItemText(IDC_STATIC_MBVER_VAL, szBuf);
    }
    else
    {
        SetDlgItemText(IDC_STATIC_VENDOR_VAL, "---");
        SetDlgItemText(IDC_STATIC_MODEL_VAL, "---");
        SetDlgItemText(IDC_STATIC_FW_VAL, "---");
        SetDlgItemText(IDC_STATIC_SN_VAL, "---");
        SetDlgItemText(IDC_STATIC_ASIC_VAL, "---");
        SetDlgItemText(IDC_STATIC_MBVER_VAL, "---");
    }
}

void CEMPTYDlg::UpdateConnectionStatus()
{
    DrawLed();

    if (m_bConnected)
    {
        SetDlgItemText(IDC_STATIC_CONN_STATUS, "Connected");
        GetDlgItem(IDC_BTN_CONNECT)->EnableWindow(FALSE);
        GetDlgItem(IDC_BTN_DISCONNECT)->EnableWindow(TRUE);
    }
    else
    {
        SetDlgItemText(IDC_STATIC_CONN_STATUS, "Disconnected");
        GetDlgItem(IDC_BTN_CONNECT)->EnableWindow(TRUE);
        GetDlgItem(IDC_BTN_DISCONNECT)->EnableWindow(FALSE);
    }
}

void CEMPTYDlg::UpdateStatusBar(const char* szMsg)
{
    SetDlgItemText(IDC_STATIC_STATUSBAR, szMsg);
}

/////////////////////////////////////////////////////////////////////////////
// LED Indicator

void CEMPTYDlg::DrawLed()
{
    CWnd* pLed = GetDlgItem(IDC_LED_STATUS);
    if (!pLed || !pLed->GetSafeHwnd()) return;

    CRect rc;
    pLed->GetClientRect(&rc);

    CClientDC dc(pLed);

    // First fill entire rect with dialog background color to clear old artifacts
    COLORREF clrBg = GetSysColor(COLOR_BTNFACE);
    dc.FillSolidRect(&rc, clrBg);

    // Draw filled circle LED
    COLORREF clrFill = m_bConnected ? RGB(0, 200, 0) : RGB(220, 0, 0);
    COLORREF clrDark = m_bConnected ? RGB(0, 140, 0) : RGB(160, 0, 0);

    CBrush brFill(clrFill);
    CPen penBorder(PS_SOLID, 1, clrDark);
    CPen* pOldPen = dc.SelectObject(&penBorder);
    CBrush* pOldBrush = dc.SelectObject(&brFill);
    dc.Ellipse(&rc);
    dc.SelectObject(pOldBrush);
    dc.SelectObject(pOldPen);
}

HBRUSH CEMPTYDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

    if (pWnd->GetDlgCtrlID() == IDC_LED_STATUS)
    {
        // Use dialog background so LTEXT doesn't paint its own color
        pDC->SetBkColor(GetSysColor(COLOR_BTNFACE));
        return (HBRUSH)GetSysColorBrush(COLOR_BTNFACE);
    }

    return hbr;
}

/////////////////////////////////////////////////////////////////////////////
// Button Handlers

void CEMPTYDlg::OnBtnConnect()
{
    ConnectDevice();
}

void CEMPTYDlg::OnBtnDisconnect()
{
    DisconnectDevice();
}

void CEMPTYDlg::OnDestroy()
{
    DisconnectDevice();
    CDialog::OnDestroy();
}
