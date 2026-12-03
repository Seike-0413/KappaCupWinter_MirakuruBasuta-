#include "stdafx.h"
#include "Enemy.h"
#include"Player.h"

std::vector<Enemy*>Enemy::s_enemies;

bool Enemy::Start()
{
	m_modelRender.Init(GetModelFilePath());
	m_modelRender.SetScale({ 1.0f, 1.0f, 1.0f });

	m_player = FindGO<Player>("player");
	if (m_player == nullptr)
	{
		OutputDebugStringA("enemy:player not found\n");
	}
	return true;
}


void Enemy::Update()
{
	if (m_isDead)
	{
		m_deadTimer += g_gameTime->GetFrameDeltaTime();
		if (m_deadTimer >= 1.0f)
		{
			DeleteGO(this);
		}
		return;
	}
	float dt = g_gameTime->GetFrameDeltaTime();
	Move(dt);

	if (m_player != nullptr && !m_player->IsDead())
	{
		//横方向(x,z)の距離
		Vector3 playerPos = m_player->GetPosition();
		float dx = playerPos.x - m_position.x;
		float dz = playerPos.z - m_position.z;
		float distance = sqrtf(dx * dx + dz * dz);

		if (distance < m_attackRange)
		{
			m_attackTimer += dt;
			if (m_attackTimer >= m_attackInterval)
			{
				Attack();
				m_attackTimer = 0.0f;
			}
		}
		else
		{
			m_attackTimer = 0.0f;
		}
	}

	m_modelRender.SetPosition(m_position);
	m_modelRender.Update();
}


void Enemy::Render(RenderContext& rc)
{
	if (m_isDead)
	{
		return;
	}
	m_modelRender.Draw(rc);
}

void Enemy::SetPosition(const Vector3& position)
{
	m_position = position;
}


bool Enemy::Damage(int damage)
{
	m_hp -= damage;
	if (m_hp <= 0)
	{
		m_isDead = true;
		OnDead();
		return true;
	}
	return false;
}

void Enemy::MoveToPlayer(float dt, float stopDistance)
{
	if (m_player == nullptr)return;

	//プレイヤーへの向き(横方向だけ)
	Vector3 playerPos = m_player->GetPosition();
	Vector3 toPlayer;
	toPlayer.x = playerPos.x - m_position.x;
	toPlayer.y = 0.0f;
	toPlayer.z = playerPos.z - m_position.z;

	float distance = toPlayer.Length();
	if (distance < 0.001f)return;
	toPlayer.Normalize();

	//プレイヤーの方を向く
	m_rotation.SetRotationYFromDirectionXZ(toPlayer);
	m_modelRender.SetRotation(m_rotation);

	//stopDistanceより遠いときだけ進む
	if (distance > stopDistance)
	{
		m_position.x += toPlayer.x * m_moveSpeed * dt;
		m_position.z += toPlayer.z * m_moveSpeed * dt;
	}
}