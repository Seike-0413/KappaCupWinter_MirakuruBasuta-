#pragma once
#include<vector>
#include "Level3DRender/LevelRender.h"
#include"sound/SoundSource.h"

class Player;
class Stage;
class GameCamera;
class Enemy;
class Crosshair;
class PlayerUI;
class Timer;
class Gameclear;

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
	PlayerUI* m_playerui = nullptr;
	Gameclear* m_gameClear = nullptr;
	SoundSource* m_bgm = nullptr;
	FontRender m_timer;

	float gameTime = 0.0f;
	float m_remainTime = 3000.0f;
	bool m_isClear = false;

	std::vector<int>m_spawnList;
	int m_spawnPointIndex = 0;
	float m_elapsedTime = 0.0f;
	float m_spawnTimer = 0.0f;

	void SpawnEnemy(int type);
	int CountAliveEnemies();

};

