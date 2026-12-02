#pragma once
#include "Enemy.h"
class Enemy2 :
    public Enemy
{
public:
    Enemy2() {
        m_hp = 50;
        m_attackInterval = 2.0f;
        m_position = { 200.0f, 0.0f, 300.0f };

        m_hitRadius = 80.0f;
        m_hitHeight = 50.0f;
    };
    ~Enemy2() {};

    const char* GetModelFilePath()override;
    void Attack()override;
    void OnDead()override;

private:
    ModelRender modelRender;
    Vector3 position;

};

