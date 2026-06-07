#include "pch.h"
#include "CBagList.h"
#include "CKeyMgr.h"
#include "CItem.h"
#include "CResMgr.h"
#include "CStartLevel.h"
#include "CTexture.h"
#include "CItem.h"

CBagList::CBagList()
	: m_lItems{}
{
	m_pArrowTexture = CResMgr::GetInst()->FindTexture(L"Arrow_Magenta");

}

CBagList::~CBagList()
{
	auto iter = m_lItems.begin();

	for (iter; iter != m_lItems.end(); ++iter )
	{
		delete (*iter).first;
	}
}

void CBagList::tick()
{
	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::CHAR_INVENTORY)
	{


		if (IsTap(KEY::DOWN))
		{
			PlusIndex();
		}

		else if (IsTap(KEY::UP))
		{
			MinusIndex();
		}

		else if (IsTap(KEY::C))
		{
			ClickItem(GetIndex());
		}
	}
}

void CBagList::render(HDC _dc)
{

	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::CHAR_INVENTORY)
	{
		vector<Vec2> ArrowVector = GetArrow();

		// 확인하기위한 임시 변수
		int Temp_Index = 0;

		// 아이템 개수를 문자열로 저장하기 위한 변수
		wchar_t ItemCount[4];

		// 모든 아이템 출력
		Vec2 AccStartPos;
		Vec2 AccCountStartPos;

		list<std::pair<CItem*, int>>::iterator iter = m_lItems.begin();

		for (iter; iter != m_lItems.end(); ++iter)
		{
			// 아이템 이름 출력
			wstring ItemName = (*iter).first->GetName();

			// 아이탬 개수 버퍼 초기화
			//memset(ItemCount, L'\0', 4);

			AccStartPos = Vec2(0.f, 0.f);
			AccCountStartPos = Vec2(0.f, 0.f);

			for (int i = 0; i < ItemName.size(); ++i)
			{

				wchar_t character = ItemName[i];
				map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetTextFont();
				const wchar_t* Texture = (Map.find(character))->second;

				tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);

				TransparentBlt(_dc
					, (int)(ArrowVector[Temp_Index].x + AccStartPos.x + 28)
					, (int)(ArrowVector[Temp_Index].y + AccStartPos.y)
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, FontTexture->m_pTexture->GetDC()
					, (int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, RGB(255, 0, 255));

				AccStartPos += Vec2(FontTexture->m_size.x, 0.f);
			}

			// 개수 출력
			//int nnumber = (*iter).second;
			_itow_s((*iter).second, ItemCount, 10);
			for (int i = 0; i < 4; ++i)
			{
				if (ItemCount[i] == L'\0')
					break;

				wchar_t character = ItemCount[i];
				map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetTextFont();
				const wchar_t* Texture = (Map.find(character))->second;

				tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);

				TransparentBlt(_dc
					, (int)(ArrowVector[Temp_Index].x + AccCountStartPos.x + 300)
					, (int)(ArrowVector[Temp_Index].y + AccCountStartPos.y)
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, FontTexture->m_pTexture->GetDC()
					, (int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, RGB(255, 0, 255));

				AccCountStartPos += Vec2(FontTexture->m_size.x, 0.f);
			}

			Temp_Index += 1;
		}

		// 현재 화살표가 가리키고 있는 위치 출력
		CTexture* pArrow = GetArrowTexture();
		if (GetArrow().size() != 0)
		{
			TransparentBlt(_dc, (int)GetArrow()[GetIndex()].x, (int)GetArrow()[GetIndex()].y,
				pArrow->Width(), pArrow->Height(), pArrow->GetDC(), 0, 0, pArrow->Width(), pArrow->Height(), RGB(255, 0, 255));

			// 현재 아이템의 Texture 출력
			int Count = GetIndex();
			auto iter = m_lItems.begin();
			for (int i = 0; i < Count; ++i)
			{
				++iter;
			}

			CTexture* pItemTex = (*iter).first->GetInventoryTexture();
			TransparentBlt(_dc, 20, 284, pItemTex->Width(), pItemTex->Height(), pItemTex->GetDC(), 0, 0, pItemTex->Width(), pItemTex->Height(), RGB(255, 0, 255));

			CTexture* pItemDes = (*iter).first->GetInventoryDesTex();
			TransparentBlt(_dc, 8, 413, pItemDes->Width(), pItemDes->Height(), pItemDes->GetDC(), 0, 0, pItemDes->Width(), pItemDes->Height(), RGB(55, 0, 255));


		}
 



	}


}

void CBagList::AddItem(CItem* _Item, int _Count)
{
	list<std::pair<CItem*, int>>::iterator iter = m_lItems.begin();

	for (iter; iter != m_lItems.end(); iter++)
	{
		if ((*iter).first->GetName() == _Item->GetName())
		{
			(*iter).second += _Count;
			_Item->SetDead();
			break;
		}
	}

	if (iter == m_lItems.end())
	{
		// 아이템 리스트에 아이템을 추가해줌
		m_lItems.push_back(make_pair(_Item, _Count));

		// 화살표의 좌표도 하나 추가해 주어야 함
		vector<Vec2> ArrowVector = GetArrow();

		if (ArrowVector.size() == 0)
			//AddInitialArrow(Vec2(450.f, 60.f));
			AddInitialArrow(Vec2(460.f, 70.f));
		else
		{
			int LastYPos = int(ArrowVector.back().y);
			//AddArrow(Vec2(450.f, LastYPos + 50.f));
			AddArrow(Vec2(460.f, LastYPos + 50.f));
		}
	}
}

void CBagList::ClickItem(int _Index)
{
	list<std::pair<CItem*, int>>::iterator  iter = m_lItems.begin();

	for (int i = 0; i < _Index; ++i)
	{
		iter++;
	}

	iter->first->ItemUse();


}

void CBagList::DeleteItem(int _Index)
{
}


