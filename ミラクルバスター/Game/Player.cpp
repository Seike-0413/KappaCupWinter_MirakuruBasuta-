#include "stdafx.h"
#include "Player.h"
#include"Bullet.h"
#include"Enemy.h"
#include "sound/SoundSource.h"

Player::Player()
{
	animationClips[enAnimationClip_suit_Runrun].Load("Assets/animData/suit_runrun.tka");
	animationClips[enAnimationClip_suit_Runrun].SetLoopFlag(true);
	animationClips[enAnimationClip_suit_Idle].Load("Assets/animData/suit_idle.tka");
	animationClips[enAnimationClip_suit_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_suit_Fire].Load("Assets/animData/suit_fire.tka");
	animationClips[enAnimationClip_suit_Fire].SetLoopFlag(true);
	animationClips[enAnimationClip_suit_Aim].Load("Assets/animData/suit_aim.tka");
	animationClips[enAnimationClip_suit_Aim].SetLoopFlag(true);
	animationClips[enAnimationClip_Jump_Up].Load("Assets/animData/Jump_Up.tka");
	animationClips[enAnimationClip_Jump_Up].SetLoopFlag(true);
	animationClips[enAnimationClip_Jump_Down].Load("Assets/animData/Jump_Down.tka");
	animationClips[enAnimationClip_Jump_Down].SetLoopFlag(true);
	animationClips[enAnimationClip_suit_Run].Load("Assets/animData/suit_run.tka");
	animationClips[enAnimationClip_suit_Run].SetLoopFlag(true);

	//physicsStaticObject.CreateFromModel(modelRender.GetModel(),modelRender.GetModel().GetWorldMatrix());

	modelRender.Init("Assets/modelData/Player1.tkm",animationClips,enAnimationClip_Num);
	modelRender.SetScale({ 0.2f,0.2f,0.2f });

	characterController.Init(25.0f, 50.0f, position);


	m_gunModel.Init("Assets/modelData/rifle_albedo.tkm");
	int boneNum = modelRender.GetNumBones();
	for (int i = 0; i < boneNum; i++)
	{
		Bone* bone = modelRender.GetBone(i);
		char buf[64];
		sprintf_s(buf, "bone %d: ", i);
		OutputDebugStringA(buf);
		OutputDebugStringW(bone->GetName());
		OutputDebugStringA("\n");
	}
	const wchar_t* handNames[] = { L"hand.R"};
	for (const wchar_t* name : handNames)
	{
		m_handBoneId = modelRender.FindBoneID(name);
		if (m_handBoneId != -1)
		{
			OutputDebugStringW(L"hand bone found");
			OutputDebugStringW(name);
			OutputDebugStringW(L"\n");
			break;
		}
	}
	if (m_handBoneId == -1)
	{
		OutputDebugStringA("hand bone NOT found\n");
	}

	static bool s_seLoaded = false;
	if (!s_seLoaded)
	{
		g_soundEngine->ResistWaveFileBank(1, "Assets/sound/audiostock_1408899.wav");
		s_seLoaded = true;
	}
}
Player::~Player()
{

}

void Player::Update()
{
	Move();
	Rotation();
	ManageState();
	PlayerAnimation();

	if (g_pad[0]->IsPress(enButtonRB2))
	{
		//カメラの正面に線を伸ばす
		Vector3 camPos = g_camera3D->GetPosition();
		Vector3 camTarget = g_camera3D->GetTarget();
		Vector3 forward;
		forward.x = camTarget.x - camPos.x;
		forward.y = camTarget.y - camPos.y;
		forward.z = camTarget.z - camPos.z;
		forward.Normalize();

		//何にも当たらない時の狙い先
		Vector3 aimPoint;
		aimPoint.x = camPos.x + forward.x * 2000.0f;
		aimPoint.y = camPos.y + forward.y * 2000.0f;
		aimPoint.z = camPos.z + forward.z * 2000.0f;

		//十字が合っている敵を探す
		Enemy* target = nullptr;
		float nearest = 100000.0f;

		for (Enemy* enemy : Enemy::GetEnemies())
		{
			if (enemy->IsDead())continue;

			//敵の判定の中心
			Vector3 center = enemy->GetPosition();
			center.y += enemy->GetHitHeight();

			//線上で、敵の中心にいちばん近い点
			Vector3 toEnemy;
			toEnemy.x = center.x - camPos.x;
			toEnemy.y = center.y - camPos.y;
			toEnemy.z = center.z - camPos.z;
			float t = forward.x * toEnemy.x + forward.y * toEnemy.y + forward.z * toEnemy.z;
			if (t < 0.0f)continue;	//後ろにいる敵は無視

			Vector3 closest;
			closest.x = camPos.x + forward.x * t;
			closest.y = camPos.y + forward.y * t;
			closest.z = camPos.z + forward.z * t;

			//線と敵の中心距離が半径より近ければ、十字じが合っている
			Vector3 diff;
			diff.x = center.x - closest.x;
			diff.y = center.y - closest.y;
			diff.z = center.z - closest.z;
			if (diff.Length() < enemy->GetHitRadius() && t < nearest)
			{
				nearest = t;
				target = enemy;
				aimPoint = closest;
			}

		}

		//弾の出る位置
		Vector3 muzzle = position;
		muzzle.x += 60.0f;
		muzzle.y += 100.0f;

		//弾は銃から、狙い先に向けて飛ばす
		Vector3 dir;
		dir.x = aimPoint.x - muzzle.x;
		dir.y = aimPoint.y - muzzle.y;
		dir.z = aimPoint.z - muzzle.z;
		dir.Normalize();


		char buf[256];
		sprintf_s(buf, "cam=(%.0f,%.0f)target=(%.0f,%.0f,%.0f)muzzle=(% .0f, % .0f, % .0f)dir=(%.2f,%.2f,%.2f)\n",
			camPos.x, camPos.y, camPos.z, camTarget.x, camTarget.y, camTarget.z,
			muzzle.x, muzzle.y, muzzle.z, dir.x, dir.y, dir.z);
		OutputDebugStringA(buf);

		Bullet* bullet = NewGO<Bullet>(0, "bullet");
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(1);
		se->SetVolume(0.1f);
		se->Play(false);
		bullet->Init(muzzle, dir,target);
		bullet->SetDamage(50);

		m_fireTimer += g_gameTime->GetFrameDeltaTime();

		// X ボタンを押している間、間隔をあけて撃つ
		if (g_pad[0]->IsPress(enButtonRB2) && m_fireTimer >= FIRE_INTERVAL)
		{
			m_fireTimer = 0.0f;   // 待ち時間をリセット

			//ステートをを1(撃つ)にする
			playerState = 1;

			// ここに、今までの「撃つ処理」（カメラの正面に線を伸ばす → 弾を作る → 音を鳴らす）
		}

	}

	if (g_pad[0]->IsPress(enButtonLB2))
	{
		//ステートを2(狙う)にする
		playerState = 2;
		m_targetViewAngle = Math::DegToRad(30.0f);
	}
	else
	{
		m_targetViewAngle = Math::DegToRad(60.0f);
	}

	//目標の画角に少しずつ近づける
	m_viewAngle += (m_targetViewAngle - m_viewAngle) * 0.2f;
	g_camera3D->SetViewAngle(m_viewAngle);

	char buf[64];
	sprintf_s(buf, "pos=(%.0f, %.0f, %.0f)\n", position.x, position.y, position.z);
	OutputDebugStringA(buf);

	modelRender.Update();

	if (m_handBoneId != -1)
	{

		// エイム中かどうかで、0〜1へ滑らかに近づける
		float target = (playerState == 2) ? 1.0f : 0.0f;
		m_aimBlend += (target - m_aimBlend) * min(1.0f, 12.0f * g_gameTime->GetFrameDeltaTime());

		Vector3 gp = m_gunPos + (m_gunPosAim - m_gunPos) * m_aimBlend;
		float rx = m_gunRotX + (m_gunRotXAim - m_gunRotX) * m_aimBlend;
		float ry = m_gunRotY + (m_gunRotYAim - m_gunRotY) * m_aimBlend;
		float rz = m_gunRotZ + (m_gunRotZAim - m_gunRotZ) * m_aimBlend;
		AdjustGun();
		Matrix handMatrix = modelRender.GetBone(m_handBoneId)->GetWorldMatrix();

		Matrix mRotX, mRotY, mRotZ, mTrans, mRot, mTmp, mWorld;
		mRotX.MakeRotationX(rx);
		mRotY.MakeRotationY(ry);
		mRotZ.MakeRotationZ(rz);
		mTrans.MakeTranslation(gp);
		mRot.Multiply(mRotX, mRotY);
		mTmp.Multiply(mRot, mRotZ);
		mRot.Multiply(mTmp, mTrans);
		mWorld.Multiply(mRot, handMatrix);
		Vector3 gunPos(mWorld.m[3][0], mWorld.m[3][1], mWorld.m[3][2]);
		Quaternion gunRot;
		gunRot.SetRotation(mWorld);
		m_gunModel.SetPosition(gunPos);
		m_gunModel.SetRotation(gunRot);
	}
	m_gunModel.SetScale({ 0.02f,0.02f,0.02f });
	m_gunModel.Update();
	
}

void Player::Move()
{
	moveSpeed.x = 0.0f;
	moveSpeed.z = 0.0f;

	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();
	forward.y = 0.0f;
	right.y = 0.0f;
	right *= stickL.x * 180.0f;
	forward *= stickL.y * 180.f;
	moveSpeed += right + forward;


	forward.y = 0.0f;
	forward.Normalize();
	right.y = 0.0f;
	right.Normalize();


	//地面についていたら
	if (characterController.IsOnGround())
	{
		//重力を無くす
		moveSpeed.y = 0.0f;
		//Aボタンが押されたら
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			//ジャンプ
			moveSpeed.y = 400.0f;
		}
	}
	//地面についていなかったら
	else
	{
		//重力を発生指せる
		moveSpeed.y -= 40.0f;
	}
	//ステージから落ちたら初期地に戻る
	if (position.y <= -30.0f)
	{
		position.x = 0.0f;
		position.y = 0.0f;
		position.z = 0.0f;
	}

	//キャラクターコントローラーを使って座標を移動させる
	position = characterController.Execute(moveSpeed, 1.0f / 60.0f);

	//絵描きさんに座標を教える
	modelRender.SetPosition(position);
}




void Player::ManageState()
{
	//ジャンプしたら
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		playerState = 4;
		return;
	}
	//地面についていなかったら
	if (characterController.IsOnGround() == false)
	{
		//ステートをジャンプ中にする
		playerState = 5;
		return;
	}
	//地面に付いていたら
	if (fabsf(moveSpeed.x) >= 0.001f || fabsf(moveSpeed.z) >= 0.001f)
	{
		//ステートを歩きにする
		playerState = 3;
	}
	if (fabsf(moveSpeed.x) >= 1.0f || fabsf(moveSpeed.z) >= 1.0f)
	{
		//ステートを走るにする。
		playerState = 6;
	}
	else
	{
		//ステートを待機にする
		playerState = 0;
	}
}


void Player::PlayerAnimation()
{
	switch (playerState) {
		//プレイヤーステートが0(待機)だったら。
	case 0:
		//待機アニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_suit_Idle);
		break;
		//プレイヤーステートが1(RB2を押す)だったら。
	case 1:
		//弾を撃つを再生する。
		modelRender.PlayAnimation(enAnimationClip_suit_Fire);
		break;
		//プレイヤーステートが2(LB2を押す)だったら。
	case 2:
		//銃で狙うアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_suit_Aim);
		break;
	case 3:
		//走るアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_suit_Runrun);
		break;
	case 4:
		//ジャンプするアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_Jump_Up);
		break;
	case 5:
		//地面に降りてくるアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_Jump_Down);
		break;
	case 6:
		//走るアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_suit_Run);
		break;
	}
}


void Player::Rotation()
{
	//動いているときだけ向きを変える
	if (fabsf(moveSpeed.x) >= 0.001f || fabsf(moveSpeed.z) >= 0.001f)
	{
		rotation.SetRotationYFromDirectionXZ(moveSpeed);
	}
	modelRender.SetRotation(rotation);
}

void Player::Damage(int damage)
{
	m_hp -= damage;
	if (m_hp < 0) m_hp = 0;

	char buf[64];
	sprintf_s(buf, "player hp=%d\n", m_hp);
	OutputDebugStringA(buf);
}

void Player::Render(RenderContext& rc)
{
	m_gunModel.Draw(rc);
	modelRender.Draw(rc);
}

void Player::AdjustGun()
{
	const float move = 0.5f;
	const float rot = 0.5f * 3.14139f / 180.0f;
	float dx = 0.0f, dy = 0.0f;
	if (g_pad[0]->IsPress(enButtonLeft))dx -= 1.0f;
	if (g_pad[0]->IsPress(enButtonRight))dx += 1.0f;
	if (g_pad[0]->IsPress(enButtonUp))dy += 1.0f;
	if (g_pad[0]->IsPress(enButtonDown))dy -= 1.0f;
	if (dx == 0.0f && dy == 0.0f)return;

	if (g_pad[0]->IsPress(enButtonLB1))
	{
		m_gunRotY += dx * rot;
		m_gunRotX += dy * rot;
	}
	else if (g_pad[0]->IsPress(enButtonRB1))
	{
		m_gunPos.z += dy * move;
		m_gunRotZ += dx * rot;
	}
	else
	{
		m_gunPos.x += dx * move;
		m_gunPos.y += dy * move;
	}
	char buf[128];
	sprintf_s(buf, "gun pos-(%.1f,%.1f,%.1f)rot=(%.1f,%.1f,%.1f\n",
		m_gunPos.x, m_gunPos.y, m_gunPos.z,
		m_gunRotX * 57.2958f, m_gunRotY * 57.2958f, m_gunRotZ * 57.2958f);
	OutputDebugStringA(buf);
}