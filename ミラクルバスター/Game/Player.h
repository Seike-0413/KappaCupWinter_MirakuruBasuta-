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

private:
	ModelRender modelRender;
	Vector3 position;
	CharacterController characterController;
	Vector3 moveSpeed;
	Quaternion rotation;

	int playerState=0;

	enum EnAnimationClip { 
		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Num,
	};
	AnimationClip animationClips[enAnimationClip_Num];

};

