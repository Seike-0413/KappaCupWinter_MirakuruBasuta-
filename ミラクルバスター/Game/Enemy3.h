#pragma once
#include "Enemy.h"
class Enemy3 :
    public Enemy
{
public:
    Enemy3() {
        m_hp = 300;
        m_attackInterval = 3.0f;
        m_position = { -200.0f, 0.0f, 300.0f };
        //SmodelRender.SetScale({ 0.1f,0.1f,0.1f });

        m_hitRadius = 80.0f;
        m_hitHeight = 50.0f;

        m_moveSpeed = 100.0f;
        m_attackRange = 100.0f;
        m_attackPower = 10;
    };
    ~Enemy3() {};

    const char* GetModelFilePath()override;
    void Move(float dt)override;
    void Attack()override;
    void OnDead()override;

private:
    ModelRender modelRender;
    Vector3 position;

};

