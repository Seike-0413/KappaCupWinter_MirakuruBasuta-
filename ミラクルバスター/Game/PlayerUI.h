#pragma once
#include"Player.h"

class Player;

class PlayerUI:public IGameObject
{
public:
	PlayerUI();
	~PlayerUI();

	void Update();
	void Render(RenderContext& rc);

private:
	Player* m_player;
	SpriteRender m_spriteRender;
	SpriteRender m_spriteRender2;
};

