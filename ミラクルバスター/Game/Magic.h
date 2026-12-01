#pragma once
#include <vector>
#include <algorithm>

class Magic : public IGameObject
{
public:
    Magic() { s_magics.push_back(this); }
    ~Magic()
    {
        s_magics.erase(std::remove(s_magics.begin(), s_magics.end(), this), s_magics.end());
    }

    bool Start();
    void Update();
    void Init(const Vector3& pos, const Vector3& dir);
    void SetDamage(int damage) { m_damage = damage; }
    void End();   // エフェクトを止めて、自分を消す

    static const std::vector<Magic*>& GetMagics() { return s_magics; }

private:
    EffectEmitter* m_effect = nullptr;
    Vector3 m_position;
    Vector3 m_moveSpeed;
    Quaternion m_rotation;
    float m_timer = 0.0f;
    int m_damage = 10;
    const float SPEED = 1300.0f;
    const float LIFE_TIME = 2.0f;
    const float HIT_RANGE = 100.0f;   // 当たる距離(氷の大きさに合わせて調整)
    const float EFFECT_OFFSET_Y = 0.0f;

    static std::vector<Magic*> s_magics;
};