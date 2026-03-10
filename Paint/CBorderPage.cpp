// CBorderPage.cpp: 實作檔案
//

#include "pch.h"
#include "Paint.h"
#include "CBorderPage.h"
#include "afxdialogex.h"


// CBorderPage 對話方塊

IMPLEMENT_DYNAMIC(CBorderPage, CMFCPropertyPage)

CBorderPage::CBorderPage()//CWnd* pParent = nullptr
	: CMFCPropertyPage(IDD_PROPPAGE_MEDIUM_BORDER)//pParent
{

}

CBorderPage::~CBorderPage()
{
}

void CBorderPage::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON_LINECOLOR, btn_lineColor);
	DDX_Control(pDX, IDC_COMBOLINETYPE, lineTypeBox);
}


BOOL CBorderPage::OnInitDialog()//開啟屬性頁面，設定按鈕顏色
{
	CMFCPropertyPage::OnInitDialog();
	btn_lineColor.SetColor(page_lineColor);

	lineTypeBox.InsertString(0, _T("———————"));
	lineTypeBox.InsertString(1, _T("——  ——  ——  ——"));
	lineTypeBox.InsertString(2, _T("‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐"));
	lineTypeBox.SetCurSel(page_lineType);
	return true;
}

BEGIN_MESSAGE_MAP(CBorderPage, CMFCPropertyPage)
	ON_CBN_SELCHANGE(IDC_COMBOLINETYPE, &CBorderPage::OnCbnSelchangeCombo1)
	ON_BN_CLICKED(IDC_MFCCOLORBUTTON_LINECOLOR, &CBorderPage::OnBnClickedMfccolorbuttonLinecolor)
END_MESSAGE_MAP()


// CBorderPage 訊息處理常式


void CBorderPage::OnCbnSelchangeCombo1()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	int index = lineTypeBox.GetCurSel();
	if (index != CB_ERR)
	{
		page_lineType = index;
		SetModified(TRUE);
	}
}


void CBorderPage::OnBnClickedMfccolorbuttonLinecolor()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	SetModified(TRUE);
}
