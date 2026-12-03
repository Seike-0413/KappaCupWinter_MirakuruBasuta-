#include "stdafx.h"
#include "Game.h"
#include"Player.h"
#include"Stage.h"
#include"GameCamera.h"
#include"Enemy1.h"
#include"Enemy2.h"
#include"Enemy3.h"
#include"Crosshair.h"
#include"PlayerUI.h"
#include"Gameover.h"
#include"Gameclear.h"
#include"Bullet.h"
#include"Title.h"
#include"Magic.h"

#include <random>
#include <algorithm>

static std::mt19937 s_rng(std::random_device{}());   // 乱数の元
static const int MAX_ALIVE = 4;
static const float SPAWN_INTERVAL = 0.3f;

Game::Game()
{
	m_bg = NewGO<Stage>(0, "stage");
	m_player = NewGO<Player>(0, "player");
	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");
	
	m_spawnList = { 0,0,1,0,2,1,0,0,1,2 };
	std::shuffle(m_spawnList.begin(), m_spawnList.end(), s_rng);
	m_spawnTimer = SPAWN_INTERVAL;

	m_crosshair = NewGO<Crosshair>(0, "crosshair");
	m_playerui = NewGO<PlayerUI>(0, "playerui");

	Vector3 position;
	position.x = 700.0f;
	position.y = 500.0f;
	position.z = 0.0f;

	m_timer.SetPosition(position);
	m_timer.SetScale(2.0f);
	m_timer.SetColor(Vector4(1.0f, 0.0f, 0.0f, 1.0f));

	static bool s_bgmLoaded = false;
	if (!s_bgmLoaded)
	{
		g_soundEngine->ResistWaveFileBank(0, "Assets/sound/audiostock_259752.wav");
		s_bgmLoaded = true;
	}

	m_bgm = NewGO<SoundSource>(0);
	m_bgm->Init(0);
	m_bgm->SetVolume(0.3f);
	m_bgm->Play(true);

	EffectEngine::GetInstance()->ResistEffect(1, u"Assets/effect/Flame.efk");
	EffectEngine::GetInstance()->ResistEffect(2, u"Assets/effect/Fireball.efk");

}

Game::~Game()
{
	DeleteGO(m_bg);
	DeleteGO(m_player);
	DeleteGO(m_gamecamera);
	/*DeleteGO(m_enemies[0]);
	DeleteGO(m_enemies[1]);
	DeleteGO(m_enemies[2]);*/
	std::vector<Enemy*>enemies = Enemy::GetEnemies();
	for (Enemy* enemy : enemies)
	{
		DeleteGO(enemy);
	}

	DeleteGO(m_crosshair);
	DeleteGO(m_playerui);
	std::vector<Bullet*>bullets = Bullet::GetBullets();
	for (Bullet* bullet : bullets)
	{
		DeleteGO(bullet);
	}
	QueryGOs<EffectEmitter>("explosion", [](EffectEmitter* effect) -> bool
		{
			effect->Stop();	//再生を止めてから
			DeleteGO(effect);
			return true;
		});
	std::vector<Magic*> magics = Magic::GetMagics();
	for (Magic* magic : magics)
	{
		magic->End();
	}
	DeleteGO(m_bgm);
}

void Game::Update()
{
	m_remainTime -= g_gameTime->GetFrameDeltaTime();
	//if (m_remainTime < 0.0f)m_remainTime = 0.0f;
	wchar_t text[16];
	swprintf_s(text, L"%d", static_cast<int>(ceilf(m_remainTime)));
	m_timer.SetText(text);
	if (gameTime >= m_remainTime)
	{
		NewGO<Gameclear>(0, "gameclear");
		DeleteGO(this);
		return;
	}

	if (m_player->m_hp <= 0)
	{
		NewGO<Gameover>(0, "gameover");
		DeleteGO(this);
		return;
	}

	if (g_pad[0]->IsTrigger(enButtonX))
	{
		NewGO<Title>(0, "title");
		DeleteGO(this);
	}

	// 時間によって、マップにいる敵の数の上限を変える
	m_elapsedTime += g_gameTime->GetFrameDeltaTime();
	int maxAlive = 10;
	if (m_elapsedTime >= 60.0f)
	{
		maxAlive = 40;
	}
	else if (m_elapsedTime >= 30.0f)
	{
		maxAlive = 20;
	}

	// 上限より少なければ、少しずつ補充する
	m_spawnTimer += g_gameTime->GetFrameDeltaTime();
	if (m_spawnTimer >= SPAWN_INTERVAL && CountAliveEnemies() < maxAlive)
	{
		// どの敵を出すか（Enemy1:5、Enemy2:3、Enemy3:2 の割合）
		static std::discrete_distribution<int> typeDist({ 5, 3, 2 });
		SpawnEnemy(typeDist(s_rng));
		m_spawnTimer = 0.0f;
	}
	g_renderingEngine->DisableRaytracing();
	m_modelRender.Update();
}

int Game::CountAliveEnemies()
{
	int count = 0;
	for (Enemy* enemy : Enemy::GetEnemies())
	{
		if (!enemy->IsDead())
		{
			count++;
		}
	}
	return count;
}

void Game::SpawnEnemy(int type)
{
	// ステージの範囲（自分のステージの広さに合わせて変える）
	const float STAGE_MIN_X = -1500.0f;
	const float STAGE_MAX_X = 1500.0f;
	const float STAGE_MIN_Z = -1500.0f;
	const float STAGE_MAX_Z = 1500.0f;

	// プレイヤーからの距離（この間のどこかに出る）
	const float MIN_DIST = 700.0f;
	const float MAX_DIST = 1200.0f;

	Vector3 playerPos = m_player->GetPosition();
	std::uniform_real_distribution<float> angleDist(0.0f, 6.2831853f);   // 向き（0〜360度）
	std::uniform_real_distribution<float> distDist(MIN_DIST, MAX_DIST);  // 距離

	Vector3 pos;
	pos.y = 0.0f;
	// ステージの範囲に入る場所が見つかるまで、最大10回やり直す
	for (int i = 0; i < 10; i++)
	{
		float angle = angleDist(s_rng);
		float dist = distDist(s_rng);
		pos.x = playerPos.x + cosf(angle) * dist;
		pos.z = playerPos.z + sinf(angle) * dist;

		if (pos.x >= STAGE_MIN_X && pos.x <= STAGE_MAX_X
			&& pos.z >= STAGE_MIN_Z && pos.z <= STAGE_MAX_Z)
		{
			break;
		}
	}
	// 10回やっても入らなかったときは、範囲の中に押し込む
	// 範囲の外に出ていたら、範囲の中に押し戻す
	if (pos.x < STAGE_MIN_X) pos.x = STAGE_MIN_X;
	if (pos.x > STAGE_MAX_X) pos.x = STAGE_MAX_X;
	if (pos.z < STAGE_MIN_Z) pos.z = STAGE_MIN_Z;
	if (pos.z > STAGE_MAX_Z) pos.z = STAGE_MAX_Z;

	Enemy* enemy = nullptr;
	/*switch (type)
	{
	case 0: enemy = NewGO<Enemy1>(0, "enemy1"); break;
	case 1: enemy = NewGO<Enemy2>(0, "enemy2"); break;
	case 2: enemy = NewGO<Enemy3>(0, "enemy3"); break;
	}
	if (enemy != nullptr)
	{
		enemy->SetPosition(pos);
	}*/
}
void Game::Render(RenderContext& rc)
{
	m_timer.Draw(rc);
	//m_modelRender.Draw(rc);
}