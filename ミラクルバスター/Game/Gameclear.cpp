#include "stdafx.h"
#include "Gameclear.h"
#include"Title.h"

Gameclear::Gameclear()
{
	spriterender.Init("Assets/Sprite/Gameclear.DDS", 1920.0f, 1080.0f);
}

Gameclear::~Gameclear()
{

}

void Gameclear::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0,"title");
		DeleteGO(this);
	}
}

void Gameclear::Render(RenderContext& rc)
{
	spriterender.Draw(rc);
}