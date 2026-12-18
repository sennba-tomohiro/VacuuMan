#pragma once
#include"Source/Actor/Character/Character.h"
#include<vector>
#include<array>
class FakeTrash;
class CountDown;
class Player;
class Cage;
class Pause;
class SoundManager;
class VacuumCleaner;
class TrashManager;
class Dog : public Character
{
public:
	Dog() {};
	~Dog();

public:
	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	void SetPosition(const Vector3& pos)
	{
		m_position = pos;
	}

	/** 犬がケージに入っているかを取得する関数*/
	bool IsGetInCage()const
	{
		return m_isCaged;
	}

private:
	/** 落としたごみを全て覚えておくための配列*/
	std::vector<FakeTrash*>m_fakeTrashList;
	/** 移動*/
	void Move()override;
	/** 回転*/
	void Rotation()override;
	/** 新しいランダムな目標地点を決める*/
	void DecideNextTarget();
	/** 範囲内のランダムなfloat値を返す*/
	float RandomRange(float minValue, float maxValue);
	/** アニメーション再生*/
	void PlayAnimation();
	/** ステート管理*/
	void ManageState();
	/** 偽ゴミを落とす処理*/
	void DropFakeTrash();
	/** 走っている間に行って間隔でゴミを落とす処理*/
	void UpdateDropFakeTrash();
	/** 区画をランダムに移動する処理*/
	void ShuffleAreaRandom();
	/** 掃除機の吸引が犬に当たったか調べる関数*/
	void CheckSuctionDog();
	/** Aボタンの表示位置を犬の頭上に合わせる*/
	void UpdateAButtonSprite();
	/**犬を抱えている間の処理*/
	void UpdateCarried();
	/** ケージに入れられる状態か調べて、Aボタンで格納する関数*/
	void CheckPutInCage();
	/** 吸い込まれた偽ゴミをリストから外して削除する*/
	void RemoveAbsorbedFakeTrash();
	/** 区画をめぐる順番(これは4個で固定なのでarrayを使う)*/
	std::array<int, 4> m_areaRandom = { 0,1,2,3 };

	/** 指定のX,Zかの真上からレイを飛ばして、床かどうかを調べる*/
	bool IsFloorOnly(float x, float z)const;
	/** 目標地点として使えるか(周囲も含めて家具が無いかどうか)*/
	bool IsFreeFloor(float x, float z)const;
	/** 次に向かう順番の位置(終わった後もまたランダムにそれぞれの区画に向かうので4になる*/
	int m_areaRandomIndex = 4;
	/**直前に向かったエリア(シャッフル後に同じエリアが出ないようにする)*/
	int m_lastArea = -1;

private:
	ModelRender m_modelRender;
	/** 現在の位置*/
	Vector3 m_position = Vector3::Zero;
	/** 目標地点*/
	Vector3 m_tagetPos = Vector3::Zero;
	/** キャラコンに渡す移動速度*/
	Vector3 m_moveSpeed = Vector3::Zero;
	/** 進行方向*/
	Vector3 m_moveDir = Vector3::Zero;
	/** 回転*/
	Quaternion m_rotation = Quaternion::Identity;
	/** カウントダウン*/
	CountDown* m_countdown = nullptr;
	/** プレイヤー*/
	Player* m_player = nullptr;
	/** ケージ*/
	Cage* m_cage = nullptr;
	/** ポーズ*/
	Pause* m_pause = nullptr;
	/** 掃除機*/
	VacuumCleaner* m_vacuumCleaner = nullptr;
	/** トラッシュマネージャー*/
	TrashManager* m_trashManager = nullptr;
	/** サウンドマネージャー*/
	SoundManager* m_soundManager = nullptr;
	/** ケージに格納する時のSE*/
	SoundSource* m_inCageSE = nullptr;
    /** 犬を持ち上げたときのSE*/
	SoundSource* m_catchDogSE = nullptr;
	/** 持ち上げた時の犬が暴れているときのSE*/
	SoundSource* m_cryDogSE = nullptr;
	/**Aボタンの画像*/
	SpriteRender m_aButtonSpriteRender;
	/** Aボタンを出すか*/
	bool m_iscanPickUp = false;
	/** 抱えられている最中か*/
	bool m_isCarried = false;
	/** ケージに入ったか*/
	bool m_isCaged = false;
	/** ケージに入れられる状態かどうか*/
	bool m_iscanPutInCage = false;
	/** ポーズで鳴き声を一時停止しているか*/
	bool m_isCrySEPaused = false;
	/** 抱えられている間の経過時間*/
	float m_carryTimer = 0.0f;

	/** 到着後の待機時間*/
	float m_waitTimer = 0.0f;
	/** 次にゴミを落とすまでのタイマー*/
	float m_DropTimer = 0.0f;
	/** 引っかかっている時間*/
	float m_stuckTimer = 0.0f;
	/** 犬用Aボタンを描画するかどうか*/
	/** 犬用Aボタンの上下移動の経過時間*/
	float m_abuttanTimer = 0.0f;
	/** 現在のステート*/
	uint8_t m_state = 0;
	enum EnAnimationClip
	{
		enAnimationClip_Idle,
		enAnimatioinClip_Run,
		enAnimationClip_Num,
	};
	AnimationClip m_animationClips[enAnimationClip_Num];
};

