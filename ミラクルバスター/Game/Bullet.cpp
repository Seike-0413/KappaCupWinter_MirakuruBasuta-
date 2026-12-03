#include "stdafx.h"
#include "Bullet.h"
#include"Enemy.h"

std::vector<Bullet*>Bullet::s_bullets;

Bullet::Bullet()
{
	s_bullets.push_back(this);
	m_modelRender.Init("Assets/Enemy/Enemy1.tkm");
	m_modelRender.SetScale({ 0.1f,0.1f,0.1f });
}


Bullet::~Bullet()
{
	s_bullets.erase(std::remove(s_bullets.begin(), s_bullets.end(), this), s_bullets.end());
}

void Bullet::Init(const Vector3& pos, const Vector3& dir,Enemy*target)
{
	m_position = pos;
	m_startPos = pos;
	m_moveSpeed.x = dir.x * 1500.0f;
	m_moveSpeed.y = dir.y * 1500.0f;
	m_moveSpeed.z = dir.z * 1500.0f;

	m_target = target;

	char buf[256];
	sprintf_s(buf, "bullet start=(%.0f,%.0f,%.0f) enemies=%d\n",
		pos.x, pos.y, pos.z, (int)Enemy::GetEnemies().size());
	OutputDebugStringA(buf);

	for (Enemy* e : Enemy::GetEnemies())
	{
		sprintf_s(buf, "  enemy pos=(%.0f,%.0f,%.0f) dead=%d radius=%.0f height=%.0f\n",
			e->GetPosition().x, e->GetPosition().y, e->GetPosition().z,
			(int)e->IsDead(), e->GetHitRadius(), e->GetHitHeight());
		OutputDebugStringA(buf);
	}
}


void Bullet::Update()
{
	float dt = g_gameTime->GetFrameDeltaTime();

	m_position.x += m_moveSpeed.x*dt;
	m_position.y += m_moveSpeed.y*dt;
	m_position.z += m_moveSpeed.z*dt;

	Vector3 moved;
	moved.x = m_position.x - m_startPos.x;
	moved.y = m_position.y - m_startPos.y;
	moved.z = m_position.z - m_startPos.z;
	if (moved.Length()>m_range)
	{
		DeleteGO(this);
		return;
	}
	m_timer += dt;
	if (m_timer > 0.5f)
	{
		DeleteGO(this);
		return;
	}
	// 狙っていた敵がもう消えていたら、狙いをやめる
	if (m_target != nullptr)
	{
		bool exist = false;
		for (Enemy* enemy : Enemy::GetEnemies())
		{
			if (enemy == m_target)
			{
				exist = true;
				break;
			}
		}
		if (!exist)
		{
			m_target = nullptr;
		}
	}

	if (m_target != nullptr && !m_target->IsDead())
	{
		Vector3 center = m_target->GetPosition();
		center.y += m_target->GetHitHeight();

		Vector3 diff;
		diff.x = center.x - m_position.x;
		diff.y = center.y - m_position.y;
		diff.z = center.z - m_position.z;

		if (diff.Length() < m_target->GetHitRadius())
		{
			m_target->Damage(m_damage);
			DeleteGO(this);
			return;
		}
	}

	m_modelRender.SetPosition(m_position);
	m_modelRender.Update();
}


void Bullet::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}