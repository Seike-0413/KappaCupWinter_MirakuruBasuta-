#pragma once

class Enemy;

class Bullet:public IGameObject
{
public:
	Bullet();
	~Bullet();

	void Update();
	void Render(RenderContext& rc);
	void Init(const Vector3& pos, const Vector3& dir,Enemy*target);
	void SetDamage(int damage) { m_damage = damage; }


private:
	ModelRender m_modelRender;
	Vector3 m_position;
	Vector3 m_moveSpeed;
	float m_timer = 0.0f;
	int m_damage = 50;
	Enemy* m_target = nullptr;
};

