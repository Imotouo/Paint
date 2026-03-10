#pragma once


// CBorderPage 對話方塊

class CBorderPage : public CMFCPropertyPage
{
	DECLARE_DYNAMIC(CBorderPage)

public:
	CBorderPage();   // 標準建構函式 CWnd* pParent = nullptr
	virtual ~CBorderPage();
	virtual BOOL OnInitDialog();

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PROPPAGE_MEDIUM_BORDER };
#endif

	//CChildView* myParentView;
	COLORREF page_lineColor;
	int page_lineType;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnBnClickedMfccolorbuttonLinecolor();
	CMFCColorButton btn_lineColor;
	CComboBox lineTypeBox;
};
