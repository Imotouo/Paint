
// ChildView.h: CChildView 類別的介面
//
#include <vector> 
#include <utility> 
#include "CColorPage.h"
#include "CBorderPage.h"
#include "CFontPage.h"

#pragma once

struct MenuColorTable
{
	CString menuItemName;
	UINT menuItemID;
	COLORREF menuItemColor;
	bool checked;
};

struct MenuLineTable
{
	CString menuItemName;
	UINT menuItemID;
	CString viewFont;
	int lineType;
	bool checked;
};

//基底類別GraphicObj
class CGraphicObj
{
public:
	int objType = 0;
	virtual ~CGraphicObj() {};
	virtual void Draw(CDC& dc) = 0;
	virtual void DrawHit(CDC& dc) = 0;
	virtual int HitTest(CPoint point) = 0;
	virtual void ReSize(int hitRect, int dx, int dy){}
	virtual void Serialize(CArchive& ar){}

	enum {
		HIT_NONE = 0,
		HIT_BODY = 1,
		HIT_SELECT = 2,
		HIT_TOPLEFT = 3,
		HIT_BOTLEFT = 4,
		HIT_BOTRIGHT = 5,
		HIT_TOPRIGHT = 6
	};

	void SetGraphicProperties(COLORREF color = RGB(0,0,0), COLORREF fColor = RGB(0, 0, 0), BOOL show = false, COLORREF lColor = RGB(0, 0, 0), int lineType = 0, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD)
	{
		objColor = color;
		foreColor = fColor;
		showBg = show;
		lineColor = lColor;
		objLineType = lineType;
		fontType = fType;
		fontStyle = fStyle;
	}

	void SetGraphicPoint(CPoint point)
	{
		objPoint = point;
	}

	void SetLineType(int type)
	{
		objLineType = type;
	}

	void SetForeColor(COLORREF color)
	{
		foreColor = color;
	}

	void RePos(int dx, int dy)
	{
		objPoint.x -= dx;
		objPoint.y -= dy;
	}

	COLORREF GetColor()
	{
		return objColor;
	}

	COLORREF GetForeColor()
	{
		return foreColor;
	}

	COLORREF GetLineColor()
	{
		return lineColor;
	}

	BOOL GetShowBg()
	{
		return showBg;
	}

	int GetLineType()
	{
		return objLineType;
	}

	int GetFontStyle()
	{
		return fontStyle;
	}

	int GetObjType()
	{
		return objType;
	}

	CString GetFontType()
	{
		return fontType;
	}

	LPCTSTR GetCursor(int currhit)
	{
		switch (currhit)
		{
		case HIT_SELECT:
		case HIT_BODY:
			return IDC_SIZEALL;
		case HIT_TOPLEFT:
		case HIT_BOTRIGHT:
			return IDC_SIZENWSE;
		case HIT_BOTLEFT:
		case HIT_TOPRIGHT:
			return IDC_SIZENESW;
		default:
			return IDC_ARROW;
		}
	}

protected:
	COLORREF foreColor = RGB(0, 0, 0);
	COLORREF objColor = RGB(0, 0, 0);//背景色
	COLORREF lineColor = RGB(0, 0, 0);
	CPoint objPoint;
	int objLineType = PS_SOLID;
	int trackerSize = 5;
	BOOL showBg;
	CString fontType = _T("Comic Sans MS");
	int fontStyle = FW_BOLD;
};

class CTextObj : public CGraphicObj
{
public:
	CTextObj(CPoint point, int size, CString font, bool show, COLORREF color, COLORREF fColor, CString fType, int fStyle)
	{
		objType = 0;
		objPoint = point;
		txt_Point = point;
		txt_Size = size;
		txt_Font = font;
		foreColor = fColor;
		objColor = color;
		showBg = show;
		fontType = fType;
		fontStyle = fStyle;
		UpdateSelectRect();
	}

	CTextObj() {
		objType = 0;
	}

	void Serialize(CArchive& ar) override
	{
		if (ar.IsStoring())
		{
			ar << objPoint << txt_Point<< txt_Size << txt_Font;
			ar << foreColor << objColor << showBg;
			ar << fontType << fontStyle;
		}
		else
		{
			ar >> objPoint >> txt_Point >> txt_Size >> txt_Font;
			ar >> foreColor >> objColor >> showBg;
			ar >> fontType >> fontStyle;
			UpdateSelectRect();
		}
	}

	void UpdateSelectRect()//更新選取框位置
	{
		selectRect[0] = CPoint(objPoint.x - content_Size.cx / 2, objPoint.y - content_Size.cy / 2);
		selectRect[1] = CPoint(objPoint.x - content_Size.cx / 2, objPoint.y + content_Size.cy - content_Size.cy / 2);
		selectRect[2] = CPoint(objPoint.x + content_Size.cx - content_Size.cx / 2, objPoint.y + content_Size.cy - content_Size.cy / 2);
		selectRect[3] = CPoint(objPoint.x + content_Size.cx - content_Size.cx / 2, objPoint.y - content_Size.cy / 2);
	}

	void Draw(CDC& dc) override
	{
		CFont font;
		font.CreateFont(
			txt_Size,
			0,
			0, 0,
			(fontStyle & 1)? FW_BOLD : FW_NORMAL,//粗體
			(fontStyle & 2) ? TRUE : FALSE,// 斜體 
			(fontStyle & 4) ? TRUE : FALSE, // 下劃線
			FALSE, // 刪除線
			ANSI_CHARSET,
			OUT_DEFAULT_PRECIS,
			CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,
			DEFAULT_PITCH | FF_SWISS,
			fontType     // 字體名稱
		);
		CFont* oldFont = dc.SelectObject(&font);
		dc.SetTextColor(foreColor);//填充色
		if (showBg)
		{
			dc.SetBkMode(OPAQUE);
			dc.SetBkColor(objColor);//背景色
		}
		else
		{
			dc.SetBkMode(TRANSPARENT);
		}
		content_Size = dc.GetTextExtent(L"MFC Assignment");//以後改成內容文字方塊
		dc.TextOutW(objPoint.x - content_Size.cx / 2, objPoint.y - content_Size.cy / 2, L"MFC Assignment");
		dc.SelectObject(oldFont);
	}

	void DrawHit(CDC& dc) override//生成跟移動不在中間把content_Size.cx&y / 2都刪掉
	{
		CPen pen(PS_DOT, 0, RGB(0, 0, 0));
		CPen* oldPen = dc.SelectObject(&pen);
		CBrush* oldBrush = (CBrush*)dc.SelectStockObject(NULL_BRUSH); 
		UpdateSelectRect();
		dc.Polygon(selectRect, 4);
		dc.SelectObject(oldPen);
		dc.SelectObject(oldBrush);
		for (int i = 0; i < 4; i++)
		{
			dc.Rectangle(selectRect[i].x - trackerSize, selectRect[i].y - trackerSize, selectRect[i].x + trackerSize, selectRect[i].y + trackerSize);
		}
	}

	int HitTest(CPoint pt) override//生成跟移動不在中間把content_Size.cx&y / 2都刪掉
	{
		for (int i = 0; i < 4; i++)//3:左上 4:左下 5:右下 6:右上
		{
			CRect handleRect({ selectRect[i].x - trackerSize, selectRect[i].y - trackerSize, selectRect[i].x + trackerSize, selectRect[i].y + trackerSize });
			if (handleRect.PtInRect(pt))
			{
				return i + 3;
			}
		}
		if (pt.x > objPoint.x - content_Size.cx / 2 && pt.x < objPoint.x + content_Size.cx - content_Size.cx / 2 && pt.y > objPoint.y - content_Size.cy / 2 && pt.y < objPoint.y + content_Size.cy - content_Size.cy / 2) {
			return 1;
		}
		return 0;
	}

	void ReSize(int hitRect, int dx, int dy) override
	{
		switch (hitRect)
		{
		case 3:
			txt_Size += dx/2;
			txt_Size += dy/2;
			break;
		case 4:
			txt_Size += dx/2;
			txt_Size -= dy/2;
			break;
		case 5:
			txt_Size -= dx/2;
			txt_Size -= dy/2;
			break;
		case 6:
			txt_Size -= dx/2;
			txt_Size += dy/2;
			break;
		default:
			return;
		}
		UpdateSelectRect();
	}

private:
	CPoint txt_Point;
	int txt_Size;
	CString txt_Font;
	CSize content_Size;
	CPoint selectRect[4];
};

class CShapeObj : public CGraphicObj
{
protected:
};

class CTriangleObj : public CShapeObj
{
public:
	CTriangleObj(CPoint point,int base,int height, COLORREF color = RGB(0,0,0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineTpye = PS_SOLID, bool show = false)
	{
		objType = 1;
		objPoint = point;
		t_Point = point;
		t_Base = base;
		t_Height = height;
		foreColor = fColor;
		objColor = color;
		showBg = show;
		lineColor = lColor;
		objLineType = lineTpye;
		UpdateSelectRect();
	}

	CTriangleObj()
	{
		objType = 1;
	}

	void Serialize(CArchive& ar) override
	{
		if (ar.IsStoring())
		{
			ar << objPoint << t_Point << t_Base << t_Height;
			ar << foreColor << objColor << showBg;
			ar << lineColor << objLineType;
		}
		else
		{
			ar >> objPoint >> t_Point >> t_Base >> t_Height;
			ar >> foreColor >> objColor >> showBg;
			ar >> lineColor >> objLineType;
			UpdateSelectRect();
		}
	}

	void UpdateSelectRect()//更新選取框位置
	{
		selectRect[0] = CPoint(objPoint.x - t_Base / 2, objPoint.y - t_Height / 2);
		selectRect[1] = CPoint(objPoint.x - t_Base / 2, objPoint.y + t_Height / 2);
		selectRect[2] = CPoint(objPoint.x + t_Base / 2, objPoint.y + t_Height / 2);
		selectRect[3] = CPoint(objPoint.x + t_Base / 2, objPoint.y - t_Height / 2);
	}

	void Draw(CDC& dc) override 
	{
		CPen pen(objLineType, 0, lineColor);
		CPen* oldPen = dc.SelectObject(&pen);
		UpdateSelectRect();
		if (showBg)
		{
			CBrush brush(objColor);
			CBrush* oldBrush = dc.SelectObject(&brush);
			dc.Polygon(selectRect, 4);
			dc.SelectObject(oldBrush);
		}
		CBrush foreBrush(foreColor);
		CBrush* oldForeBrush = dc.SelectObject(&foreBrush);
		CPoint p[] = {	CPoint(objPoint.x,objPoint.y - t_Height/2),
						CPoint(objPoint.x - t_Base/2, objPoint.y + t_Height/2) ,
						CPoint(objPoint.x + t_Base/2, objPoint.y + t_Height/2)};
		dc.Polygon(p, 3);
		dc.SelectObject(oldPen);
		dc.SelectObject(oldForeBrush);
	}

	void DrawHit(CDC& dc) override
	{

		CPen pen(PS_DOT, 0, RGB(0, 0, 0));
		CPen* oldPen = dc.SelectObject(&pen);
		CBrush* oldBrush = (CBrush*)dc.SelectStockObject(NULL_BRUSH);
		UpdateSelectRect();
		dc.Polygon(selectRect, 4);
		dc.SelectObject(oldPen);
		dc.SelectObject(oldBrush);
		for (int i = 0; i < 4; i++)
		{
			dc.Rectangle(selectRect[i].x - trackerSize, selectRect[i].y - trackerSize, selectRect[i].x + trackerSize, selectRect[i].y + trackerSize);
		}
	}

	int HitTest(CPoint pt) override//0:命中物件外部(含選取範圍) 1:命中物件內部 2:命中物件選取範圍內
	{
		CPoint A (objPoint.x, objPoint.y - t_Height / 2);//上
		CPoint B (objPoint.x - t_Base / 2, objPoint.y + t_Height / 2);//左
		CPoint C (objPoint.x + t_Base / 2, objPoint.y + t_Height / 2);//右
		float leftLine = ((A.y - B.y) * pt.x) + (B.x - A.x) * pt.y + A.x * B.y - B.x * A.y;
		float rightLine = ((A.y - C.y) * pt.x) + (C.x - A.x) * pt.y + A.x * C.y - C.x * A.y;

		for (int i = 0; i < 4; i++)//3:左上 4:左下 5:右下 6:右上
		{
			CRect handleRect({ selectRect[i].x - trackerSize, selectRect[i].y - trackerSize, selectRect[i].x + trackerSize, selectRect[i].y + trackerSize });
			if (handleRect.PtInRect(pt))
			{
				return i + 3;
			}
		}
		if (pt.x > objPoint.x - t_Base / 2 && pt.x < objPoint.x + t_Base / 2 && pt.y > objPoint.y - t_Height / 2 && pt.y < objPoint.y + t_Height / 2)//選取框
		{
			if (leftLine < pt.x && rightLine > pt.x && B.y > pt.y)//最內部物件
			{
				return 1;
			}
			return 2;
		}
		else
		{
			return 0;
		}
	}

	void ReSize(int hitRect, int dx, int dy) override
	{
		switch (hitRect)
		{
		case 3:
			t_Base += dx*2;
			t_Height += dy*2;
			break;
		case 4:
			t_Base += dx*2;
			t_Height -= dy*2;
			break;
		case 5:
			t_Base -= dx*2;
			t_Height -= dy*2;
			break;
		case 6:
			t_Base -= dx*2;
			t_Height += dy*2;
			break;
		default:
			return;
		}
		if (t_Base < 20) t_Base = 20;
		if (t_Height < 20) t_Height = 20;
		UpdateSelectRect();
	}

private:
	CPoint selectRect[4];
	CPoint t_Point;
	int t_Base;
	int t_Height;
};

class CCircleObj : public CShapeObj
{
public:
	CCircleObj(CPoint point, int radius, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineTpye = PS_SOLID, bool show = false)
	{
		objType = 2;
		objPoint = point;
		c_Point = point;
		c_RadiusX = radius;
		c_RadiusY = radius;
		foreColor = fColor;
		objColor = color;
		showBg = show;
		lineColor = lColor;
		objLineType = lineTpye;
		UpdateSelectRect();
	}

	CCircleObj() 
	{
		objType = 2;
	}

	void Serialize(CArchive& ar) override
	{
		if (ar.IsStoring())
		{
			ar << objPoint << c_Point << c_RadiusX << c_RadiusY;
			ar << foreColor << objColor << showBg;
			ar << lineColor << objLineType;
		}
		else
		{
			ar >> objPoint >> c_Point >> c_RadiusX >> c_RadiusY;
			ar >> foreColor >> objColor >> showBg;
			ar >> lineColor >> objLineType;
			UpdateSelectRect();
		}
	}

	void UpdateSelectRect()//更新選取框位置
	{
		selectRect[0] = CPoint(objPoint.x - c_RadiusX, objPoint.y - c_RadiusY);
		selectRect[1] = CPoint(objPoint.x - c_RadiusX, objPoint.y + c_RadiusY);
		selectRect[2] = CPoint(objPoint.x + c_RadiusX, objPoint.y + c_RadiusY);
		selectRect[3] = CPoint(objPoint.x + c_RadiusX, objPoint.y - c_RadiusY);
	}

	void Draw(CDC& dc) override
	{
		CPen pen(objLineType, 0, lineColor);
		CPen* oldPen = dc.SelectObject(&pen);
		UpdateSelectRect();
		if (showBg) {
			CBrush brush(objColor);
			CBrush* oldBrush = dc.SelectObject(&brush);
			dc.Polygon(selectRect, 4);
			dc.SelectObject(oldBrush);
		}
		CBrush foreBrush(foreColor);
		CBrush* oldForeBrush = dc.SelectObject(&foreBrush);
		dc.SetBkMode(OPAQUE);
		dc.Ellipse(objPoint.x - c_RadiusX, objPoint.y - c_RadiusY, objPoint.x + c_RadiusX, objPoint.y + c_RadiusY);
		dc.SelectObject(oldPen);
		dc.SelectObject(oldForeBrush);
	}

	void DrawHit(CDC& dc) override
	{
		CPen pen(PS_DOT, 0, RGB(0, 0, 0));
		CPen* oldPen = dc.SelectObject(&pen);
		CBrush* oldBrush = (CBrush*)dc.SelectStockObject(NULL_BRUSH);
		UpdateSelectRect();
		dc.Polygon(selectRect, 4);
		dc.SelectObject(oldPen);
		dc.SelectObject(oldBrush);
		for (int i = 0; i < 4; i++)
		{
			dc.Rectangle(selectRect[i].x - trackerSize, selectRect[i].y - trackerSize, selectRect[i].x + trackerSize, selectRect[i].y + trackerSize);
		}
	}

	int HitTest(CPoint pt) override
	{
		for (int i = 0; i < 4; i++) // 3:左上 4:左下 5:右下 6:右上
		{
			CRect handleRect(selectRect[i].x - trackerSize, selectRect[i].y - trackerSize,
				selectRect[i].x + trackerSize, selectRect[i].y + trackerSize);
			if (handleRect.PtInRect(pt))
			{
				return i + 3;
			}
		}

		double dx = pt.x - objPoint.x;
		double dy = pt.y - objPoint.y;
		double Rx2 = (double)c_RadiusX * c_RadiusX;
		double Ry2 = (double)c_RadiusY * c_RadiusY;

		if (pt.x > objPoint.x - c_RadiusX && pt.x < objPoint.x + c_RadiusX &&
			pt.y > objPoint.y - c_RadiusY && pt.y < objPoint.y + c_RadiusY)
		{
			if ((dx * dx * Ry2 + dy * dy * Rx2) <= (Rx2 * Ry2))
			{
				return 1;
			}
			return 2; 
		}

		return 0; 
	}

	void ReSize(int hitRect, int dx, int dy) override
	{
		switch (hitRect)
		{
		case 3:
			c_RadiusX += dx;
			c_RadiusY += dy;
			break;
		case 4:
			c_RadiusX += dx;
			c_RadiusY -= dy;
			break;
		case 5:
			c_RadiusX -= dx;
			c_RadiusY -= dy;
			break;
		case 6:
			c_RadiusX -= dx;
			c_RadiusY += dy;
			break;
		default:
			return;
		}
		if (c_RadiusX < 20) c_RadiusX = 20;
		if (c_RadiusY < 20) c_RadiusY = 20;
		UpdateSelectRect();
	}

private:
	CPoint selectRect[4];
	CPoint c_Point;
	int c_RadiusX;
	int c_RadiusY;
};

class CTools
{
public:
	virtual ~CTools(){}
	virtual void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0,0,0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) = 0;
	virtual void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) = 0;
	virtual LPCTSTR GetCursor() = 0;
};

class CToolPan : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{

	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{

	}

	LPCTSTR GetCursor()
	{
		return IDC_ARROW;
	}
};

class CToolCrop : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{
		
	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{

	}

	LPCTSTR GetCursor()
	{
		return IDC_ARROW;
	}
};

class CToolText : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0),int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{
		obj.push_back(new CTextObj(point, 24, L"Comic Sans MS", showBg, color, fColor, fType, fStyle));
	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{
	}

	LPCTSTR GetCursor()
	{
		return IDC_IBEAM;
	}
};

class CToolTriangle : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{
		obj.push_back(new CTriangleObj(point, 100, 100, color, fColor, lColor, lineType, showBg));
	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{

	}

	LPCTSTR GetCursor()
	{
		return IDC_CROSS;
	}
};

class CToolCircle : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{
		obj.push_back(new CCircleObj(point, 50, color, fColor, lColor, lineType, showBg));
	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{
		
	}

	LPCTSTR GetCursor()
	{
		return IDC_CROSS;
	}
};

class CToolZoomIn : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{

	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{

	}

	LPCTSTR GetCursor()
	{
		return IDC_ARROW;
	}
};

class CToolZoomOut : public CTools
{
	void OnButtonDown(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0), COLORREF fColor = RGB(0, 0, 0), COLORREF lColor = RGB(0, 0, 0), int lineType = PS_SOLID, bool showBg = false, CString fType = _T("Comic Sans MS"), int fStyle = FW_BOLD) override
	{

	}

	void OnButtonUp(UINT flags, CPoint point, std::vector<CGraphicObj*>& obj, COLORREF color = RGB(0, 0, 0)) override
	{

	}

	LPCTSTR GetCursor()
	{
		return IDC_ARROW;
	}
};

// CChildView 視窗

class CChildView : public CWnd
{
// 建構
public:
	CChildView();

// 屬性
public:

// 作業
public:

// 覆寫
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL OnEraseBkgnd(CDC* pDC);

// 程式碼實作
public:
	virtual ~CChildView();
	// 產生的訊息對應函式
	void OnChangeProperties();
protected:
	afx_msg void OnPaint();
	struct Line
	{
		CPoint begin;
		CPoint end;
		COLORREF color;
	};
	struct DrawItem
	{
		CString toolName;
		CString content;
		CPoint point;
		COLORREF color;
	};
	CString myTool = _T("None");
	COLORREF penColor = RGB(0, 0, 0);
	COLORREF bgColor = RGB(0, 0, 0);
	COLORREF foreColor = RGB(0, 0, 0);
	COLORREF lineColor = RGB(0, 0, 0);
	BOOL showBg = false;
	int lineType = 0;
	CString fontType = _T("Comic Sans MS");
	int fontStyle = 0;

	//預設
	COLORREF default_bgColor = RGB(0, 0, 0);
	COLORREF default_foreColor = RGB(0, 0, 0);
	COLORREF default_lineColor = RGB(0, 0, 0);
	BOOL default_showBg = false;
	int default_lineType = 0;
	CString default_fontType = _T("Comic Sans MS");
	int default_fontStyle = 0;
	float zoomScale = 1.0f;
	const float zoomMax = 5.0f;
	const float zoomMin = 0.1f;

	CPoint beginPoint;
	CPoint endPoint;
	std::vector<Line> myLine;
	std::vector<DrawItem> myItem;
	std::vector<CGraphicObj*> myObjects;
	CMenu menu;
	CMenu* contextmenu = nullptr;
	CTools* currTool = nullptr;
	CGraphicObj* currObj = nullptr;
	int currLineType = PS_SOLID;
	CPoint currPoint;
	CPoint deltaPoint;
	//Falg
	bool leftBtnIsDragging = false;
	bool objSelected = false;
	bool reSizeFlag = false;
	bool hflag = false;
	bool leftBtnIsDown = false;
	bool isContextView = false;
	bool isFrist = true;
	int currHit = 0;

	int canvasWidth = 1000;
	int canvasHeight = 500;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void ApplyZoomSettings(CDC* pDC);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSetPenColor();
	afx_msg void OnSetPenSize();
	//owner draw
	afx_msg void OnMeasureItem(int ID, LPMEASUREITEMSTRUCT lpmis);
	afx_msg void OnDrawItem(int ID, LPDRAWITEMSTRUCT lpmis);
	afx_msg void OnSetMenuColor(UINT id);
	afx_msg void OnSetMenuLine(UINT id);
	afx_msg void OnSetToolBar(UINT id);
	afx_msg void OnUpdateToolBarUI(CCmdUI* toolUI);
	//屬性頁
	CColorPage colorPage;
	CBorderPage borderPage;
	CFontPage fontPage;
	afx_msg void OnProperty();

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnButtonzoomin();
	afx_msg void OnButtonzoomout();
	afx_msg void OnButtonnewfile();
	afx_msg void OnButtonopenfile();
	afx_msg void OnButtonsavefile();

	afx_msg void UpdateScrollBars();
	afx_msg void ResetValue();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnMenuText();
	afx_msg void OnMenuTriangle();
	afx_msg void OnMenuEllipse();
};

