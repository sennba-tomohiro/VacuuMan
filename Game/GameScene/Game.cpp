#include "stdafx.h"
#include "Game.h"
#include"Source/Actor/Character/Player/Player.h"
#include"GameCamera/GameCamera.h"
#include"Source/Actor/Stage/Stage.h"
#include"Source/Actor/Stage/TrashManager.h"
#include"Source/Actor/Character/Dog/Dog.h"
#include"GameTimer/GameTimer.h"
#include"CleanRate/CleanRate.h"
#include"SoundManager/SoundManager.h"
#include"Pause/Pause.h"
#include"Score/Score.h"
#include"TrashBox/TrashBox.h"
#include"HeldTrashUI/HeldTrashUI.h"
#include"CountDown/CountDown.h";
#include"Cage/Cage.h"

Game::Game()
{

}

Game::~Game()
{
	DeleteGO(m_player);
	DeleteGO(m_gameCamera);
	DeleteGO(m_stage);
	DeleteGO(m_trashManager);
	DeleteGO(m_dog);
	DeleteGO(m_timer);
	DeleteGO(m_cleanRate);
	DeleteGO(m_score);
	DeleteGO(m_trashBox);
	DeleteGO(m_heldTrashUI);
	DeleteGO(m_gameBGM);
	DeleteGO(m_countdown);
	DeleteGO(m_cage);
	if (m_pause != nullptr)
	{
		DeleteGO(m_pause);
	}
}
bool Game::Start()
{
	return true;
}

bool Game::LoadStepByStep()
{

	/** 分割でNewGOしてゲームの負荷を下げる*/
	switch (m_initStep)
	{
		/** ステージ*/
	case Game::InitStep::Stage:
		m_stage = NewGO<Stage>(0, "stage");
		m_initStep = InitStep::Pause;
		break;
		/** ポーズ*/
	case Game::InitStep::Pause:
		m_pause = NewGO<Pause>(0, "pause");
		/** ポーズはロード中に表示できないようにするために非アクティブにする*/
		m_pause->Deactivate();
		m_initStep = InitStep::CountDown;
		break;
	case Game::InitStep::CountDown:
		/** カウントダウン*/
		m_countdown = NewGO<CountDown>(0, "countdown");
		/** カウントダウンもロード中に表示しない*/
		m_countdown->Deactivate();
		m_initStep = InitStep::Player;
		break;
		/** プレイヤー*/
	case Game::InitStep::Player:
		m_player = NewGO<Player>(0, "player");
		/** ロード中に操作できないようにするために非アクティブにする*/
		m_player->Deactivate();
		m_initStep = InitStep::GameCamera;
		break;
		/** カメラ*/
	case Game::InitStep::GameCamera:
		m_gameCamera = NewGO<GameCamera>(0, "gamecamera");
		m_initStep = InitStep::Timer;
		break;
		/** タイマー*/
	case Game::InitStep::Timer:
		m_timer = NewGO<GameTimer>(0, "gametimer");
		/** ロード中に表示できないようにするために非アクティブにする*/
		m_timer->Deactivate();
		m_initStep = InitStep::Score;
		break;
		/** スコア*/
	case Game::InitStep::Score:
		m_score = NewGO<Score>(0, "score");
		/** ロード中に表示できないようにするために非アクティブにする*/
		m_score->Deactivate();
		m_initStep = InitStep::TrashManager;
		break;
		/** トラッシュマネージャー*/
	case Game::InitStep::TrashManager:
		if (m_trashManager == nullptr)
		{
			m_trashManager = NewGO<TrashManager>(0, "trashmanager");
			break;
		}
		if (m_trashManager->LoadStepByStep())
		{
			/** 分割生成が終わったらstepを次に進める*/
			m_initStep = InitStep::Dog;
		}
		break;
		/** 犬*/
	case Game::InitStep::Dog:
		m_dog = NewGO<Dog>(0, "dog");
		m_initStep = InitStep::TrashBox;
		break;
		/** トラッシュボックス*/
	case Game::InitStep::TrashBox:
		m_trashBox = NewGO<TrashBox>(0, "trashbox");
		m_initStep = InitStep::HeldTrashUI;
		break;
		/** 持っているごみの数が分かるUI*/
	case Game::InitStep::HeldTrashUI:
		m_heldTrashUI = NewGO<HeldTrashUI>(0, "heldtrashui");
		/** ロード中に表示できないようにするために非アクティブにする*/
		m_heldTrashUI->Deactivate();
		m_initStep = InitStep::Cage;
		break;
		/** ケージ*/
	case Game::InitStep::Cage:
		m_cage = NewGO<Cage>(0, "cage");
		m_initStep = InitStep::CleanRate;
		break;
		/** 達成率*/
	case Game::InitStep::CleanRate:
		m_cleanRate = NewGO<CleanRate>(0, "cleanrate");
		/** ロード中に表示できないようにするために非アクティブにする*/
		m_cleanRate->Deactivate();
		m_initStep = InitStep::Num;
		break;
	
	case Game::InitStep::Num:
		break;
	}
	return m_initStep == InitStep::Num;
}

void Game::StartGame()
{
/** ゲームが始まったらポーズをアクティブにする*/
	if(m_pause)
	{
		m_pause->Activate();
	}
	/** 非表示にしていたタイマーを表示にする*/
	if (m_timer)
	{
		m_timer->Activate();
	}
	/** 非表示にしていた達成率を表示にする*/
	if (m_cleanRate)
	{
		m_cleanRate->Activate();
	}

	/** 非表示にしていたスコアを表示にする*/
	if (m_score)
	{
		m_score->Activate();
	}

	/** 非表示にしていた持っているごみの数が分かるUIを表示にする*/
	if (m_heldTrashUI)
	{
		m_heldTrashUI->Activate();
	}
	/** プレイヤーをアクティブにする*/
	if (m_player)
	{
		m_player->Activate();
	}
	/** カウントダウンをアクティブにする*/
	if (m_countdown)
	{
		m_countdown->Activate();
	}

	/** BGMはロード完了後に鳴らす*/
	SoundManager* sm = FindGO<SoundManager>("soundmanager");
	m_gameBGM = sm->PlayingBGM(SoundBGM::enInGameBGM, true);
}
void Game::PauseGameBGM()
{
	SoundManager* sm = FindGO<SoundManager>("soundmanager");
	if (sm && m_gameBGM) { sm->PauseBGM(m_gameBGM); }
}
void Game::ResumeGameBGM()
{
	SoundManager* sm = FindGO<SoundManager>("soundmanager");
	if (sm && m_gameBGM) { sm->ResumeBGM(m_gameBGM); }
}
void Game::Update()
{
	
}

