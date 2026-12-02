#include "stdafx.h"
#include "Player.h"
#include"Bullet.h"
#include"Enemy.h"

Player::Player()
{
	animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	animationClips[enAnimationClip_Jump].Load("Assets/animData/jump.tka");
	animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	animationClips[enAnimationClip_Run].SetLoopFlag(true);

	modelRender.Init("Assets/modelData/unityChan.tkm");

	characterController.Init(25.0f, 50.0f, position);

}
Player::~Player()
{

}
void Player::Update()
{
	Move();
	Rotation();

	if (g_pad[0]->IsPress(enButtonX))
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
		bullet->Init(muzzle, dir,target);
		bullet->SetDamage(50);
	}

	modelRender.Update();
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
		//Bボタンが押されたら
		if (g_pad[0]->IsTrigger(enButtonB))
		{
			//ジャンプ
			moveSpeed.y = 200.0f;
		}
	}
	//地面についていなかったら
	else
	{
		//重力を発生指せる
		moveSpeed.y -= 10.0f;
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


void Player::Render(RenderContext& rc)
{
	modelRender.Draw(rc);
}

void Player::ManageState()
{
	//地面についていなかったら
	if (characterController.IsOnGround() == false)
	{
		//ステートをジャンプ中にする
		playerState = 1;
		return;
	}
	//地面に付いていたら
	if (fabsf(moveSpeed.x) >= 0.001f || fabsf(moveSpeed.z) >= 0.001f)
	{
		//ステートを歩きにする
		playerState = 2;
	}
	if (fabsf(moveSpeed.x) >= 1.0f || fabsf(moveSpeed.z) >= 1.0f)
	{
		//ステートを走るにする。
		playerState = 3;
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
		modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが1(ジャンプ中)だったら。
	case 1:
		//ジャンプアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
		//プレイヤーステートが2(歩き)だったら。
	case 2:
		//歩きアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
	case 3:
		//走るアニメーションを再生する。
		modelRender.PlayAnimation(enAnimationClip_Run);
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