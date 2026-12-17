#pragma once
class Player;
class VaccumCleaner;
class Pause;
class FakeTrash : public IGameObject
{
public:
	FakeTrash() {};
	~FakeTrash() {};

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

	void SetPosition(const Vector3& pos)
	{
		m_position = pos;
		m_modelRender.SetPosition(m_position);
		m_modelRender.Update();
	}

	const Vector3& GetPosition()const
	{
		return m_position;
	}
	
	/** 掃除器に偽ゴミが吸い込まれたかどうか*/
	bool IsAbsorbed()const
	{
		return m_isAbsorbed;
	}
private:
	/** 掃除機の吸引を受ける処理*/
	void UpdateSuction();
private:
	ModelRender m_modelRender;
	/** ゴミの位置*/
	Vector3 m_position = Vector3::Zero;
	/** プレイヤー*/
	Player* m_player = nullptr;
	/** 掃除機*/
	VaccumCleaner* m_vaccumCleaner = nullptr;
	/** ポーズ*/
	Pause* m_pause = nullptr;
	/** 吸い込まれた後は何もしない・描画しない*/
	bool m_isAbsorbed = false;
};

