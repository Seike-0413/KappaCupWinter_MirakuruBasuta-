#pragma once
#include<vector>
#include<algorithm>

class Player;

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
	float m_attackRange = 150.0f;
	int m_attackPower = 10;

	float m_hitRadius = 50.0f;
	float m_hitHeight = 50.0f;
	float m_deadTimer = 0.0f;

	Player* m_player=nullptr;
	static std::vector<Enemy*>s_enemies;

	float m_moveSpeed = 0.0f;       // 移動の速さ
	Quaternion m_rotation;          // 向き

	virtual void Move(float dt) {}  // 動き方。敵ごとに変える（何もしない敵もいる）
	void MoveToPlayer(float dt, float stopDistance);  // 共通の「プレイヤーに近づく」
};

