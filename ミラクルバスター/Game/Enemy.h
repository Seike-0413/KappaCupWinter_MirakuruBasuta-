#pragma once
#include<vector>
#include<algorithm>

class Enemy:public IGameObject
{
public:
	Enemy() 
	{ 
		s_enemies.push_back(this);
	};
	~Enemy()
	{ 
		s_enemies.erase(std::remove(s_enemies.begin(), s_enemies.end(), this), s_enemies.end());
	};

	static const std::vector<Enemy*>& GetEnemies() { return s_enemies; }
	const Vector3& GetPosition()const { return m_position; }
	bool IsDead()const { return m_isDead; }
	float GetHitRadius()const { return m_hitRadius; }
	float GetHitHeight()const { return m_hitHeight; }

	virtual const char* GetModelFilePath() = 0;
	virtual void Attack() = 0;
	virtual void OnDead() = 0;

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);
	void SetPosition(const Vector3& position);
	bool Damage(int damage);

protected:
	ModelRender m_modelRender;
	Vector3 m_position;
	int m_hp = 1;
	float m_attackInterval = 2.0f;
	float m_attackTimer = 0.0f;
	bool m_isDead = false;

	float m_hitRadius = 50.0f;
	float m_hitHeight = 50.0f;

	static std::vector<Enemy*>s_enemies;
};

