#include "stdafx.h"
#include "FakeTrash.h"
#include"Source/Actor/Character/Player/Player.h"
#include"Source/Actor/VaccumCleaner/VaccumCleaner.h"
#include"Pause/Pause.h"
namespace
{
	/** ファイルパス*/
	const char* FILEPATH = "Assets/modelData/FakeTrash/FakeTrash_Feces.tkm";
	/** 大きさ設定*/
	const Vector3 SCALE = Vector3(1.0f, 1.0f, 1.0f);

	/** 吸引関連*/
	/** 吸引できる範囲*/
	constexpr float SUCTION_RANGE = 150.0f;
	/** 吸引できる角度*/
	constexpr float SUCTION_HALF_ANGLE_DEG = 60.0f;
	/** 吸収したとみなす範囲*/
	constexpr float ABSORB_DISTANCE = 40.0f;
	/** 吸い込む最低速度と最高速度*/
	constexpr float SUCTION_SPEED_MIN = 100.0f;
	constexpr float SUCTION_SPEED_MAX = 200.0f;
}
bool FakeTrash::Start()
{
	/** それぞれの情報を取得*/
	m_player = FindGO<Player>("player");
	m_pause = FindGO<Pause>("pause");
	/** 初期化*/
	m_modelRender.Init(FILEPATH);
	m_modelRender.SetScale(SCALE);
	m_modelRender.SetPosition(m_position);
	m_modelRender.Update();
	return true;
}


void FakeTrash::Update()
{
	if (m_isAbsorbed)
	{
		return;
	}
	/** ポーズ中は処理を止める*/
	if (m_pause != nullptr && m_pause->GetIsPause())
	{
		return;
	}
	UpdateSuction();
}

void FakeTrash::UpdateSuction()
{
	/** 必要なオブジェクトたちを見つける*/
	if (m_vaccumCleaner == nullptr)
	{
		m_vaccumCleaner = FindGO<VaccumCleaner>("vaccumcleaner");
	}
	if (m_player == nullptr || m_vaccumCleaner == nullptr)
	{
		return;
	}
	/** 吸引していない、または故障中なら何も起きない*/
	if (!m_player->IsSuctioning() || m_vaccumCleaner->IsBroken())
	{
		return;
	}

	const Vector3 nozzlePos = m_vaccumCleaner->GetSuctionPosition();
	const Vector3 suctionDir = m_vaccumCleaner->GetSuctionDirection();
	const Vector3 toFake = m_position - nozzlePos;
	const float distance = toFake.Length();

	/** 吸い込み完了 = 掃除機故障*/
	if (distance <= ABSORB_DISTANCE)
	{
		m_isAbsorbed = true;
		m_vaccumCleaner->Break();
		/** 故障SEを鳴らす場合はここに書く*/
		return;
	}

	/** 範囲外なら何もしない*/
	if (distance > SUCTION_RANGE)
	{
		return;
	}
	Vector3 dir = toFake;
	dir.Normalize();
	if (dir.Dot(suctionDir) < cosf(Math::DegToRad(SUCTION_HALF_ANGLE_DEG)))
	{
		return;
	}

	/** 範囲内なら引き寄せる(近いほど速い)*/
	const float rate = 1.0f - (distance / SUCTION_RANGE);
	const float speed = SUCTION_SPEED_MIN + (SUCTION_SPEED_MAX - SUCTION_SPEED_MIN) * rate;
	Vector3 moveDir = nozzlePos - m_position;
	moveDir.Normalize();
	SetPosition(m_position + moveDir * speed * g_gameTime->GetFrameDeltaTime());
}

void FakeTrash::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}