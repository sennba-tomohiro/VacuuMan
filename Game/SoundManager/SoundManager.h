#pragma once
#include"sound/SoundSource.h"
enum SoundBGM
{
	/** タイトルBGM*/
	enTitleBGM,
	/** インゲームBGM*/
	enInGameBGM,
	/**ロードBGM*/
	enLoadBGM,

	enBGMNum
};

enum SoundSE
{
	/** 犬を捕まえたときのSE*/
	enCatchDogSE,
	/**選択SE*/
	enChoiceSE,
	/** カウントダウンSE*/
	enCountDownSE,
	/** 犬を抱えているときの犬のSE*/
	enCryDogSE,
	/** Game開始SE*/
	enGameStartSE,
	/** ケージに格納する際のSE*/
	enInCageSE,
	/** ポーズに入るときのSE*/
	enStartPauseSE,
	/** 吸い込みが完了した時のSE*/
	enSuctionSE,
	/**掃除機で吸い込むときのSE */
	enVacuumSE,
	/** ゴミを捨てるときのSE*/
	enTrashDustSE,
	enSENum,
};


/** サウンドマネージャークラス */
class SoundManager : public IGameObject
{
public:
	SoundManager();
	~SoundManager();
	void Update()override;

	/** BGMを再生する関数 */
	SoundSource* PlayingBGM(SoundBGM number, bool isLoop = true);

	SoundSource* PlayingSE(SoundSE number, bool isLoop = true);

	/** BGMを停止して削除する関数*/
	void StopBGM(SoundSource * bgm);
	/** SEを停止して削除する関数*/
	void StopSE(SoundSource* se);
	/** ポーズ中にBGMを止めてPauseを抜けたら止めていたBGMを再生する関数*/
	void PauseBGM(SoundSource* bgm);
	void ResumeBGM(SoundSource* bgm);
public:
	/** BGMの音量 */
	float m_bgmVolume = 0.5f;

	/** seを再生する変数*/
	float m_seVolume = 0.5f;
	/** BGMの数 */
	uint8_t m_bgmCount = 0;

	/** 今鳴っているBGM*/
	SoundSource* m_nowBGM = nullptr;
	/** 今鳴っているSE*/
	SoundSource* m_nowSE = nullptr;
	/** SEの数 */
	uint8_t m_seCount = 0;
};

