#pragma once
#include<vector>
#include<algorithm>

class Enemy;

class Bullet:public IGameObject
{
public:
	Bullet();
	~Bullet();

	static std::vector<Bullet*>& GetBullets() { return s_bullets; }

	void Update();
	void Render(RenderContext& rc);
	void Init(const Vector3& pos, const Vector3& dir,Enemy*target);
	void SetDamage(int damage) { m_damage = damage; }
	void SetRange(float range) { m_range = range; }

private:
	ModelRender m_modelRender;
	Vector3 m_position;
	Vector3 m_moveSpeed;
	float m_timer = 0.0f;
	int m_damage = 50;
	Enemy* m_target = nullptr;
	Vector3 m_startPos;	//弾の出た位置
	float m_range = 1500.0f;	//射程

	static std::vector<Bullet*>s_bullets;
};

