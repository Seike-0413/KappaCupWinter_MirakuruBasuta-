#include "stdafx.h"
#include "Enemy3.h"
#include"Player.h"

const char* Enemy3::GetModelFilePath()
{
	return "Assets/Enemy/Enemy3.tkm";
}

void Enemy3::Attack()
{
	//殴る
	if (m_player != nullptr)
	{
		m_player->Damage(m_attackPower);
	}
}

void Enemy3::OnDead()
{

}

void Enemy3::Move(float dt)
{
	//殴れる距離の少し手前まで近づく
	MoveToPlayer(dt, m_attackRange * 0.8f);
}