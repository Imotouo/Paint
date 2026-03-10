
// ChildView.cpp: CChildView 類別的實作

#include "pch.h"
#include "framework.h"
#include "Paint.h"
#include "ChildView.h"
#include "CColorPage.h"
#include "CBorderPage.h"
#include "CFontPage.h"
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

int cnt = 0;
static MenuColorTable mct[] =
{
	{L"ID_SETBLACK",32779,RGB(0,0,0),true},
	{L"ID_SETRED",32780,RGB(255,0,0),false},
	{L"ID_SETBLUE",32781,RGB(0,0,255),false}
};

static MenuLineTable mlt[] =
{
	{L"ID_SETSOLID",32783,L"———————",PS_SOLID,true},
	{L"ID_SETDASHLONG",32784,L"——  ——  ——  ——",PS_DASH,false},
	{L"ID_SETDASHSHORT",32785,L"‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐",PS_DOT,false}
};

// CChildView

CChildView::CChildView()
{
}

CChildView::~CChildView()
{
}


BEGIN_MESSAGE_MAP(CChildView, CWnd)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_COMMAND(ID_SETCOLOR, &CChildView::OnSetPenColor)
	ON_COMMAND(ID_SETSIZE, &CChildView::OnSetPenSize)
	ON_WM_RBUTTONDOWN()
	ON_COMMAND_RANGE(ID_SETBLACK, ID_SETBLUE, &CChildView::OnSetMenuColor)
	ON_COMMAND_RANGE(ID_SETSOLID, ID_SETDASHSHORT, &CChildView::OnSetMenuLine)
	ON_COMMAND_RANGE(ID_BUTTONPICKTOOL, ID_BUTTONELLIPSETOOL, &CChildView::OnSetToolBar)
	ON_UPDATE_COMMAND_UI_RANGE(ID_BUTTONPICKTOOL, ID_BUTTONELLIPSETOOL, &CChildView::OnUpdateToolBarUI)
	ON_WM_MEASUREITEM()
	ON_WM_DRAWITEM()
	ON_COMMAND(ID_PROPERTY, &CChildView::OnProperty)
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_SETCURSOR()

	ON_COMMAND(ID_BUTTONZOOMIN, &CChildView::OnButtonzoomin)
	ON_COMMAND(ID_BUTTONZOOMOUT, &CChildView::OnButtonzoomout)
	ON_COMMAND(ID_BUTTONNEWFILE, &CChildView::OnButtonnewfile)
	ON_COMMAND(ID_BUTTONOPENFILE, &CChildView::OnButtonopenfile)
	ON_COMMAND(ID_BUTTONSAVEFILE, &CChildView::OnButtonsavefile)
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_COMMAND(ID_TEXT, &CChildView::OnMenuText)
	ON_COMMAND(ID_TRIANGLE, &CChildView::OnMenuTriangle)
	ON_COMMAND(ID_ELLIPSE, &CChildView::OnMenuEllipse)
	ON_COMMAND(ID_MENUNEWFILE, &CChildView::OnButtonnewfile)
	ON_COMMAND(ID_MENUOPENFILE, &CChildView::OnButtonopenfile)
	ON_COMMAND(ID_MENUSAVEFILE, &CChildView::OnButtonsavefile)
END_MESSAGE_MAP()


// CChildView 訊息處理常式

BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs) 
{
	if (!CWnd::PreCreateWindow(cs))
		return FALSE;

	cs.dwExStyle |= WS_EX_CLIENTEDGE;
	cs.style &= ~WS_BORDER;
	cs.style |= (WS_HSCROLL | WS_VSCROLL);
	cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS, 
		::LoadCursor(nullptr, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_WINDOW+1), nullptr);

	menu.LoadMenu(IDR_MENU1);

	return TRUE;
}

BOOL CChildView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CChildView::ApplyZoomSettings(CDC* pDC)
{
	CRect rect;
	GetClientRect(&rect);
	pDC->SetMapMode(MM_ANISOTROPIC);
	pDC->SetWindowExt((int)rect.Width(), (int)rect.Height());
	pDC->SetViewportExt((int)(rect.Width() * zoomScale), (int)(rect.Height() * zoomScale));

	int offsetX = (rect.Width() / 2) - (int)((rect.Width() / 2) * zoomScale);
	int offsetY = (rect.Height() / 2) - (int)((rect.Height() / 2) * zoomScale);
	int scrollX = GetScrollPos(SB_HORZ);
	int scrollY = GetScrollPos(SB_VERT);

	pDC->SetViewportOrg(offsetX - scrollX, offsetY - scrollY);
}

void CChildView::OnPaint() 
{
	CPaintDC dc(this); // 繪製的裝置內容
	// TODO: 在此加入您的訊息處理常式程式碼
	CRect rect;
	GetClientRect(&rect);
	//畫面閃爍(雙緩衝)
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rect.Width(), rect.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&bmp);
	memDC.FillSolidRect(&rect, RGB(168, 168, 168));
	ApplyZoomSettings(&dc);
	memDC.SetMapMode(dc.GetMapMode());
	memDC.SetWindowExt(dc.GetWindowExt());
	memDC.SetViewportExt(dc.GetViewportExt());
	memDC.SetViewportOrg(dc.GetViewportOrg());
	memDC.FillSolidRect(&rect, RGB(255, 255, 255));

	for (auto& obj : myObjects)
	{
		obj->Draw(memDC);
		if (obj == currObj)
		{
			obj->DrawHit(memDC);
		}
	}

	if (!currTool && leftBtnIsDown)//rubber band
	{
		CPen pen(PS_DASH, 1, RGB(0, 0, 0));
		CPen* oldPen = memDC.SelectObject(&pen);
		CBrush* pOldBrush = (CBrush*)memDC.SelectStockObject(NULL_BRUSH);
		memDC.Rectangle(CRect(currPoint, deltaPoint));
		memDC.SelectObject(oldPen);
		Invalidate(FALSE);
	}

	memDC.SetMapMode(MM_TEXT);
	memDC.SetViewportOrg(0, 0);
	dc.SetMapMode(MM_TEXT);
	dc.SetViewportOrg(0, 0);

	dc.BitBlt(0, 0, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOldBmp);
	// 不要呼叫描繪訊息的 CScrollView::OnPaint()
}

//---------------------------------------------------------------------------------滑鼠區
void CChildView::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
}

void CChildView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	CClientDC dc(this);
	ApplyZoomSettings(&dc);

	CPoint logicalPt = point;
	dc.DPtoLP(&logicalPt);

	currPoint = logicalPt;
	hflag = false;//hit obj flag
	leftBtnIsDown = true;
	leftBtnIsDragging = true;
	reSizeFlag = false;

	for (int i = myObjects.size() - 1; i >= 0; --i)
	{
		if (myObjects[i]->HitTest(currPoint) == 1 && !dynamic_cast<CToolPan*>(currTool))//拖移畫面時物件不能被選中
		{
			currObj = myObjects[i];
			hflag = true;
			objSelected = true;
			currHit = 1;
			OutputDebugString(L"dsa");

			if (dynamic_cast<CToolCrop*>(currTool))
			{
				CGraphicObj* temp = myObjects[i]; 
				myObjects.erase(myObjects.begin() + i);
				delete temp;

				objSelected = false;
				currTool = nullptr;
				currObj = nullptr;
				hflag = false;
			}
			break;
		}
	}
	if (objSelected && currObj)
	{
		currHit = currObj->HitTest(currPoint);
		if (currHit == 2)//拖曳選取範圍
		{
			hflag = true;
		}
		else if (currHit >= 3)//縮放
		{
			reSizeFlag = true;
			hflag = true;
		}
		
	}

	if (!hflag)//沒命中物件(要生成物件)
	{
		if (!objSelected && currTool) currTool->OnButtonDown(nFlags, currPoint, myObjects, default_bgColor, default_foreColor,default_lineColor,default_lineType, default_showBg, default_fontType, default_fontStyle);//生成物件傳入
		objSelected = false;
		currObj = nullptr;
		currHit = 0;
	}
	Invalidate(FALSE);
	CWnd::OnLButtonDown(nFlags, point);
}


void CChildView::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	leftBtnIsDragging = false;
	leftBtnIsDown = false;
	isContextView = false;
	if (currTool)
	{
		currTool->OnButtonUp(nFlags, point, myObjects);
	}
	Invalidate(FALSE);
	CWnd::OnLButtonUp(nFlags, point);
}

void CChildView::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	for (int i = myObjects.size() - 1; i >= 0; --i)
	{
		if (myObjects[i]->HitTest(point))
		{
			currObj = nullptr;
			currObj = myObjects[i];
			isContextView = true;
			Invalidate(FALSE);
			break;
		}
	}

	ClientToScreen(&point);
	contextmenu = menu.GetSubMenu(0);
	contextmenu->ModifyMenu(ID_SETBLACK, MF_BYCOMMAND | MF_OWNERDRAW, ID_SETBLACK);
	contextmenu->ModifyMenu(ID_SETRED, MF_BYCOMMAND | MF_OWNERDRAW, ID_SETRED);
	contextmenu->ModifyMenu(ID_SETBLUE, MF_BYCOMMAND | MF_OWNERDRAW, ID_SETBLUE);
	contextmenu->ModifyMenu(ID_SETSOLID, MF_BYCOMMAND | MF_OWNERDRAW, ID_SETSOLID);
	contextmenu->ModifyMenu(ID_SETDASHLONG, MF_BYCOMMAND | MF_OWNERDRAW, ID_SETDASHLONG);
	contextmenu->ModifyMenu(ID_SETDASHSHORT, MF_BYCOMMAND | MF_OWNERDRAW, ID_SETDASHSHORT);
	contextmenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON , point.x, point.y, this);//顯示快顯選單
	CWnd::OnRButtonDown(nFlags, point);
}

void CChildView::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	CClientDC dc(this);
	ApplyZoomSettings(&dc);
	dc.DPtoLP(&point);

	deltaPoint = point;
	int dx = currPoint.x - deltaPoint.x;
	int dy = currPoint.y - deltaPoint.y;
	if (currObj && leftBtnIsDragging)
	{
		if (reSizeFlag)
		{
			currObj->ReSize(currHit, dx, dy);
		}
		else
		{
			currObj->RePos(dx, dy);
		}
		currPoint = point;
		Invalidate(FALSE);
	}

	if (dynamic_cast<CToolPan*>(currTool) && leftBtnIsDragging)
	{
		int currPosX = GetScrollPos(SB_HORZ);
		int currPosY = GetScrollPos(SB_VERT);
		currPosX = currPosX + dx;
		currPosY = currPosY + dy;

		SetScrollPos(SB_HORZ, currPosX);
		SetScrollPos(SB_VERT, currPosY);
		currPoint = point;
		Invalidate(FALSE);
	}

	CWnd::OnMouseMove(nFlags, point);
}

BOOL CChildView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	CPoint point;
	GetCursorPos(&point);
	ScreenToClient(&point);

	CClientDC dc(this);
	ApplyZoomSettings(&dc);
	dc.DPtoLP(&point);

	if (currObj && !isContextView)//有物件被選取
	{
		int ch = currObj->HitTest(point);//存檔有BUG
		SetCursor(AfxGetApp()->LoadStandardCursor(currObj->GetCursor(ch)));
		return true;
	}
	
	for (int i = myObjects.size() -1 ; i >= 0; --i)//小手
	{
		int ch = myObjects[i]->HitTest(point);
		if (ch == CGraphicObj::HIT_BODY)
		{
			SetCursor(AfxGetApp()->LoadStandardCursor(IDC_HAND));
			return true;
		}
	}

	if (currTool)//正在選取工具
	{
		SetCursor(AfxGetApp()->LoadStandardCursor(currTool->GetCursor()));
		return true;
	}
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

//---------------------------------------------------------------------------------滑鼠區END

//---------------------------------------------------------------------------------按鍵區

void CChildView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	if (objSelected && currObj)
	{
		auto it = std::find(myObjects.begin(), myObjects.end(), currObj);
		switch (nChar)
		{
		case VK_DELETE:
			if (it != myObjects.end())
			{
				CGraphicObj* temp = *it;
				myObjects.erase(it);
				delete temp;
				objSelected = false;
				currObj = nullptr;
				Invalidate(FALSE);
			}
			break;
		case VK_LEFT:
			currObj->RePos(1, 0);
			Invalidate(FALSE);
			break;
		case VK_RIGHT:
			currObj->RePos(-1, 0);
			Invalidate(FALSE);
			break;
		case VK_UP:
			currObj->RePos(0, 1);
			Invalidate(FALSE);
			break;
		case VK_DOWN:
			currObj->RePos(0, -1);
			Invalidate(FALSE);
			break;
		default:
			break;
		}
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

//---------------------------------------------------------------------------------按鍵區END
void CChildView::OnSetPenColor() 
{
	CColorDialog colorView;
	if (colorView.DoModal() == IDOK)
	{
		penColor = colorView.GetColor();
		bgColor = colorView.GetColor();
		default_bgColor = colorView.GetColor();
		if (currObj)
		{
			currObj->SetGraphicProperties(colorView.GetColor());
			currObj = nullptr;
		}
	}
	Invalidate(FALSE);
}

void CChildView::OnSetPenSize()
{
	
}
//---------------------------------------------------------------------------------工具欄
void CChildView::OnButtonzoomin()
{
	// TODO: 在此加入您的命令處理常式程式碼
	CRect rect;
	GetClientRect(&rect);
	delete currTool;
	currTool = new CToolZoomIn;
	zoomScale = (std::min)(zoomScale + 0.1f, 2.0f);
	int currPosX = GetScrollPos(SB_HORZ);
	int currPosY = GetScrollPos(SB_VERT);
	//SetScrollPos(SB_HORZ, currPosX + rect.Width() * zoomScale);
	//SetScrollPos(SB_VERT, currPosY + rect.Height() * zoomScale);
	UpdateScrollBars();
	Invalidate(FALSE);
}


void CChildView::OnButtonzoomout()
{
	// TODO: 在此加入您的命令處理常式程式碼
	delete currTool;
	currTool = new CToolZoomOut;
	zoomScale = (std::max)(zoomScale - 0.1f,0.5f);
	UpdateScrollBars();
	Invalidate(FALSE);
}


void CChildView::OnButtonnewfile()
{
	// TODO: 在此加入您的命令處理常式程式碼
	for (auto& obj : myObjects)
	{
		delete obj;
	}
	ResetValue();
	myObjects.clear();
	Invalidate();
}

void CChildView::ResetValue()
{
	default_bgColor = RGB(0, 0, 0);
	default_foreColor = RGB(0, 0, 0);
	default_lineColor = RGB(0, 0, 0);
	default_showBg = false;
	default_lineType = 0;
	default_fontType = _T("Comic Sans MS");
	default_fontStyle = 0;
}

void CChildView::OnButtonopenfile()
{
	// TODO: 在此加入您的命令處理常式程式碼
	CFileDialog dlg(TRUE, _T("mypaint"), NULL, OFN_FILEMUSTEXIST, _T("小畫家 (*.mypaint)|*.mypaint||"));
	if (dlg.DoModal() == IDOK)
	{
		for (auto& obj : myObjects)
		{
			delete obj;
		}
		myObjects.clear();

		CFile file(dlg.GetPathName(), CFile::modeRead);
		CArchive ar(&file, CArchive::load);
		CGraphicObj* newObj = nullptr;
		int cnt, objType;
		ar >> cnt;
		for (int i = 0; i < cnt; ++i)
		{
			ar >> objType;
			if (objType == 0)
			{
				newObj = new CTextObj();
			}
			else if (objType == 1)
			{
				newObj = new CTriangleObj();
			}
			else if (objType == 2)
			{
				newObj = new CCircleObj();
			}
			newObj->Serialize(ar);
			myObjects.push_back(newObj);
		}
		ResetValue();
		Invalidate(FALSE);
	}
}


void CChildView::OnButtonsavefile()
{
	// TODO: 在此加入您的命令處理常式程式碼
	CFileDialog dlg(FALSE, _T("mypaint"), NULL, OFN_OVERWRITEPROMPT, _T("小畫家 (*.mypaint)|*.mypaint||"));
	if (dlg.DoModal() == IDOK)
	{
		CFile file(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite);
		CArchive ar(&file, CArchive::store);

		int cnt = (int)myObjects.size();
		ar << cnt;
		for (CGraphicObj* obj : myObjects)
		{
			ar << obj->objType;
			obj->Serialize(ar);
		}
		ar.Close();
		file.Close();
		AfxMessageBox(_T("存檔成功"));
	}
}
//---------------------------------------------------------------------------------工具欄END
void CChildView::OnSetMenuColor(UINT id)//點擊顏色選單
{
	// TODO: 在此加入您的命令處理常式程式碼
	for (auto& item : mct)
	{
		if (item.menuItemID == id)
		{
			if (currObj)
			{
				currObj->SetForeColor(item.menuItemColor);
			}
			else
			{
				default_foreColor = item.menuItemColor;
			}
			//currObj = nullptr;
			break;
		}
	}
	Invalidate(FALSE);
}

void CChildView::OnSetMenuLine(UINT id)//點擊線條選單
{
	// TODO: 在此加入您的命令處理常式程式碼
	for (auto& item : mlt)
	{
		if (item.menuItemID == id)
		{
			if (currObj)
			{
				currObj->SetLineType(item.lineType);
			}
			else
			{
				default_lineType = item.lineType;
			}
			//currObj = nullptr;
			break;
		}
	}
	Invalidate(FALSE);
}

void CChildView::OnSetToolBar(UINT id)//工具列
{
	switch (id)
	{
	case ID_BUTTONPICKTOOL:
		currObj = nullptr;
		objSelected = false;
		delete currTool;
		currTool = nullptr;
		break;
	case ID_BUTTONPANTOOL:
		delete currTool;
		currTool = new CToolPan();
		break;
	case ID_BUTTONCROPTOOL:
		delete currTool;
		currTool = new CToolCrop();
		break;
	case ID_BUTTONTEXTTOOL:
		delete currTool;
		currTool = new CToolText();
		break;
	case ID_BUTTONTRINANGLETOOL:
		delete currTool;
		currTool = new CToolTriangle();
		break;
	case ID_BUTTONELLIPSETOOL:
		delete currTool;
		currTool = new CToolCircle();
		break;
	default:
		break;
	}
	Invalidate(FALSE);
}

void CChildView::OnUpdateToolBarUI(CCmdUI* toolUI)
{
	BOOL check = FALSE;

	switch (toolUI->m_nID)
	{
	case ID_BUTTONPICKTOOL:
		if (currTool == nullptr) check = TRUE;
		break;
	case ID_BUTTONPANTOOL:
		if (dynamic_cast<CToolPan*>(currTool)) check = TRUE;
		break;
	case ID_BUTTONCROPTOOL:
		if (dynamic_cast<CToolCrop*>(currTool)) check = TRUE;
		break;
	case ID_BUTTONTEXTTOOL:
		if (dynamic_cast<CToolText*>(currTool)) check = TRUE;
		break;
	case ID_BUTTONTRINANGLETOOL:
		if (dynamic_cast<CToolTriangle*>(currTool)) check = TRUE;
		break;
	case ID_BUTTONELLIPSETOOL:
		if (dynamic_cast<CToolCircle*>(currTool)) check = TRUE;
		break;
	}

	toolUI->SetCheck(check);
}

void CChildView::OnProperty()
{
	// TODO: 在此加入您的命令處理常式程式碼
	//OnSetPenColor();

	CPropertySheet sheet(_T("Properties Setting"));
	COLORREF preBgColor;
	COLORREF preLineColor;
	COLORREF preForeColor;
	CString preFontType;
	BOOL preShowBg;
	int preLineType;
	int preFontStyle;

	colorPage.myParentView = this;

	if (currObj)//把物件屬性傳給屬性選單，沒物件傳當前預設屬性(顯示屬性頁面)
	{
		//Page Color
		preBgColor = currObj->GetColor();
		preForeColor = currObj->GetForeColor();
		preShowBg = currObj->GetShowBg();
		colorPage.page_bgColor = currObj->GetColor();
		colorPage.page_foreColor = currObj->GetForeColor();
		colorPage.page_showBg = currObj->GetShowBg();
		//Page Border
		preLineColor = currObj->GetLineColor();
		preLineType = currObj->GetLineType();
		borderPage.page_lineColor = currObj->GetLineColor();
		borderPage.page_lineType = currObj->GetLineType();
		//Page Font
		preFontType = currObj->GetFontType();
		preFontStyle = currObj->GetFontStyle();
		fontPage.page_fontType = currObj->GetFontType();
		fontPage.page_fontStyle = currObj->GetFontStyle();
	}
	else
	{
		//Page Color
		preBgColor = default_bgColor;
		preForeColor = default_foreColor;
		preShowBg = default_showBg;
		colorPage.page_bgColor = default_bgColor;
		colorPage.page_foreColor = default_foreColor;
		colorPage.page_showBg = default_showBg;
		//Page Border
		preLineColor = default_lineColor;
		preLineType = default_lineType;
		borderPage.page_lineColor = default_lineColor;
		borderPage.page_lineType = default_lineType;
		//Page Font
		preFontType = default_fontType;
		preFontStyle = default_fontStyle;
		fontPage.page_fontType = default_fontType;
		fontPage.page_fontStyle = default_fontStyle;
	}


	sheet.AddPage(&colorPage);
	if (!currObj)//判斷物件類別開啟屬性頁
	{
		sheet.AddPage(&borderPage);
		sheet.AddPage(&fontPage);
	}
	else if (dynamic_cast<CTextObj*>(currObj))
	{
		sheet.AddPage(&fontPage);
	}
	else if (dynamic_cast<CShapeObj*>(currObj))
	{
		sheet.AddPage(&borderPage);
	}

	int nRes = sheet.DoModal();//更改物件屬性


	if (nRes == IDOK)
	{
		OnChangeProperties();
	}
	else if (nRes == IDCANCEL)
	{
		if(currObj) currObj->SetGraphicProperties(preBgColor, preForeColor, preShowBg, preLineColor, preLineType, preFontType);
		else
		{
			default_bgColor = preBgColor;
			default_foreColor = preForeColor;
			default_showBg = preShowBg;

			default_lineColor = preLineColor;

			default_fontType = preFontType;
			default_fontStyle = preFontStyle;
		}
		Invalidate(FALSE);
	}
}

void CChildView::OnChangeProperties()
{
	bgColor = colorPage.btn_bgColor.GetColor();
	foreColor = colorPage.btn_foreColor.GetColor();
	lineColor = borderPage.btn_lineColor.GetColor();
	lineType = borderPage.page_lineType;
	fontType = fontPage.page_fontType;
	fontStyle = fontPage.page_fontStyle;
	if (currObj)
	{
		currObj->SetGraphicProperties(bgColor, foreColor, colorPage.page_showBg, lineColor, lineType, fontType, fontStyle);
	}
	else //更改預設
	{
		default_bgColor = colorPage.btn_bgColor.GetColor();
		default_foreColor = colorPage.btn_foreColor.GetColor();
		default_showBg = colorPage.page_showBg;
		
		default_lineColor = borderPage.btn_lineColor.GetColor();
		default_lineType = borderPage.page_lineType;

		default_fontType = fontPage.page_fontType;;
		default_fontStyle = fontPage.page_fontStyle;
	}
	Invalidate(FALSE);
}

void CChildView::OnMeasureItem(int ID, LPMEASUREITEMSTRUCT lpmis)
{
	if (lpmis->CtlType == ODT_MENU) 
	{
		lpmis->itemHeight = 20;
		lpmis->itemWidth = 65;
	}
}

void CChildView::OnDrawItem(int ID, LPDRAWITEMSTRUCT lpmis)
{
	if (lpmis->CtlType == ODT_MENU)
	{
		CDC cdc;
		CRect rc = lpmis->rcItem;
		rc.left += 20;
		rc.top += 2;
		rc.bottom -= 2;
		cdc.Attach(lpmis->hDC);
		for (auto& itemColor : mct)//遍歷顏色表
		{
			if(itemColor.menuItemID == lpmis->itemID)
			{
				BOOL isSelected = FALSE;
				if (currObj)
				{
					isSelected = (itemColor.menuItemColor == currObj->GetForeColor());
				}
				else
				{
					isSelected = (itemColor.menuItemColor == default_foreColor);
				}
				if (isSelected)
				{
					cdc.TextOutW(rc.left - 15, rc.top, L"✔");
				}
				cdc.FillSolidRect(rc, itemColor.menuItemColor);
				break;
			}
		}
		for (auto& itemLine : mlt)
		{
			if (itemLine.menuItemID == lpmis->itemID)
			{
				BOOL isSelected = FALSE;
				if (currObj)
				{
					isSelected = (itemLine.lineType == currObj->GetLineType());
				}
				else
				{
					isSelected = (itemLine.lineType == default_lineType);
				}
				if (isSelected)
				{
					cdc.TextOutW(rc.left - 15, rc.top, L"✔");
				}
				cdc.TextOutW(rc.left, rc.top, itemLine.viewFont);
				break;
			}
		}
		cdc.Detach();
	}
}
//---------------------------------------------------------------------------------縮放
void CChildView::UpdateScrollBars()
{
	CRect rect;
	GetClientRect(&rect);

	int totalWidth = (int)(rect.Width() * zoomScale);
	int totalHeight = (int)(rect.Height() * zoomScale);

	SCROLLINFO si;
	si.cbSize = sizeof(si);
	si.fMask = SIF_RANGE | SIF_PAGE;
	si.nMin = (zoomScale > 1)? -(totalWidth/5 * zoomScale) : 0;

	si.nMax = totalWidth;//設定水平
	si.nPage = rect.Width();
	SetScrollInfo(SB_HORZ, &si, TRUE);
	si.nMin = (zoomScale > 1)? -(totalHeight/5 * zoomScale) : 0;
	si.nMax = totalHeight;//設定垂直
	si.nPage = rect.Height();
	SetScrollInfo(SB_VERT, &si, TRUE);
}


void CChildView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	int currPos = GetScrollPos(SB_HORZ);
	int minPos, maxPos;
	GetScrollRange(SB_HORZ, &minPos, &maxPos);

	switch (nSBCode)
	{
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION:
		currPos = nPos;
	default:
		break;
	}

	if (currPos > maxPos) currPos = maxPos;
	if (currPos < minPos) currPos = minPos;

	SetScrollPos(SB_HORZ, currPos);
	Invalidate(FALSE);
	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CChildView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	int currPos = GetScrollPos(SB_VERT);
	int minPos, maxPos;
	GetScrollRange(SB_VERT, &minPos, &maxPos);

	switch (nSBCode)
	{
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION:
		currPos = nPos;
	default:
		break;
	}

	if (currPos > maxPos) currPos = maxPos;
	if (currPos < minPos) currPos = minPos;

	SetScrollPos(SB_VERT, currPos);
	Invalidate(FALSE);
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

BOOL CChildView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	if (nFlags & MK_CONTROL)
	{
		if (zDelta < 0)
		{
			zoomScale = (std::max)(zoomScale - 0.1f, 0.5f);
		}
		else if (zDelta > 0)
		{
			zoomScale = (std::min)(zoomScale + 0.1f, 2.0f);
		}
		Invalidate(FALSE);
		UpdateScrollBars();
	}
	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}

//---------------------------------------------------------------------------------Menu Item
void CChildView::OnMenuText()
{
	// TODO: 在此加入您的命令處理常式程式碼
	delete currTool;
	currTool = new CToolText();
}


void CChildView::OnMenuTriangle()
{
	// TODO: 在此加入您的命令處理常式程式碼
	delete currTool;
	currTool = new CToolTriangle();
}


void CChildView::OnMenuEllipse()
{
	// TODO: 在此加入您的命令處理常式程式碼
	delete currTool;
	currTool = new CToolCircle();
}
