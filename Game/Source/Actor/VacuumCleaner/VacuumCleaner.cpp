#include "stdafx.h"
#include "VacuumCleaner.h"
#include"EffectManager/EffectManager.h"

namespace
{
	/** ファイルパス*/
	const char* FILEPATH = "Assets/modelData/VaccumCleaner/VaccumCleaner.tkm";
	Vector3 SCALE = Vector3(1.0f, 1.0f, 1.0f);
	/** 吸い込みエフェクトの大きさ*/
	const Vector3 SUCTIOM_EFFECT_SCALE = Vector3(20.0f, 10.0f, 20.0f);
	/** 故障している時間*/
	constexpr float BREAK_TIME = 5.0f;
}

VacuumCleaner::~VacuumCleaner()
{
	StopSuction();
}
bool VacuumCleaner::Start()
{
	m_modelRender.Init(FILEPATH);
	m_modelRender.SetScale(SCALE);
	m_modelRender.Update();

	
	return true;
}


void VacuumCleaner::StartSuction()
{
	if(m_isSucking || IsBroken())
	{
		return;
	}
	/** 吸い込みエフェクトを生成*/
	m_vacuumEffect = NewGO<EffectEmitter>(0, "vaccumsuction");
	m_vacuumEffect->Init(static_cast<int>(EffectID::EffectID_VaccumSuction));
	m_vacuumEffect->SetScale(SUCTIOM_EFFECT_SCALE);
	m_vacuumEffect->SetPosition(GetSuctionPosition());
	m_vacuumEffect->SetRotation(m_rotation);
	m_vacuumEffect->Play();
	m_vacuumEffect->Update();
	m_isSucking = true;
}

void VacuumCleaner::StopSuction()
{
	if (m_vacuumEffect != nullptr)
	{
		if (!m_vacuumEffect->IsDead())
		{
			m_vacuumEffect->Stop();
			
		}
		m_vacuumEffect = nullptr;
	}
	m_isSucking = false;
}


void VacuumCleaner::UpdateSuctionEffect()
{
	if (m_vacuumEffect == nullptr)
	{
		return;
	}

	/** エフェクトが勝手に消えていたら状態をもとに戻す*/
	if (m_vacuumEffect->IsDead())
	{
		m_vacuumEffect = nullptr;
		m_isSucking = false;
		return;
	}
	m_vacuumEffect->SetPosition(GetSuctionPosition());
	m_vacuumEffect->SetRotation(m_rotation);
}

void VacuumCleaner::Update()
{
	UpdateBreak();
	/** ポジションの更新*/
	m_modelRender.SetPosition(m_position);
	/** 回転の更新*/
	m_modelRender.SetRotation(m_rotation);

	/** モデルの更新*/
	m_modelRender.Update();
	/** 吸い込みエフェクトの更新*/
	UpdateSuctionEffect();

}

Vector3 VacuumCleaner::GetSuctionPosition()const
{
	Vector3 offset = m_nozzleOffset;
	/** 掃除機の向きに合わせて回転させる*/
	m_rotation.Apply(offset);
	/** 掃除機の位置を足す*/
	return m_position + offset;
}



Vector3 VacuumCleaner::GetSuctionDirection()const
{
	/** Z方向(奥方向に吸い込む)*/
	Vector3 dir = Vector3(0.0f, 0.0f, 1.0f);
	m_rotation.Apply(dir);
	return dir;
}

void VacuumCleaner::Break()
{
	m_breakTimer = BREAK_TIME;
	/** 吸い込みエフェクトを止める(故障中に吸っている見た目にならないように)*/
	StopSuction();
}

void VacuumCleaner::UpdateBreak()
{
	if (m_breakTimer <= 0.0f)
	{
		return;
	}
	m_breakTimer -= g_gameTime->GetFrameDeltaTime();
	if (m_breakTimer < 0.0f)
	{
		m_breakTimer = 0.0f;
	}
}
void VacuumCleaner::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
