#include "StageObjectManager.h"
#include "Floor/Floor.h"
#include "Floor/FloorParameter.h"
#include "Block/Block.h"
#include "Block/BlockParameter.h"
#include "Ground/Ground.h"
#include "Ground/GroundParameter.h"
#include "Prop/Prop.h"
#include "Prop/PropParameter.h"
#include "HalfBlock/HalfBlock.h"
#include "HalfBlock/HalfBlockParameter.h"
#include "ReSpawnPoint/ReSpawnPoint.h"
#include "ReSpawnPoint/ReSpawnPointParameter.h"
#include "Rope/Rope.h"
#include "Rope/RopeParameter.h"

StageObjectManager* StageObjectManager::m_Instance = nullptr;

StageObjectManager::StageObjectManager()
	: m_StageObjects({})
	, m_OriginalFloors(nullptr)
	, m_OriginalGround(nullptr)
	, m_OriginalBlocks(nullptr)
	, m_OriginalProp(nullptr)
	, m_OriginalHalfBlocks(nullptr)
	, m_OriginalReSpawnPoints(nullptr)
	, m_OriginalRopes(nullptr)
{
}

StageObjectManager::~StageObjectManager()
{
	Fin();
}

void StageObjectManager::Init()
{
	// 複製元となるクラスを生成
	m_OriginalFloors = new Floor[FLOOR_MODEL_MAX];
	m_OriginalGround = new Ground[GROUND_MODEL_MAX];
	m_OriginalBlocks = new Block[BLOCK_MODEL_MAX];
	m_OriginalProp   = new Prop[PROP_MODEL_MAX];
	m_OriginalHalfBlocks = new HalfBlock[HALF_BLOCK_MODEL_MAX];
	m_OriginalReSpawnPoints = new ReSpawnPoint[RESPAWN_POINT_MODEL_MAX];
	m_OriginalRopes = new Rope[ROPE_MODEL_MAX];
}

/// <summary>
/// 複製元のみロードする
/// </summary>
void StageObjectManager::Load()
{
	// 床をロード
	m_OriginalFloors[FLOOR_MODEL_00].Load("Data/Floor/Floor.x");

	// 地面をロード
	m_OriginalGround[GRASS_GROUND_MODEL_01].Load("Data/Floor/GrassFloor.x");
	m_OriginalGround[DIRT_GROUND_MODEL_01].Load("Data/Floor/DirtFloor.x");

	// ブロックをロード
	m_OriginalBlocks[BLOCK_MODEL_00].Load("Data/Block/Block.x");

	//小道具をロード
	m_OriginalProp[FENCE_MODEL_00].Load("Data/Prop/Fence.x");

	// ハーフブロックをロード
	m_OriginalHalfBlocks[HALF_BLOCK_MODEL_00].Load("Data/HalfBlock/HalfBlock.x");

	//リスポーン地点のオブジェクトをロード
	m_OriginalReSpawnPoints[RESPAWN_POINT_MODEL_00].Load("Data/Prop/Stump2.x");

	//ロープをロード
	m_OriginalRopes[ROPE_MODEL_00].Load("Data/Rope/Rope.x");
}

void StageObjectManager::Start()
{
	for (auto obj : m_StageObjects)
	{
		obj->Start();
	}
}

void StageObjectManager::Update()
{
	for (auto obj : m_StageObjects)
	{
		obj->Update();
	}
}

void StageObjectManager::Draw()
{
	for (auto obj : m_StageObjects)
	{
		obj->Draw();
	}
}

void StageObjectManager::Fin()
{
	delete[] m_OriginalFloors;
	delete[] m_OriginalGround;
	delete[] m_OriginalBlocks;
	delete[] m_OriginalProp;
	delete[] m_OriginalHalfBlocks;
	delete[] m_OriginalReSpawnPoints;
	delete[] m_OriginalRopes;

	m_OriginalFloors = nullptr;
	m_OriginalGround = nullptr;
	m_OriginalBlocks = nullptr;
	m_OriginalProp = nullptr;
	m_OriginalHalfBlocks = nullptr;
	m_OriginalReSpawnPoints = nullptr;
	m_OriginalRopes = nullptr;
}

Floor* StageObjectManager::CreateFloor(int id)
{
	// IDチェック
	if (id < 0 || id >= FLOOR_MODEL_MAX)
	{
		return nullptr;
	}

	// オリジナルから複製して生成
	StageObject* floor = m_OriginalFloors[id].Clone();

	if (floor == nullptr)
	{
		return nullptr;
	}

	// リストに追加
	m_StageObjects.push_back(floor);

	// 返却すれば作った後にいろいろいじれる
	return static_cast<Floor*>(floor);
}

Floor* StageObjectManager::CreateFloor(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	Floor* floor = CreateFloor(id);

	if (floor == nullptr)
	{
		return nullptr;
	}

	floor->SetTransform(pos, rot, scale);

	return floor;
}

Ground* StageObjectManager::CreateGround(int id)
{
	// IDチェック
	if (id < 0 || id >= GROUND_MODEL_MAX)
	{
		return nullptr;
	}

	// オリジナルから複製して生成
	StageObject* ground = m_OriginalGround[id].Clone();

	if (ground == nullptr)
	{
		return nullptr;
	}

	// リストに追加
	m_StageObjects.push_back(ground);

	// 返却すれば作った後にいろいろいじれる
	return static_cast<Ground*>(ground);
}

Ground* StageObjectManager::CreateGround(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	Ground* ground = CreateGround(id);

	if (ground == nullptr)
	{
		return nullptr;
	}

	ground->SetTransform(pos, rot, scale);

	return ground;
}

Block* StageObjectManager::CreateBlock(int id)
{
	// IDチェック
	if (id < 0 || id >= BLOCK_MODEL_MAX)
	{
		return nullptr;
	}

	// オリジナルから複製して生成
	StageObject* block = m_OriginalBlocks[id].Clone();

	if (block == nullptr)
	{
		return nullptr;
	}

	// リストに追加
	m_StageObjects.push_back(block);

	return static_cast<Block*>(block);
}

Block* StageObjectManager::CreateBlock(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	Block* block = CreateBlock(id);

	if (block == nullptr)
	{
		return nullptr;
	}

	block->SetTransform(pos, rot, scale);

	return block;
}

Prop* StageObjectManager::CreateProp(int id)
{
	if (id < 0 || id >= PROP_MODEL_MAX)
	{
		return nullptr;
	}

	StageObject* prop = m_OriginalProp[id].Clone();

	if (prop == nullptr)
	{
		return nullptr;
	}

	m_StageObjects.push_back(prop);

	return static_cast<Prop*>(prop);
}

Prop* StageObjectManager::CreateProp(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	Prop* prop = CreateProp(id);

	if (prop == nullptr)
	{
		return nullptr;
	}

	prop->SetTransform(pos, rot, scale);

	return prop;
}

HalfBlock* StageObjectManager::CreateHalfBlock(int id)
{
	if (id < 0 || id >= HALF_BLOCK_MODEL_MAX)
	{
		return nullptr;
	}

	StageObject* halfBlock = m_OriginalHalfBlocks[id].Clone();

	if (halfBlock == nullptr)
	{
		return nullptr;
	}

	m_StageObjects.push_back(halfBlock);

	return static_cast<HalfBlock*>(halfBlock);
}

HalfBlock* StageObjectManager::CreateHalfBlock(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	HalfBlock* HalfBlcok = CreateHalfBlock(id);

	if (HalfBlcok == nullptr)
	{
		return nullptr;
	}

	HalfBlcok->SetTransform(pos, rot, scale);

	return HalfBlcok;
}

ReSpawnPoint* StageObjectManager::CreateReSpawnPoint(int id)
{
	// IDチェック
	if (id < 0 || id >= RESPAWN_POINT_MODEL_MAX)
	{
		return nullptr;
	}

	// オリジナルから複製して生成
	StageObject* reSpawnPoint = m_OriginalReSpawnPoints[id].Clone();

	if (reSpawnPoint == nullptr)
	{
		return nullptr;
	}

	// リストに追加
	m_StageObjects.push_back(reSpawnPoint);

	return static_cast<ReSpawnPoint*>(reSpawnPoint);
}

ReSpawnPoint* StageObjectManager::CreateReSpawnPoint(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	ReSpawnPoint* reSpawnPoint = CreateReSpawnPoint(id);

	if (reSpawnPoint == nullptr)
	{
		return nullptr;
	}

	reSpawnPoint->SetTransform(pos, rot, scale);
	return reSpawnPoint;

}

Rope* StageObjectManager::CreateRope(int id)
{
	//IDチェック
	if (id < 0 || id >= ROPE_MODEL_MAX)
	{
		return nullptr;
	}

	StageObject* rope = m_OriginalRopes[id].Clone();

	if (rope == nullptr)
	{
		return nullptr;
	}

	m_StageObjects.push_back(rope);

	return static_cast<Rope*>(rope);
	
}

Rope* StageObjectManager::CreateRope(int id, VECTOR pos, VECTOR rot, VECTOR scale)
{
	Rope* rope = CreateRope(id);

	if (rope == nullptr)
	{
		return nullptr;
	}
	rope->SetTransform(pos, rot, scale);
	return rope;
}
