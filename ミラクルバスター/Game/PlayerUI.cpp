#include "stdafx.h"
#include "PlayerUI.h"
#include"Player.h"

PlayerUI::PlayerUI()
{
	m_player = FindGO<Player>("player");
	m_spriteRender.Init("Assets/Sprite/hp_back.DDS",1024,128);
	m_spriteRender2.Init("Assets/Sprite/hp_bar.DDS",1024,128);

	m_spriteRender.SetScale(Vector3(0.5f, 0.5f, 0.5f));
	m_spriteRender.SetPosition(Vector3(-900.0f, -440.0f, 0.0f));
	m_spriteRender.SetPivot(Vector2(0.0f, 0.5f));

	m_spriteRender2.SetScale(Vector3(0.5f, 0.5f, 0.5f));
	m_spriteRender2.SetPosition(Vector3(-900.0f, -440.0f, 0.0f));
	m_spriteRender2.SetPivot(Vector2(0.0f, 0.5f));

	m_spriteRender.Update();
	m_spriteRender2.Update();
}


PlayerUI::~PlayerUI()
{

}


void PlayerUI::Update()
{
	if (m_player == nullptr)return;

	int maxHp = m_player->GetMaxHp();
	int nowHp = m_player->GetHp();
	float ratio = static_cast<float>(nowHp) / static_cast<float>(maxHp);
	if (ratio < 0.0f)ratio *= 0.0f;

	//横の大きさだけHPの割合にする(0.5は背景と同じ大きさ)
	Vector3 scale = { 0.5f * ratio,0.5f,0.5f };
	m_spriteRender2.SetScale(scale);
	m_spriteRender2.Update();

}


void PlayerUI::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
	m_spriteRender2.Draw(rc);
}