#include "stdafx.h"
#include "Cage.h"
#include"Pause/Pause.h"
#include"GameScene/LoadingScene.h"
#include"Source/Actor/Character/Dog/Dog.h"
#include"HeldTrashUI/HeldTrashUI.h"
namespace
{
	/** ファイルパス*/
	const char* FILEPATH = "Assets/modelData/Stage/Cage/Cage.tkm";
	/** ケージの上に出すUIファイルパス*/
	const char* UI_FILEPATH = "Assets/Sprite/CageUI/CageUI.dds";
	constexpr float ICON_W = 100.0f;
	constexpr float ICON_H = 100.0f;
	/** UIの上下移動の幅と速さ*/
	constexpr float ICON_MOVE_RANGE = 10.0f;
	constexpr float ICON_MOVE_SPEED = 5.0f;
	/** 大きさ*/
	const Vector3 SCALE = Vector3(1.0f, 1.0f,1.0f);
	/** 位置*/
	const Vector3 POS = Vector3(480.0f, 0.0f, 200.0f);
	/** 格納できる距離*/
	constexpr float CAGE_IN_DUST = 150.0f;
	/** ケージ内での犬の位置*/
	const Vector3 CAGE_IN_OFFSET = Vector3(0.0f, 30.0f, 0.0f);
	/** Aボタンを出す高さ*/
	constexpr float CAGE_BUTTON_OFFSET_Y = 150.0f;

}
bool Cage::Start()
{
	/** それぞれの情報を取得*/
	m_pause = FindGO<Pause>("pause");
	m_loadingScene= FindGO<LoadingScene>("loadingscene");
	m_dog = FindGO<Dog>("dog");
	m_heldTrashUI = FindGO<HeldTrashUI>("heldtrashui");
	m_uiSpriteRender.Init(UI_FILEPATH, ICON_W, ICON_H);
	/** ポジションを教える*/
	m_position = POS;
	m_modelRender.Init(FILEPATH);
	m_modelRender.SetPosition(m_position);
	m_modelRender.SetScale(SCALE);
	m_modelRender.Update();
	m_physicsStaticObject.CreateFromModel(
		m_modelRender.GetModel(),
		m_modelRender.GetModel().GetWorldMatrix()
	);

	return true;
}

void Cage::Update()
{
	m_modelRender.Update();
	/** ポーズ中は揺れの処理を止める*/
	if (m_pause != nullptr && m_pause->GetIsPause())
	{
		return;
	}
	/** UIを上下に揺らす処理*/
	ShakeUpDown();

}



bool Cage::IsInStoreRange(const Vector3& pos)const
{
	/** ケージまでの距離*/
	Vector3 diff = m_position - pos;
	/** Y軸は考慮しない*/
	diff.y = 0.0f;
	/** 距離がCAGE_IN_DUST以下だったらtrueになる*/
	return diff.Length() <= CAGE_IN_DUST;
}

void Cage::ShakeUpDown()
{
	m_uiTimer += g_gameTime->GetFrameDeltaTime();

	/** ケージの上の位置を画面座標に変換してから揺らす*/
	Vector2 screenPos;
	/***/
	g_camera3D->CalcScreenPositionFromWorldPosition(screenPos, GetButtonPosition());
	/** ゴミ箱の上に出しているUIと同じ速度で上下させる*/
	if (m_heldTrashUI != nullptr)
	{
		screenPos.y += m_heldTrashUI->GetBobOffsetY();
	}
	m_uiSpriteRender.SetPosition(Vector3(screenPos.x, screenPos.y, 0.0f));
	m_uiSpriteRender.Update();
}

Vector3 Cage::GetStorePosition()const
{

	return m_position + CAGE_IN_OFFSET;
}
Vector3 Cage::GetButtonPosition()const
{
	Vector3 pos = m_position;
	pos.y += CAGE_BUTTON_OFFSET_Y;
	return pos;
}

void Cage::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);

	/** Aボタン表示中、ポーズ中、フェード中はアイコンを描画しない*/
	if (m_isHideUI
		|| (m_pause != nullptr && m_pause->GetIsPause())
		|| (m_loadingScene != nullptr && !m_loadingScene->IsFadeFinished()))
	{
		return;
	}
	/** ケージにもう入っていたらUIの描画を止める*/
	if (m_dog->IsGetInCage())
	{
		return;
	}
	m_uiSpriteRender.Draw(rc);
}