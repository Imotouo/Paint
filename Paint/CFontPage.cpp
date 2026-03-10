// CFontPage.cpp: 實作檔案
//

#include "pch.h"
#include "Paint.h"
#include "CFontPage.h"
#include "afxdialogex.h"


// CFontPage 對話方塊

IMPLEMENT_DYNAMIC(CFontPage, CMFCPropertyPage)

CFontPage::CFontPage()
	: CMFCPropertyPage(IDD_PROPPAGE_MEDIUM_FONT)
{

}

CFontPage::~CFontPage()
{
}

void CFontPage::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBOFONTTYPE, fontTypeBox);
	DDX_Control(pDX, IDC_CHECKBOLD, checkBold);
	DDX_Control(pDX, IDC_CHECKITALIC, checkItalic);
	DDX_Control(pDX, IDC_CHECKUNDERLINE, checkUnderline);
}

BOOL CFontPage::OnInitDialog()
{
	CMFCPropertyPage::OnInitDialog();
	fontTypeBox.SelectFont(page_fontType);
	checkBold.SetCheck(page_fontStyle & 1);
	checkItalic.SetCheck(page_fontStyle & 2);
	checkUnderline.SetCheck(page_fontStyle & 4);
	return true;
}

BEGIN_MESSAGE_MAP(CFontPage, CMFCPropertyPage)
	ON_CBN_SELCHANGE(IDC_COMBOFONTTYPE, &CFontPage::OnCbnSelchangeCombofonttype)
	ON_BN_CLICKED(IDC_CHECKBOLD, &CFontPage::OnBnClickedCheckbold)
	ON_BN_CLICKED(IDC_CHECKITALIC, &CFontPage::OnBnClickedCheckitalic)
	ON_BN_CLICKED(IDC_CHECKUNDERLINE, &CFontPage::OnBnClickedCheckunderline)
END_MESSAGE_MAP()


// CFontPage 訊息處理常式


void CFontPage::OnCbnSelchangeCombofonttype()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	page_fontType = fontTypeBox.GetSelFont()->m_strName;
	SetModified(TRUE);
}


void CFontPage::OnBnClickedCheckbold()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	if (checkBold.GetCheck() == BST_CHECKED)
	{
		page_fontStyle += 1;
	}
	else
	{
		page_fontStyle -= 1;
	}
	SetModified(TRUE);
}


void CFontPage::OnBnClickedCheckitalic()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	if (checkItalic.GetCheck() == BST_CHECKED)
	{
		page_fontStyle += 2;
	}
	else
	{
		page_fontStyle -= 2;
	}
	SetModified(TRUE);
}


void CFontPage::OnBnClickedCheckunderline()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	if (checkUnderline.GetCheck() == BST_CHECKED)
	{
		page_fontStyle += 4;
	}
	else
	{
		page_fontStyle -= 4;
	}
	SetModified(TRUE);
}


