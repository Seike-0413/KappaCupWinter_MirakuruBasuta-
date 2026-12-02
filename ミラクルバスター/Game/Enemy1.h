#pragma once
#include "Enemy.h"
class Enemy1 :
    public Enemy
{
public:
    Enemy1() {
        m_hp = 100;
		m_attackInterval = 1.0f;
		m_position = { 0.0f, 0.0f, 300.0f };

        m_hitRadius = 80.0f;
        m_hitHeight = 50.0f;
    };
    ~Enemy1() {};

    const char* GetModelFilePath()override;
    void Attack()override;
    void OnDead()override;

private:
    ModelRender modelRender;
    Vector3 position;
};

