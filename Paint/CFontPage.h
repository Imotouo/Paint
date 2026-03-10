#pragma once


// CFontPage 對話方塊

class CFontPage : public CMFCPropertyPage
{
	DECLARE_DYNAMIC(CFontPage)

public:
	CFontPage();   // 標準建構函式
	virtual ~CFontPage();
	virtual BOOL OnInitDialog();

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PROPPAGE_MEDIUM_FONT };
#endif

	CString page_fontType;
	int page_fontStyle = 0;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeCombofonttype();
	CMFCFontComboBox fontTypeBox;
	afx_msg void OnBnClickedCheckbold();
	afx_msg void OnBnClickedCheckitalic();
	afx_msg void OnBnClickedCheckunderline();
	CButton checkBold;
	CButton checkItalic;
	CButton checkUnderline;
};
