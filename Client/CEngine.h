#pragma once

class CTexture;

class CEngine
{
	SINGLE(CEngine);

private:		
	HWND		m_hMainWnd;
	HDC			m_hDC;
	POINT		m_ptResolution;
	HPEN		m_arrPen[(UINT)PEN_TYPE::END];

	CTexture*	m_pMemTex;
	bool		m_bVision;


public:
	HWND GetMainWnd() { return m_hMainWnd; }
	HDC GetMainDC() { return m_hDC; }
	HPEN GetPen(PEN_TYPE _type) { return m_arrPen[(UINT)_type]; }
	POINT GetResolution() { return m_ptResolution; }

	void ChangeWindowSize(UINT _iWidth, UINT _iHeight);

public:
	void init(HWND _hwnd, UINT _iWidth, UINT _iHeight);
	void progress();
	void SetVision(bool _State) { m_bVision = _State; }
	bool GetVision() { return m_bVision; }


private:
	void tick();	// °»½Å
	void render();	// ·»´õ¸µ
	void CreatePenBrush();
};

