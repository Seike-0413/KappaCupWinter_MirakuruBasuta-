#include "stdafx.h"
#include "Magic.h"
#include "Player.h"

std::vector<Magic*> Magic::s_magics;

void Magic::Init(const Vector3& pos, const Vector3& dir)
{
    m_position = pos;
    m_moveSpeed = dir * SPEED;              // 向きは発射時に固定
    m_rotation.SetRotationYFromDirectionXZ(dir);
}

bool Magic::Start()
{
    char buf[64];
    sprintf_s(buf, "magic pos=(%.0f, %.0f, %.0f)\n", m_position.x, m_position.y, m_position.z);
    OutputDebugStringA(buf);

    m_effect = NewGO<EffectEmitter>(0, "icemagic");
    m_effect->Init(2);                          // 火の玉エフェクトの登録番号
    m_effect->SetScale({ 30.0f, 30.0f, 30.0f });
    m_effect->SetRotation(m_rotation);

    Vector3 effectPos = m_position;             // 追加(3行)
    effectPos.y += EFFECT_OFFSET_Y;
    m_effect->SetPosition(effectPos);

    m_effect->Play();
    return true;
}
void Magic::End()
{
    if (m_effect != nullptr)
    {
        m_effect->Stop();
        DeleteGO(m_effect);
        m_effect = nullptr;
    }
    DeleteGO(this);
}

void Magic::Update()
{
    float dt = g_gameTime->GetFrameDeltaTime();
    Player* player = FindGO<Player>("player");

    m_timer += dt;
    // 時間切れ、またはゲームが終わっているなら消す
    if (m_timer > LIFE_TIME || player == nullptr || player->m_hp <= 0)
    {
        End();
        return;
    }

    m_position += m_moveSpeed * dt;
    if (m_effect != nullptr)
    {
        Vector3 effectPos = m_position;
        effectPos.y = EFFECT_OFFSET_Y;
        m_effect->SetPosition(effectPos);
    }

    // 当たり判定: 魔法の位置と、プレイヤーの胸の距離
    Vector3 center = player->GetPosition();
    center.y += 100.0f;
    Vector3 diff = center - m_position;
    if (diff.Length() < HIT_RANGE)
    {
        player->Damage(m_damage);
        End();
        return;
    }
}