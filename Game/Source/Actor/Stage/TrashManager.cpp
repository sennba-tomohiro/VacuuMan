#include "stdafx.h"
#include "TrashManager.h"
#include"Source/Actor/VacuumCleaner/VacuumCleaner.h"
#include"Stage.h"
#include"Source/Actor/Character/Player/Player.h"
#include"Score/Score.h"
#include"SoundManager/SoundManager.h"

namespace
{
	/** ゴミの全体量*/
	const int TRASH_COUNT = 60;

	/** 床の範囲*/
	/** Xの最大範囲と最小範囲*/
	constexpr float FLOOR_MIN_X = -500.0f;
	constexpr float FLOOR_MAX_X = 350.0f;
	/** Xの最大範囲と最小範囲*/
	constexpr float FLOOR_MIN_Z = 0.0f;
	constexpr float FLOOR_MAX_Z = 1000.0f;
	/** Yの範囲*/
	constexpr float FLOOR_Y_MIN = -15.0f;
	constexpr float FLOOR_Y_MAX = 8.0f;

	/** ゴミの半径(	ゴミの周囲に家具が無いかを調べるときに使う)*/
	constexpr float TRASH_RADIUS = 20.0f;
	/** エフェクトの中心*/
	constexpr float DIVIDE_X = -20.0f;
	constexpr float DIVIDE_Z = 400.0f; 

	/** 分割線からゴミを離す距離*/
	constexpr float DIVIDE_MARGIN = 40.0f;

	/** XとZの区画を表す入れ物*/
	struct AreaInfo
	{
		/** 区画のX座標の最小値*/
		float minX;
		/** 区画のX座標の最大値*/
		float maxX;
		/** 区画のZ座標の最小値*/
		float minZ;
		/** 区画のZ座標の最大値*/
		float maxZ;
	};

	/** 区画の範囲情報*/
	constexpr AreaInfo AREA_RANGES[] =
	{
		/** 左上*/
		/** X = -500～-70,Z = 450～1000*/
		{ FLOOR_MIN_X, DIVIDE_X -DIVIDE_MARGIN, DIVIDE_Z + DIVIDE_MARGIN, FLOOR_MAX_Z },
		/** 右上*/
		/** X = 30～350,Z = 450～1000*/
		{ DIVIDE_X + DIVIDE_MARGIN, FLOOR_MAX_X, DIVIDE_Z + DIVIDE_MARGIN, FLOOR_MAX_Z },
		/** 左下*/
		/** X = -480～-30,Z = 0～450*/
		{ FLOOR_MIN_X,DIVIDE_X - DIVIDE_MARGIN, FLOOR_MIN_Z, DIVIDE_Z - DIVIDE_MARGIN },
		/** 右下*/
		/** X = 30～350,Z = 0～450*/
		{ DIVIDE_X + DIVIDE_MARGIN, FLOOR_MAX_X, FLOOR_MIN_Z, DIVIDE_Z - DIVIDE_MARGIN }
	};

	/** 確保エフェクトの区画ごとの調整*/
	struct SecureEffectInfo
	{
		/** 区画中心からのずらし量*/
		float offsetX;
		float offsetZ;
		/** エフェクトの大きさ*/
		float scaleX;
		float scaleZ;
	};
	/** 確保エフェクトを出す位置*/
	constexpr SecureEffectInfo SECURE_EFFECT_INFOS[] =
	{
		/** 左上*/
		{ -30.0f,-40.0f,100.0f,100.0f },
		/** 右上*/
		{ 60.0f,-40.0f,100.0f,100.0f },
		/** 左下*/
		{ -30.0f,-40.0f,100.0f,100.0f },
		/** 右下*/
		{ 60.0f,-40.0f,100.0f,100.0f },
	};

	/** 分割エフェクトの区画ごとの調整*/
	struct DivisionEffectInfo
	{
		/** 区画中心からのずらし量*/
		float offsetX;
		float offsetZ;
		/** エフェクトの大きさ*/
		float scaleX;
		float scaleZ;
	};
	constexpr DivisionEffectInfo DIVISION_EFFECT_INFOS[] =
	{
		/** 左上*/
		{ -40.0f,-20.0f,53.0f,60.0f },
		/** 右上*/
		{ -30.0f,-20.0f,53.0f,60.0f },
		/** 左下*/
		{ -40.0f,-20.0f,53.0f,60.0f },
		/** 右下*/
		{ -20.0f,-20.0f,53.0f,60.0f }
	};

	/** 確保エフェクトのY方向の大きさ*/
	constexpr float SECURE_EFFECT_SCALE_Y = 70.0f;
	/** 区画ごとに出すゴミの種類*/
	const  std::vector<EnTrashType> AREA_TRASH_TYPES[] =
	{
		/** 左上(ペットボトル、飲料缶、食品缶)*/
		{ EnTrashType::enBottle, EnTrashType::enDrinkCan, EnTrashType::enFoodCan },
		/** 右上(箱、ピザ箱)*/
		{ EnTrashType::enBox,EnTrashType::enPizzaBox },
		/** 左下(ペットボトル、飲料缶、食品缶)*/
		{ EnTrashType::enBottle, EnTrashType::enDrinkCan,EnTrashType::enFoodCan },
		/** 右下(箱、ピザ箱)*/
		{ EnTrashType::enBox, EnTrashType::enPizzaBox,}
	};

	/** ゴミの種類ごとのスコア*/
	/** ペットボトル*/
	constexpr int SCORE_BOTTLE = 100;
	/** 飲料缶*/
	constexpr int  SCORE_DRINK_CAN = 100;
	/** 食品缶*/
	constexpr int SCORE_FOOD_CAN = 100;
	/** ピザ箱*/
	constexpr int SCORE_PIZZA_BOX= 400;
	/**段ボール*/
	constexpr int SCORE_BOX = 500;

	/** 1個のゴミに対する座標の抽選やり直し上限*/
	constexpr int MAX_RETRY = 100;

	/** レイの開始高さ(家具より高く、天井より低くする)*/
	constexpr float RAY_TOP_Y = 300.0f;


	/** ゴミ同士の距離制限*/
	constexpr float TRASH_MIN_DISTANCE = 50.0f;
	/** 吸引関連*/
	/* 吸引が届く距離**/
	constexpr float SUCTION_RANGE = 150.0f;
	/** 吸引の扇形の半角(度)*/
	constexpr float SUCTION_HALF_ANGLE_DEG = 60.0f;
	/** この距離まで近づいたら吸い込み完了*/
	constexpr float ABSORB_DISTANCE = 40.0f;
	/** 吸い寄せ速度(遠い時と近い時)*/
	constexpr float SUCTION_SPEED_MIN = 100.0f;
	constexpr float SUCTION_SPEED_MAX = 200.0f;
}

TrashManager::TrashManager()
{

}


TrashManager::~TrashManager()
{
	/** 吸い込まれずに残っているゴミを全て削除*/
	for (TrashEntry&entry : m_trashList)
	{
		DeleteGO(entry.trash);
	}
	m_trashList.clear();
}


bool TrashManager::IsFloorOnly(float x, float z,float &outY)const
{
	/** 家具より高い空中からレイを打つ*/
	Vector3 start(x, RAY_TOP_Y, z);
	/** 床に当てるために少し下までレイを伸ばすために-10している*/
	Vector3 end(x, FLOOR_Y_MIN - 10.0f, z);

	Vector3 hitPos;
	/** ここでレイを飛ばす*/
	if (!PhysicsWorld::GetInstance()->RayTest(start, end, hitPos))
	{
		/** レイが何にも当たらない = 床のコリジョンがない場所だからゴミを置かない*/
		return false;
	}
	outY = hitPos.y;
	/** 最初に当たった点が床～カーペットの高さなら、上には何もない*/
	return hitPos.y >= FLOOR_Y_MIN && hitPos.y <= FLOOR_Y_MAX;
	
}

bool TrashManager::SpawnTrash(EnArea area)
{
	/** static_castをつけてenum classを整数に変換*/
	const int index = static_cast<int>(area);
	/** 区画の範囲情報を取得*/
	/** 配列の要素をコピー無しで別名で受け取るために「&」をつける*/
	const AreaInfo &range = AREA_RANGES[index];

	/** この区画に配置するゴミの種類*/
	const std::vector<EnTrashType>& types = AREA_TRASH_TYPES[index];
	/**uniform_real_distributionは指定した範囲から偏りなく少数を引くための部品 */
	std::uniform_real_distribution<float>rx(range.minX, range.maxX);
	std::uniform_real_distribution<float>rz(range.minZ, range.maxZ);
	/** この区画だけ範囲で乱数を出す*/
	/** types.sizeはsize_t（符号なしの整数)を返してしまうのでstatic_castでintに変換してから使う*/
	std::uniform_int_distribution<int>rt(0, static_cast<int>(types.size()) - 1);

	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;

	bool found = false;
	/** 床のみの座標が出るまで引き直し*/
	for (int retry = 0; retry < MAX_RETRY; retry++)
	{
		x = rx(m_random);
		z = rz(m_random);
		if (CanPlaceTrash(x, z, y) && IsFarFromOtherTrash(x, z)	)
		{
			found = true;
			break;
		}
	}

	/** 置ける場所が見つからなければ、ゴミを出さない*/
	if (!found)
	{
		return false;
	}

	Trash* trash = NewGO<Trash>(0, "trash");
	/** ゴミの種類と位置を記録*/
	trash->Setup(types[rt(m_random)], Vector3(x, y, z));

	/** ゴミと区画をペアで記録し、区画の残り数を増やす*/
	m_trashList.push_back({ trash, area });
	m_areaTrashCount[index]++;
	m_totalCleanPoint += trash->GetCleanPoint();
	return true;

}

bool TrashManager::Start()
{
	m_soundManager = FindGO<SoundManager>("soundmanager");
	m_score = FindGO<Score>("score");
	/** 乱数のもとになるシード値を設定する*/
	m_random.seed(std::random_device{}());
	/** ゴミを分割で生成するためにスタートでフラグをオンにする*/
	m_isStarted = true;
	return true;
}

bool TrashManager::CanPlaceTrash(float x, float z,float&outY)const
{
	/** 中心と上下左右の5点が全て床のみならOK*/
	const float r = TRASH_RADIUS;
	float dummy = 0.0f;
	return IsFloorOnly(x, z,outY)
		&& IsFloorOnly(x + r, z,dummy)
		&& IsFloorOnly(x - r, z,dummy)
		&& IsFloorOnly(x, z + r,dummy)
		&& IsFloorOnly(x, z - r,dummy);
}

bool TrashManager::IsFarFromOtherTrash(float x, float z)const
{
	/** ゴミ同士の距離制限*/
	const float minDistance = TRASH_MIN_DISTANCE;
	for (const TrashEntry& entry : m_trashList)
	{
		const Vector3 pos = entry.trash->GetPosition();
		/**既存のゴミの位置と、新しい候補位置との X方向の差 と Z方向の差 を求める*/
		const float dx = pos.x - x;
		const float dz = pos.z - z;
		const float distanceSq = dx * dx + dz * dz;
		/**distanceSq(距離の2乗)が小さければfalseを返す */
		if (distanceSq < minDistance * minDistance)
		{
			return false;
		}
	}
	return true;
}


void TrashManager::Update()
{
	UpdateSuction();
}

void TrashManager::UpdateSuction()
{
	VacuumCleaner* vaccum = FindGO<VacuumCleaner>("vacuumcleaner");
	if (vaccum == nullptr)
	{
		return;
	}
	/**故障中だったらごみを吸えないようにする*/
	if (vaccum->IsBroken())
	{
		return;
	}
	/** プレイヤーがいる場所に分割エフェクトを表示するために情報を取得する*/
	Stage* stage = FindGO<Stage>("stage");
	Player* player = FindGO<Player>("player");
	if (stage != nullptr&&player!=nullptr)
	{
		const Vector3 PlayerPos = player->GetPosition();
		const int areaindex = static_cast<int>(GetPlayerArea(PlayerPos));
		const DivisionEffectInfo& info = DIVISION_EFFECT_INFOS[areaindex];
		stage->ShowStageDivisionEffect(
			areaindex,
			Vector3(info.offsetX, 0.0f, info.offsetZ),
			Vector3(info.scaleX, SECURE_EFFECT_SCALE_Y, info.scaleZ));
	}
	/** 吸引状態(エフェクトが出ていない状態)じゃなければゴミを吸えないようにする*/
	if (player==nullptr||!player->IsSuctioning())
	{
		return;
	}
	/** ゴミの所持数がMax(10以上)になっていたらごみを吸えないようにする*/
	if (IsHeldMax())
	{
		return;
	}
	/** 掃除機に吸い込み口の位置と向きを教えてもらう*/
	const Vector3 nozzlePos = vaccum->GetSuctionPosition();
	const Vector3 suctionDir = vaccum->GetSuctionDirection();
	float dt = g_gameTime->GetFrameDeltaTime();

	for (auto it = m_trashList.begin(); it != m_trashList.end();)
	{
		/** ゴミと距離を求める*/
		Trash* trash = it->trash;
		const Vector3 toTrash = trash->GetPosition() - nozzlePos;
		const float distance = toTrash.Length();

		/** 吸い込み完了*/
		/** ゴミとの距離が40以下になったら*/
		if (distance <= ABSORB_DISTANCE)
		{
			if (m_soundManager != nullptr)
			{
				m_SuctionSE = m_soundManager->PlayingSE(enSuctionSE, false);
			}
			/** 達成率・スコアは捨てた時に反映するので、所持リストに入れる*/
			m_heldTrashList.push_back({ trash->GetTrashType(),trash->GetCleanPoint()});

			/** erase後はitが無効になるので先に区画を取り出す*/
			const EnArea area = it->area;
			const int areaIndex = static_cast<int>(area);
			DeleteGO(trash);
			it = m_trashList.erase(it);
			

			/** 区画のゴミ数を減らして、0になったら確保を通知する*/
			m_areaTrashCount[areaIndex]--;
			if (m_areaTrashCount[areaIndex] == 0)
			{
				NotifyAreaSecured(area);
			}
			continue;
		}
		/** 範囲内なら引き寄せる*/
		if (IsInSuctionRange(toTrash, distance, suctionDir))
		{
			const float speed = CalcSuctionSpeed(distance);
			PullTrash(trash, nozzlePos, speed, dt);
		}
		++it;
	}
}



int TrashManager::GetTrashScore(EnTrashType type)const
{
	switch (type)
	{
	case EnTrashType::enBottle:
		return SCORE_BOTTLE;
		break;
	case EnTrashType::enDrinkCan:
		return SCORE_DRINK_CAN;
		break;
	case EnTrashType::enFoodCan:
		return SCORE_FOOD_CAN;
		break;
	case EnTrashType::enPizzaBox:
		return SCORE_PIZZA_BOX;
		break;
	case EnTrashType::enBox:
		return SCORE_BOX;
		break;
	case EnTrashType::enNum:
		return 0;
		break;
	default:
		return 0;
		break;
	}
}


bool TrashManager::LoadStepByStep()
{
	/** Startが終わるまで待つ*/
	if (!m_isStarted)
	{
		return false;
	}
	/** 1フレームに作る量*/
	constexpr int SPAWN_PER_FRAME = 2;
	/** 1フレームに作る量だけ繰り返す*/
	for (int n = 0; n < SPAWN_PER_FRAME&&m_spawnIndex < TRASH_COUNT; n++,m_spawnIndex++)
	{
		SpawnTrash(static_cast<EnArea>(m_spawnIndex % AREA_NUM));
	}
	return m_spawnIndex >= TRASH_COUNT;
}
TrashManager::EnArea TrashManager::GetPlayerArea(const Vector3& playerPos)const
{
	/** Xが0以上だったら右側にエフェクトを切り替える*/
	const bool isRight = playerPos.x >= DIVIDE_X;
	/** Zが400以上だったら右側にエフェクトを切り替える*/
	const bool isUpper = playerPos.z >= DIVIDE_Z;
	/** プレイヤーが右側にいたら上か下かを判定する*/
	if (isUpper)
	{
		return isRight ? EnArea::enUpperRight : EnArea::enUpperLeft;
	}
	return isRight ? EnArea::enLowerRight : EnArea::enLowerLeft;
	
	
}

void TrashManager::NotifyAreaSecured(EnArea area)
{
	Stage* stage = FindGO<Stage>("stage");
	if (stage == nullptr)
	{
		return;
	}
	/** 区画の番号を取得*/
	const int index = static_cast<int>(area);
	/** 区画の範囲情報の取得*/
	const AreaInfo& range = AREA_RANGES[index];
	/** そのエフェクトのそれぞれの位置情報の取得*/
	const SecureEffectInfo& info = SECURE_EFFECT_INFOS[index];

	/** 区画の中心を計算*/
	const Vector3 center(
		(range.minX + range.maxX) * 0.5f + info.offsetX,
		0.0f,
		(range.minZ + range.maxZ) * 0.5f+ info.offsetZ
		);
	/** エフェクトのスケールを設定*/
	const Vector3 scale(info.scaleX, SECURE_EFFECT_SCALE_Y, info.scaleZ);
	stage->PlayStageSecureEffect(center,scale);
}

bool TrashManager::IsPlayerInErea(const Vector3& playerPos)const
{
	/** 分割エフェクトはプレイヤーがいる場所に表示*/
	return playerPos.x >= DIVIDE_X && playerPos.z >= DIVIDE_Z;
}

bool TrashManager::IsInSuctionRange(const Vector3& toTrash, float distance, const Vector3& suctionDir)const
{
	/** 距離チェック*/
	if (distance > SUCTION_RANGE)
	{
		return false;
	}

	/** 角度チェック*/
	/** ノズルからゴミへの矢印で長さは距離そのもの*/
	Vector3 toTrashDir = toTrash;
	/** 長さを1にそろえる*/
	toTrashDir.Normalize();
	/** cosfはラジアンを受け取る*/
	const float cosLimit = cosf(Math::DegToRad(SUCTION_HALF_ANGLE_DEG));
	return toTrashDir.Dot(suctionDir) >= cosLimit;

}


float TrashManager::CalcSuctionSpeed(float distance)const
{
	/** 近いほど速くする*/
	const float rate = 1.0f - (distance / SUCTION_RANGE);
	return SUCTION_SPEED_MIN + (SUCTION_SPEED_MAX - SUCTION_SPEED_MIN) * rate;
}

void TrashManager::PullTrash(Trash* trash, const Vector3& nozzlePos, float speed, float deltaTime)const
{
	const Vector3 pos = trash->GetPosition();
	Vector3 moveDir = nozzlePos - pos;
	moveDir.Normalize();
	trash->SetPosition(pos + moveDir * speed * deltaTime);
}

int TrashManager::DiscardHeldTrash()
{
	/** 所持しているごみの個数を記録する*/
	const int count = static_cast<int>(m_heldTrashList.size());
	/** 所持リストの中身を一個ずつ取り出し、heldとして扱う*/
	for (const HeldTrashInfo& held : m_heldTrashList)
	{
		if (m_soundManager != nullptr)
		{
			m_trashDustSE = m_soundManager->PlayingSE(enTrashDustSE, false);
		}
		/** 達成率に反映*/
		m_currentCleanPoint += held.cleanPoint;
		/** スコアに反映*/
		if (m_score != nullptr)
		{
			m_score->AddScore(GetTrashScore(held.type));
		}
	}
	/** ここで精算が終わるのでリストを空にする*/
	m_heldTrashList.clear();

	return count;
}
