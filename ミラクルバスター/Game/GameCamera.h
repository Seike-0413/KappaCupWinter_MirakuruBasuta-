#pragma once
class Player;

class GameCamera:public IGameObject
{
public:
	GameCamera();
	~GameCamera();

	void Update();

private:
	Vector3 m_pos;
	Vector3 m_target;
	Player* m_player = nullptr;
	float m_yaw = 0.0f;	//左右の向き
	float m_pitch = 0.0f;	//上下の向き
};

