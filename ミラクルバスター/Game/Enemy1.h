#pragma once
#include "Enemy.h"
class Enemy1 :
    public Enemy
{
public:
    Enemy1() {
        m_hp = 50;
		m_attackInterval = 2.0f;
		m_position = { 0.0f, 0.0f, 300.0f };

        m_hitRadius = 80.0f;
        m_hitHeight = 50.0f;

        m_moveSpeed = 100.0f;
        m_attackRange = 120.0f;
        m_attackPower = 20;
    };
    ~Enemy1() {};

    const char* GetModelFilePath()override;
    void Move(float dt)override;
    void Attack()override;
    void OnDead()override;

private:
    ModelRender modelRender;
    Vector3 position;

    void StartCharge();
    void CancelCharge();

    EffectEmitter* m_chargeEffect = nullptr;
    bool m_isCharging = false;  //溜め中か
    bool m_exploded = false;    //爆発済みか

    const float explosion_radius = 250.0f;  //爆発の範囲
    const float effect_speed = 2.0f;
};

