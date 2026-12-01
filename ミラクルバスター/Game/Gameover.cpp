#include "stdafx.h"
#include "Gameover.h"
#include"Title.h"

Gameover::Gameover()
{
	spriterender.Init("Assets/Sprite/Gameover.DDS", 1920.0f, 1080.0f);
}
Gameover::~Gameover()
{

}
void Gameover :: Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "Title");
		DeleteGO(this);
	}
}
void Gameover::Render(RenderContext& rc)
{
	spriterender.Draw(rc);
}