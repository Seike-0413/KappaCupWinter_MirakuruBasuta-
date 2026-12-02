#include "stdafx.h"
#include "Game.h"
#include"Player.h"
#include"Stage.h"
#include"GameCamera.h"
#include"Enemy1.h"
#include"Enemy2.h"
#include"Enemy3.h"
#include"Crosshair.h"

Game::Game()
{
	m_bg = NewGO<Stage>(0, "stage");
	m_player = NewGO<Player>(0, "player");
	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");
	m_enemies[0] = NewGO<Enemy1>(0, "enemy1");
	m_enemies[1] = NewGO<Enemy2>(0, "enemy2");
	m_enemies[2] = NewGO<Enemy3>(0, "enemy3");
	m_crosshair = NewGO<Crosshair>(0, "crosshair");
}

Game::~Game()
{
	DeleteGO(m_bg);
	DeleteGO(m_player);
	DeleteGO(m_gamecamera);
	DeleteGO(m_enemies[0]);
	DeleteGO(m_enemies[1]);
	DeleteGO(m_enemies[2]);
	DeleteGO(m_crosshair);
}

void Game::Update()
{
	g_renderingEngine->DisableRaytracing();
	m_modelRender.Update();
}

void Game::Render(RenderContext& rc)
{
	//m_modelRender.Draw(rc);
}