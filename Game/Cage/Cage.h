#pragma once
class Pause;
class LoadingScene;
class Dog;
class HeldTrashUI;
class Cage : public IGameObject
{
public:
	Cage() {};
	~Cage() {};

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);
	/** ケージのゲッター*/
	const Vector3& GetPosition()const
	{
		return m_position;
	}
	/** 指定の位置がケージに格納できる範囲か*/
	bool IsInStoreRange(const Vector3& pos)const;
	/** 格納した犬を置く位置*/
	Vector3 GetStorePosition()const;
	/** Aボタンを出す位置(ケージの上)*/
	Vector3 GetButtonPosition()const;
	/** Aボタンが出ている間はケージの上に出しているUIを隠す関数*/
	void SetIsHideIcon(bool isHide) { m_isHideUI = isHide; }
	/** UIを上下に揺らす処理*/
	void ShakeUpDown();
private:
	ModelRender m_modelRender;
	PhysicsStaticObject m_physicsStaticObject;
	/** ポジション*/
	Vector3 m_position = Vector3::Zero;
	/** ケージの上に出すアイコンのスプライトレンダー*/
	SpriteRender m_uiSpriteRender;
	/** ポーズ*/
	Pause* m_pause = nullptr;
	/** ロード*/
	LoadingScene* m_loadingScene = nullptr;
	/** 犬*/
	Dog* m_dog = nullptr;
	/** ゴミ箱の上に出すUI*/
	HeldTrashUI* m_heldTrashUI = nullptr;
	float m_uiTimer = 0.0f;
	
	bool m_isHideUI = false;
};

