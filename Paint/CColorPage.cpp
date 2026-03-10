// CColorPage.cpp: 實作檔案
//

#include "pch.h"
#include "Paint.h"
#include "CColorPage.h"
#include "ChildView.h"
#include "afxdialogex.h"
#include "resource.h"


// CColorPage 對話方塊

IMPLEMENT_DYNAMIC(CColorPage, CMFCPropertyPage)

CColorPage::CColorPage()
	: CMFCPropertyPage(IDD_PROPPAGE_MEDIUM_COLOR)
{

}

CColorPage::~CColorPage()
{
}

BEGIN_MESSAGE_MAP(CColorPage, CMFCPropertyPage)
	ON_BN_CLICKED(IDC_MFCCOLORBUTTON_BGCOLOR, &CColorPage::OnBnClickedMfccolorbuttonBgcolor)
	ON_BN_CLICKED(IDC_MFCCOLORBUTTON_FORECOLOR, &CColorPage::OnBnClickedMfccolorbuttonForecolor)
	ON_BN_CLICKED(IDC_CHECKSHOWBG, &CColorPage::OnBnClickedCheckshowbg)
END_MESSAGE_MAP()

void CColorPage::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON_FORECOLOR, btn_foreColor);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON_BGCOLOR, btn_bgColor);
	DDX_Control(pDX, IDC_CHECKSHOWBG, checkShowBg);
}

BOOL CColorPage::OnInitDialog()//開啟屬性頁面，設定按鈕顏色
{
	CMFCPropertyPage::OnInitDialog();

	btn_bgColor.SetColor(page_bgColor);
	btn_foreColor.SetColor(page_foreColor);
	checkShowBg.SetCheck(page_showBg ? BST_CHECKED : BST_UNCHECKED);
	UpdateData(FALSE);
	return true;
}

BOOL CColorPage::OnApply()
{
	UpdateData(TRUE);
	if (myParentView != nullptr)
	{
		myParentView->OnChangeProperties();
	}
	return CMFCPropertyPage::OnApply();
}

// CColorPage 訊息處理常式

void CColorPage::OnBnClickedMfccolorbuttonBgcolor()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	SetModified(TRUE);
}


void CColorPage::OnBnClickedMfccolorbuttonForecolor()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	SetModified(TRUE);
}


void CColorPage::OnBnClickedCheckshowbg()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	page_showBg = (checkShowBg.GetCheck() == BST_CHECKED);
	SetModified(TRUE);
}

