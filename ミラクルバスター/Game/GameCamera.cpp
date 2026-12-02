#include "stdafx.h"
#include "GameCamera.h"
#include"Player.h"

GameCamera::GameCamera()
{
	m_pos={0.0f, 150.0f, -300.0f};
	m_target = {0.0f,80.0f,0.0f};

	m_player = FindGO<Player>("player");
}
GameCamera::~GameCamera()
{

}
void GameCamera::Update()
{
	if (m_player == nullptr)return;

	float dt = g_gameTime->GetFrameDeltaTime();

	//Rスティックで向きを変える
	m_yaw += g_pad[0]->GetRStickXF() * 2.0f * dt;
	m_pitch += g_pad[0]->GetRStickYF() * 1.5f * dt;
	if (m_pitch > 1.0f)m_pitch = 1.0f;	//上を向きすぎない
	if (m_pitch < -0.8f)m_pitch = -0.8f;	//下を向きすぎない

	float sy = sinf(m_yaw);
	float cy = cosf(m_yaw);
	Vector3 playerPos = m_player->GetPosition();

	//カメラの位置：プレイヤーの右60・上140・後ろ200
	Vector3 cameraPos;
	cameraPos.x = playerPos.x + cy * 60.0f - sy * 200.0f;
	cameraPos.y = playerPos.y + 140.0f;
	cameraPos.z = playerPos.z - sy * 60.0f - cy * 200.0f;

	//見る向き
	Vector3 dir;
	dir.x = sy * cosf(m_pitch);
	dir.y = sinf(m_pitch);
	dir.z = cy * cosf(m_pitch);

	Vector3 target;
	target.x = cameraPos.x + dir.x * 500.0f;
	target.y = cameraPos.y + dir.y * 500.0f;
	target.z = cameraPos.z + dir.z * 500.0f;

	g_camera3D->SetTarget(target);
	g_camera3D->SetPosition(cameraPos);
	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(5000.0f);

	/*Vector3 playerPos = m_player->GetPosition();

	Vector3 target;
	target.x = playerPos.x + 60.0f;
	target.y = playerPos.y + 120.0f;
	target.z = playerPos.z + 500.0f;

	Vector3 cameraPos;
	cameraPos.x = playerPos.x + 60.0f;
	cameraPos.y = playerPos.y + 140.0f;
	cameraPos.z = playerPos.z - 200.0f;

	g_camera3D->SetTarget(target);
	g_camera3D->SetPosition(cameraPos);

	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(5000.0f);*/

	//Vector3 target = m_player->GetPosition();
	//target.y += 100.0f;

	//Vector3 cameraPos = target;
	//cameraPos.z -= 300.0f;

	//g_camera3D->SetTarget(target);
	//g_camera3D->SetPosition(cameraPos);

	//g_camera3D->SetPosition(cameraPos);
	//g_camera3D->SetTarget(target);

	//g_camera3D->SetNear(1.0f);
	//g_camera3D->SetFar(5000.0f);
}