#include "stdafx.h"
#include "Enemy.h"

std::vector<Enemy*>Enemy::s_enemies;

bool Enemy::Start()
{
	m_modelRender.Init(GetModelFilePath());
	m_modelRender.SetScale({ 1.0f, 1.0f, 1.0f });
	return true;
}


void Enemy::Update()
{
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