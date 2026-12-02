#pragma once

#include "Level3DRender/LevelRender.h"

class Player;
class Stage;
class GameCamera;
class Enemy;
class Crosshair;

class Game : public IGameObject
{
public:
	Game();
	~Game();
	void Update();
	void Render(RenderContext& rc);

	Enemy* m_enemies[4] = {};

private:
	ModelRender m_modelRender;
	Vector3 m_pos;
	Stage*m_bg = nullptr;
	Player* m_player = nullptr;
	GameCamera* m_gamecamera = nullptr;
	Crosshair* m_crosshair = nullptr;
};

