#pragma once

class CChildView;
// CColorPage 對話方塊

class CColorPage : public CMFCPropertyPage
{
	DECLARE_DYNAMIC(CColorPage)

public:
	CColorPage();   // 標準建構函式
	virtual ~CColorPage();
	virtual BOOL OnInitDialog();
	virtual BOOL OnApply();

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PROPPAGE_MEDIUM_COLOR };
#endif

	CChildView* myParentView;
	COLORREF page_bgColor;
	COLORREF page_foreColor;
	BOOL page_showBg = false;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()
public:
	CMFCColorButton btn_foreColor;
	CMFCColorButton btn_bgColor;
	CButton checkShowBg;
	afx_msg void OnBnClickedMfccolorbuttonBgcolor();
	afx_msg void OnBnClickedMfccolorbuttonForecolor();
	afx_msg void OnBnClickedCheckshowbg();
};
