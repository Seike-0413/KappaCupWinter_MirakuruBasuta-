#include "stdafx.h"
#include "Crosshair.h"

bool Crosshair::Start()
{
	//画像のパス、幅、高さ
	m_spriteRender.Init("Assets/Sprite/crosshair.dds",64,64);
	//画面の真ん中
	m_spriteRender.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	m_spriteRender.Update();

	return true;
}

void Crosshair::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}