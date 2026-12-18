#include "stdafx.h"
#include "Player.h"
#include"Source/Actor/VacuumCleaner/VacuumCleaner.h"
#include"Pause/Pause.h"
#include"CountDown/CountDown.h"
#include"SoundManager/SoundManager.h"
namespace
{
	/** プレイヤーモデルのファイルパス*/
	const char* FILEPATH = "Assets/modelData/Player/Player.tkm";

	/** アニメーションのファイルパス*/
	const char* ANIMATION_IDLE_PATH = "Assets/animData/Player/Idle.tka";
	const char* ANIMATION_RUN_PATH = "Assets/animData/Player/Run.tka";
	/** プレイヤーのコントローラーの横幅*/
	constexpr float CHARACTER_CONTROLLER_WIDTH = 25.0f;
	/** プレイヤーのコントローラーの高さ*/
	constexpr float CHARACTER_CONTROLLER_HEIGHT = 75.0f;

	/** プレイヤーの初期座標*/
	const Vector3 PLAYER_START_POSITION = Vector3(0.0f, 0.0f, -50.0f);

	/** プレイヤーの大きさ*/
	Vector3 PLAYER_SCALE = Vector3(1.0f,1.0f, 1.0f);

	/** プレイヤーから見た掃除機の相対位置(右・上・前)*/
	const Vector3 VACCUM_OFFSET = Vector3(30.0f, 40.0f, 40.0f);
	/** モーションブレンドの数値*/
	constexpr float ANIMATION_INTERPOLATE_TIME = 0.3f;
	/** 掃除機を使用しているときの移動速度*/
	constexpr float VACUUMCLEANER_USED = 0.7f;
	/** 犬を抱えているときの移動速度*/
	constexpr float CARRY_SPEED = 0.5f;
	/** 偽ゴミを吸ったときの移動速度*/
	constexpr float SUCTIONFAKE_SPEED = 0.3f;
}

Player::Player()
{
	/** 立ちアニメーションを読み込む*/
	m_animationClips[enAnimaitonClip_Idle].Load(ANIMATION_IDLE_PATH);
	m_animationClips[enAnimaitonClip_Idle].SetLoopFlag(true);

	/** 走りアニメーションを読み込む*/
	m_animationClips[enAnimationClip_Run].Load(ANIMATION_RUN_PATH);
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_playerModelRender.Init(FILEPATH,m_animationClips,enAnimationClip_Num,enModelUpAxisZ);
}

Player::~Player()
{
	if (m_VacuumSE != nullptr && m_soundManager != nullptr)
	{
		m_soundManager->StopSE(m_VacuumSE);
		m_VacuumSE = nullptr;
	}
	if (m_vaccumCleaner != nullptr)
	{
		DeleteGO(m_vaccumCleaner);
	}
}


bool Player::Start()
{
	m_soundManager = FindGO<SoundManager>("soundmanager");
	/** 初期座標を設定*/
	m_transform.SetPosition(PLAYER_START_POSITION);
	/** キャラクターコントローラーを初期化する。幅・高さ・初期座標を渡す */
	m_characterController.Init(CHARACTER_CONTROLLER_WIDTH, CHARACTER_CONTROLLER_HEIGHT,m_transform.GetPosition());
	/** モデルの座標を初期座標に合わせて更新する */
	m_playerModelRender.SetPosition(m_transform.GetPosition());

	m_playerModelRender.SetScale(PLAYER_SCALE);

	m_playerModelRender.Update();

	/** 掃除機を生成*/
	m_vaccumCleaner = NewGO<VacuumCleaner>(0, "vacuumcleaner");

	m_pause = FindGO<Pause>("pause");
	m_countdown = FindGO<CountDown>("countdown");
	
	UpdateVaccumCleaner();

	return true;
}


void Player::Update()
{
	/** ステート*/
	ManageState();
	/** アニメーション更新*/
	PlayAnimation();
	m_playerModelRender.Update();

	

	/** ポーズ中は処理を止める*/
	if(m_pause->GetIsPause())
	{
		/** ポーズ中に吸い込みの処理が残らないようにする*/
		m_isSuctioning = false;
		m_isPrevSuctioning = false;
		if (m_VacuumSE != nullptr && m_soundManager != nullptr)
		{
			m_soundManager->StopSE(m_VacuumSE);
			m_VacuumSE = nullptr;
		}

		if (m_vaccumCleaner != nullptr)
		{
			m_vaccumCleaner->StopSuction();
		}
		return;
	}

	/** カウントダウン中は処理を止めて操作できないようにする*/
	if (m_countdown->GetIsCountDown())
	{
		return;
	}
	/** 回転*/
	Rotation();
	/** 移動*/
	Move();
	/** 移動後の座標・回転に掃除機を合わせる*/
	UpdateVaccumCleaner();

	UpdateSuctionState();

}


void Player::UpdateSuctionState()
{
	/** ステートが1かつ、
	RTボタンが押されている間かつ、
	犬が引っ付いるかつ、
	掃除器が故障していたら
	吸い込めない*/
	const bool isPressRT = !m_isDogStuck
		&&!m_vaccumCleaner->IsBroken()
		&&g_pad[0]->IsPress(enButtonRB2);
	m_isSuctioning =isPressRT;


	if (m_vaccumCleaner == nullptr)
	{
		return;
	}

	/** 吸引状態によってエフェクトを開始・停止する*/
	if (m_isSuctioning)
	{
		m_vaccumCleaner->StartSuction();
		/** 掃除機のSEを流す*/
		if(!m_isPrevSuctioning&&m_soundManager!=nullptr)
		{
			m_VacuumSE = m_soundManager->PlayingSE(enVacuumSE, true);
		}
		
	}
	else
	{
		m_vaccumCleaner->StopSuction();
		/** 吸引をやめた瞬間(離した・故障した)にSEを止める*/
		if(m_isPrevSuctioning&&m_soundManager!=nullptr)
		{
			m_soundManager->StopSE(m_VacuumSE);
			m_VacuumSE = nullptr;
		}
	}
	/** 最後に前フレームの状態を更新*/
	m_isPrevSuctioning = m_isSuctioning;
}

void Player::Move()
{
	/** 左スティックの入力量を計算*/
	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.z = g_pad[0]->GetLStickYF();

	/** カメラの前方向と右方向のベクトルを持ってくる*/
	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();

	/** 正規化*/
	right.y = 0.0f;
	forward.y = 0.0f;
	right.Normalize();
	forward.Normalize();

	/** 入力量を反映*/
	Vector3 moveDir = forward * stickL.z + right * stickL.x;
	moveDir *= 300.0f;
	/** 掃除機を使っているときも移動速度を落とす*/
	if (m_isSuctioning)
	{
		moveDir *= VACUUMCLEANER_USED;
	}
	/** 犬を抱えている間は移動速度を遅くする*/
	if (m_isDogStuck)
	{
		moveDir *= CARRY_SPEED;
	}
	/** 偽ゴミを吸ってしまったら移動速度を低下させる*/
	if (m_vaccumCleaner->IsBroken())
	{
		moveDir *= SUCTIONFAKE_SPEED;
	}
	m_moveSpeed = moveDir;
	/** 犬が暴れる力を一時的に足す(Execute の後で戻す)*/
	Vector3 pushed = Vector3::Zero;
	if (m_isDogStuck)
	{
		pushed = m_struggleForce;
		m_moveSpeed.x += pushed.x;
		m_moveSpeed.z += pushed.z;
	}

	/** キャラクターコントローラーを使って座標を移動させる*/
	m_transform.SetPosition(m_characterController.Execute(m_moveSpeed, g_gameTime->GetFrameDeltaTime()));

	/** 足した分を戻す(Rotation と ManageState が入力だけを見るようにする)*/
	m_moveSpeed.x -= pushed.x;
	m_moveSpeed.z -= pushed.z;
	Vector3 position = m_transform.GetPosition();

	/** モデルの座標をキャラクターコントローラーの座標に合わせる*/
	m_playerModelRender.SetPosition(position);
	
}


void Player::Rotation()
{
	/** 移動速度のXまたはZ成分がある程度あるときだけ回転処理を行う。
	(停止しているときは回転させない)*/
	if (fabsf(m_moveSpeed.x) >= 0.0001 || fabsf(m_moveSpeed.z) >= 0.0001f)
	{
		Quaternion targetRot;
		targetRot.SetRotationYFromDirectionXZ(m_moveSpeed);
		/** 現在の向きから目標ヘ少しずつ近づける*/
		constexpr float ROTATE_SPEED = 8.0f;
		float t = min(1.0f, ROTATE_SPEED * g_gameTime->GetFrameDeltaTime());
		/**回転Aと回転Bの間を、割合 t の位置まで補間した回転 */
		m_rotation.Slerp(t, m_rotation, targetRot);
	}
	m_playerModelRender.SetRotation(m_rotation);
}


void Player::UpdateVaccumCleaner()
{
	if (m_vaccumCleaner == nullptr)
	{
		return;
	}

	/** オフセットをプレイヤーの向きに合わせて回転させる*/
	Vector3 offset = VACCUM_OFFSET;
	m_rotation.Apply(offset);

	m_vaccumCleaner->SetPosition(m_transform.GetPosition() + offset);
	m_vaccumCleaner->SetRotation(m_rotation);
}

void Player::ManageState()
{
	if (fabsf(m_moveSpeed.x) >= 0.000001f || fabsf(m_moveSpeed.z )>= 0.000001f)
	{
		
		m_state = 1;
	}
	else
	{
		
		m_state = 0;
	}
}

void Player::PlayAnimation()
{
	switch (m_state)
	{
	case 0:
		m_playerModelRender.PlayAnimation(enAnimaitonClip_Idle,ANIMATION_INTERPOLATE_TIME);
		break;

	case 1:
		m_playerModelRender.PlayAnimation(enAnimationClip_Run,ANIMATION_INTERPOLATE_TIME);
		break;
	default:
		break;
	}
}


void Player::Render(RenderContext& rc)
{
	m_playerModelRender.Draw(rc);
}

