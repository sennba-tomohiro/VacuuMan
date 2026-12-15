#pragma once
#include"sound/SoundSource.h"
class Player;
class GameCamera;
class Stage;
class TrashManager;
class Dog;
class GameTimer;
class CleanRate;
class Pause;
class Score;
class TrashBox;
class HeldTrashUI;
class CountDown;
class Cage;
class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start()override;
	void Update()override;

	/** 1ステップずつ生成する。全部終わったらtrueを返す*/
	bool LoadStepByStep();
	/** ロード完了後にゲームを開始する関数*/
	void StartGame();
	/** BGMを一時停止して停止した場所からBGMを再生する関数*/
	void PauseGameBGM();
	void ResumeGameBGM();
	/** 分割ロードするためのenum*/
	enum class InitStep
	{
		Stage,
		Pause,
		CountDown,
		Player,
		GameCamera,
		Timer,
		Score,
		TrashManager,
		Dog,
		TrashBox,
		HeldTrashUI,
		Cage,
		CleanRate,
		Num
	};
	InitStep m_initStep = InitStep::Stage;

	/** ゲームが始まったかどうか*/
	bool m_isGameStart = false;

	/** プレイヤー */
	Player* m_player = nullptr;
	/** ゲームカメラ*/
	GameCamera* m_gameCamera = nullptr;

	/** ステージ*/
	Stage* m_stage = nullptr;

	/** トラッシュマネージャー*/
	TrashManager* m_trashManager = nullptr;

	/** ドッグ*/
	Dog* m_dog = nullptr;

	/** タイマー*/
	GameTimer* m_timer = nullptr;

	/** 達成率を表すUI*/
	CleanRate* m_cleanRate = nullptr;

	/** ポーズ*/
	Pause* m_pause = nullptr;
	/* インゲームBGM*/
	SoundSource* m_gameBGM = nullptr;
	/** スコア*/
	Score* m_score = nullptr;
	/** トラッシュボックス*/
	TrashBox* m_trashBox = nullptr;
	/** カウントダウン*/
	CountDown* m_countdown = nullptr;
	/** あとどれくらいごみを吸えるかのUI*/
	HeldTrashUI* m_heldTrashUI = nullptr;
	/** ケージ*/
	Cage* m_cage = nullptr;
	/**StartGame() が呼ばれたか*/
	bool m_isGameStarted = false;    

};

