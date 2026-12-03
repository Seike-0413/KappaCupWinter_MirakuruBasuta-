#include "stdafx.h"
#include "Enemy1.h"
#include"Player.h"

const char* Enemy1::GetModelFilePath()
{
	return "Assets/Enemy/Enemy.tkm";
}

void Enemy1::Move(float dt)
{
	//殴れる距離の少し手前まで近づく
	MoveToPlayer(dt, m_attackRange * 0.8f);

	if (m_player == nullptr || m_player->IsDead() || m_exploded)return;

	//射程に入ったか
	float dx = m_player->GetPosition().x - m_position.x;
	float dz = m_player->GetPosition().z - m_position.z;
	float distance = sqrtf(dx * dx + dz * dz);
	bool inRange = distance < m_attackRange;

	if (inRange && !m_isCharging)
	{
		StartCharge();	//射程に入って
	}
	/*else if (!inRange && m_isCharging)
	{
		CancelCharge();	
	}*/

	//エフェクトを敵に追従させる
	if (m_chargeEffect != nullptr)
	{
		Vector3 pos = m_position;
		pos.y += 50.0f;
		m_chargeEffect->SetPosition(pos);
	}
}

void Enemy1::StartCharge()
{
	m_isCharging = true;

	Vector3 pos = m_position;
	pos.y += 50.0f;

	m_chargeEffect = NewGO<EffectEmitter>(0, "explosion");
	m_chargeEffect->Init(1);
	m_chargeEffect->SetScale({ 10.0f,10.0f,10.0f });
	m_chargeEffect->SetPosition(pos);
	m_chargeEffect->Play();
	//m_chargeEffect->SetSpeed(effect_speed);
}

void Enemy1::CancelCharge()
{
	if (m_chargeEffect != nullptr)
	{
		m_chargeEffect->Stop();
		DeleteGO(m_chargeEffect);
		m_chargeEffect = nullptr;
	}
	m_isCharging = false;
}
void Enemy1::Attack()
{
	//溜め終わり＝爆破の閃光と同じタイミング
	m_exploded = true;
	m_chargeEffect = nullptr;

	//1.爆発の範囲内なら、プレイヤーにダメージ
	if (m_player != nullptr)
	{
		Vector3 diff = m_player->GetPosition() - m_position;
		if (diff.Length() < explosion_radius)
		{
			m_player->Damage(m_attackPower);
		}
	}

	//2.爆破エフェクトを出す(OnDeadの中)

	//3.自爆して自分を倒す(OnDeadお呼ぶ)
	Damage(m_hp);
}

void Enemy1::OnDead()
{
	////爆破エフェクトを出す
	//EffectEmitter* effect = NewGO<EffectEmitter>(0);
	//effect->Init(0);		//登録した番号
	//effect->SetPosition(m_position);
	//effect->SetScale({ 10.0f,10.0f,10.0f });
	//effect->Play();

	/*if (!m_explode)
	{
		CancelCharge();
	}*/
}