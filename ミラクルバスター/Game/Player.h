#pragma once

class Player:public IGameObject
{
public:
	Player();
	~Player();

	void Update();
	void Render(RenderContext& rc);
	void Move();
	const Vector3& GetPosition() const {return position;}
	void ManageState();
	void PlayerAnimation();
	void Rotation();

	void Damage(int damage);
	bool IsDead() const { return m_hp <= 0; }
	int GetHp() const { return m_hp; }
	int GetMaxHp()const { return m_maxHp; }

	int m_hp = 300;
	int m_maxHp = 300;

private:
	ModelRender modelRender;
	Vector3 position;
	CharacterController characterController;
	Vector3 moveSpeed;
	Quaternion rotation;
	PhysicsStaticObject physicsStaticObject;

	int playerState=0;

	enum EnAnimationClip { 
		//アニメーション。
		enAnimationClip_suit_Runrun,
		enAnimationClip_suit_Idle,
		enAnimationClip_suit_Fire,
		enAnimationClip_suit_Aim,
		enAnimationClip_Jump_Up,
		enAnimationClip_Jump_Down,
		enAnimationClip_suit_Run,
		enAnimationClip_Num,
	};
	AnimationClip animationClips[enAnimationClip_Num];

	float m_fireTimer = 0.0f;           // 前に撃ってからの時間
	const float FIRE_INTERVAL = 0.4f;   // 撃てる間隔（秒）。大きいほど遅い
	float m_viewAngle = Math::DegToRad(60.0f);
	float m_targetViewAngle = Math::DegToRad(60.0f);

	ModelRender m_gunModel;
	int m_handBoneId = -1;
	//銃の位置・向きの補正(実行中に調整して、決まったら数字を固定する)
	// 通常時
	Vector3 m_gunPos = { 5.0f, 27.0f, 17.5f };
	float m_gunRotX = -5.0265f;   // -288度
	float m_gunRotY = 5.6200f;    // 322度
	float m_gunRotZ = 3.2114f;    // 184度
	// エイム時(LB2)
	Vector3 m_gunPosAim = { -13.5f, 13.0f, 40.5f };
	float m_gunRotXAim = -5.3844f;   // -308.5度
	float m_gunRotYAim = 6.7195f;    // 385.0度
	float m_gunRotZAim = 4.5466f;    // 260.5度
	float m_aimBlend = 0.0f;   // 0=通常, 1=エイム
	void AdjustGun();	//調整用後で消す
};