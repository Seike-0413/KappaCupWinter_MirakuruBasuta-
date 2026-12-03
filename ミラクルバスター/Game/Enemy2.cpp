#include "stdafx.h"
#include "Enemy2.h"
#include"Player.h"
#include"Magic.h"

const char* Enemy2::GetModelFilePath()
{
	return "Assets/Enemy/Enemy2.tkm";
}

void Enemy2::Move(float dt)
{
	if (m_player == nullptr)return;

	Vector3 toPlayer=m_player->GetPosition() - m_position;
	toPlayer.y = 0.0f;
	float distance = toPlayer.Length();

	if (distance < retreat_distance)
	{
		toPlayer.Normalize();
		m_position.x -= toPlayer.x * m_moveSpeed * dt;
		m_position.z -= toPlayer.z * m_moveSpeed * dt;

	}
	else
	{
		//keep_distanceまで近づく
		MoveToPlayer(dt, keep_distance);
	}
}

void Enemy2::Attack()
{
	if (m_player == nullptr) return;

	// 敵の頭の上あたりから撃つ
	Vector3 pos = m_position;
	pos.y += 380.0f;          // 敵の頭の高さ(モデルに合わせて調整)

	// プレイヤーの中心(胸の高さ)を狙う
	Vector3 target = m_player->GetPosition();
	target.y += 100.0f;

	// 発射の瞬間の向きを決める(高さが違うので斜め下になる)
	Vector3 dir = target - pos;
	dir.Normalize();

	Magic* magic = NewGO<Magic>(0, "magic");
	magic->Init(pos, dir);
	magic->SetDamage(m_attackPower);
}

void Enemy2::OnDead()
{

}	

