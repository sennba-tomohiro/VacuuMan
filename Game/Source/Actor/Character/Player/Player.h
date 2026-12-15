#pragma once
#include "Source/Actor/Character/Character.h"
#include"Source/Actor/VaccumCleaner/VaccumCleaner.h"
/**　プレイヤークラス*/
class Pause;
class CountDown;
class SoundManager;
class Player : public Character
{
public:
	Player();
	~Player();

public:
	virtual bool Start()override;
	virtual void Update()override;
	virtual void Render(RenderContext& rc)override;


public:
	void Move()override;

	void Rotation()override;

	/** プレイヤーのポジション取得関数 */
	const Vector3& GetPosition()const
	{
		return m_transform.GetPosition();
	};
	/** プレイヤーの回転取得関数*/
	const Quaternion& GetRotation()const
	{
		return m_rotation;
	}
	/** 掃除機に犬が引っ付いているかを設定する*/
	void SetIsDogStuck(bool isStuck)
	{
		m_isDogStuck = isStuck;
		/** 犬が離れたら押す力をリセットする*/
		if (!isStuck)
		{
			m_struggleForce = Vector3::Zero;
		}
	}

	/** 犬が暴れる力を設定(犬が引っ付いている間だけ有効)*/
	void SetStruggleForce(const Vector3& force)
	{
		m_struggleForce = force;
	}
	/** 吸引中かどうかを調べる関数*/
	bool IsSuctioning()const
	{
		return m_isSuctioning;
	}

private:
	/** 持っている掃除機*/
	VaccumCleaner* m_vaccumCleaner = nullptr;

	/** 掃除機を持つ位置(プレイヤーから見たオフセット)*/
	void UpdateVaccumCleaner();
	/** ステート管理*/
	void ManageState();
	/** アニメーション更新*/
	void PlayAnimation();
	/** 吸引状態の更新*/
	void UpdateSuctionState();
	private:
	/** プレイヤーのモデル*/
	ModelRender m_playerModelRender;
	/** プレイヤーのコントローラー*/
	CharacterController m_characterController;

	/** ポーズ*/
	Pause* m_pause = nullptr;
	/** カウントダウン*/
	CountDown* m_countdown = nullptr;
	/** プレイヤーの回転*/
	Quaternion m_rotation = Quaternion::Identity;
	/** プレイヤーの移動速度*/
	Vector3 m_moveSpeed = Vector3::Zero;
	/** サウンドマネージャー*/
	SoundManager* m_soundManager = nullptr;
	/** 掃除器が作動しているときのSE*/
	SoundSource* m_VacuumSE = nullptr;
	/** ステート*/
	uint8_t m_state = 0;
	enum enAnimationClip
	{
		enAnimaitonClip_Idle,
		enAnimationClip_Run,
		enAnimationClip_Num,
	};
	AnimationClip m_animationClips[enAnimationClip_Num];

	/** 吸引中かどうか*/
	bool m_isSuctioning = false;
	/**前フレームの吸引状態*/
	bool m_isPrevSuctioning = false;
	/**掃除機に犬が引っ付いているか*/
	bool m_isDogStuck = false;
	/** 犬が暴れてプレイヤーを押す力*/
	Vector3 m_struggleForce = Vector3::Zero;
};
