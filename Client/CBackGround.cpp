#include "pch.h"
#include "CBackGround.h"
#include "CTexture.h"
#include "CTimeMgr.h"
#include "CTimeMgr.h"

CBackGround::CBackGround():
    m_fTimer(0.f),
    m_fMaxTime(0.f),
    m_bTimerUse(false),
    m_eAttribute(BACKGROUND_ATTRIBUTE::NONE),
    m_vStartPos(Vec2(0.f, 0.f)),
    m_vEndPos(Vec2(0.f, 0.f)),
    m_fspeed(0.f),
    m_fAccTime(0.f)
{

}

CBackGround::~CBackGround() 
{
}



void CBackGround::tick()
{
    m_fAccTime += DT;

    if (m_bTimerUse)
    {
        m_fTimer += DT;
        if (m_fTimer > m_fMaxTime)
        {
            SetDead();
        }
    }

    switch (m_eAttribute)
    {
    case BACKGROUND_ATTRIBUTE::MOVE_UP:
    {
        SetPos(Vec2(GetPos().x, GetPos().y - 320 * DT));
    }
        break;
    case BACKGROUND_ATTRIBUTE::MOVE_DOWN:
    {
        SetPos(Vec2(GetPos().x, GetPos().y + 320 * DT));
    }
        break;
    case BACKGROUND_ATTRIBUTE::MOVE_LEFT:
    {
        if (GetPos().x <= m_vEndPos.x)
        {
            SetPos(Vec2(m_vEndPos.x, GetPos().y));
        }
        else
        {
            SetPos(Vec2(GetPos().x - m_fspeed * DT, GetPos().y));
        }

       
      
    }
        break;
    case BACKGROUND_ATTRIBUTE::MOVE_RIGHT:
    {
        if (GetPos().x >= m_vEndPos.x)
        {
            SetPos(Vec2(m_vEndPos.x, GetPos().y));
        }
        else
        {
            SetPos(Vec2(GetPos().x + m_fspeed * DT,  GetPos().y));
        }
    }
        break;
    case BACKGROUND_ATTRIBUTE::GRASS_MOVE:
    {
        if (GetPos().x <= m_vEndPos.x)
        {
            //SetPos(Vec2(m_vEndPos.x, GetPos().y));
            SetDead();
        }
        else
        {
            if (m_fAccTime <= 1.f)
                SetPos(Vec2(GetPos().x - m_fspeed * DT, GetPos().y));
            else
                SetPos(Vec2(GetPos().x - m_fspeed * DT, GetPos().y + m_fspeed * DT / 4));
        }
    }
    case BACKGROUND_ATTRIBUTE::NONE:
        break;
    default:
        break;
    }
}

void CBackGround::render(HDC _dc)
{
    if (m_eAttribute == BACKGROUND_ATTRIBUTE::GRASS_MOVE)
    {
        int RenderHeight = 449 - (int)GetPos().y;

        TransparentBlt(_dc, (int)GetPos().x, (int)GetPos().y, m_pTexture->Width(), RenderHeight, m_pTexture->GetDC(),
            0, 0, m_pTexture->Width(), RenderHeight, RGB(255, 0, 255));
    }

    else
    {
        TransparentBlt(_dc, (int)GetPos().x, (int)GetPos().y, m_pTexture->Width(), m_pTexture->Height(), m_pTexture->GetDC(),
            0, 0, m_pTexture->Width(), m_pTexture->Height(), RGB(255, 0, 255));
    }

 
}

 
