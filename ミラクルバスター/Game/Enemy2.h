#pragma once
#include "Enemy.h"

class Player;

class Enemy2 :
    public Enemy
{
public:
    Enemy2() {
        m_hp = 50;
        m_attackInterval = 2.0f;
        m_attackRange = 2500.0f;
        m_moveSpeed = 150.0f;
        m_position = { 200.0f, 0.0f, 300.0f };

        m_hitRadius = 80.0f;
        m_hitHeight = 50.0f;
    };
    ~Enemy2() {};

    const char* GetModelFilePath()override;
    void Attack()override;
    void OnDead()override;
    void Move(float dt)override;

private:
    const float keep_distance = 2000.0f;    //この距離を保つ
    const float retreat_distance = 500.0f; //これより近いと離れる
};

