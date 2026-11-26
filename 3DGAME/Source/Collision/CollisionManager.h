#pragma once
//前方定義
class CollisionAABB;
class CollisionSphere;
class CollisionOBB;
class CollisionCylinder;

#define COLLISION_MAX 50000

class CollisionManager
{
public:
	CollisionManager();
	~CollisionManager();

public:
	// マネージャーインスタンス管理
	static void CreateInstance() { if (!m_Instance) m_Instance = new CollisionManager; }
	// マネージャーの関数が呼びたいときに使用する、マネージャー取得関数
	static CollisionManager* GetInstance() { return m_Instance; }
	// 使わなくなったら削除する際の削除関数
	static void DeleteInstance() { if (m_Instance) delete m_Instance; m_Instance = nullptr; }

public:
	void Update(); //更新
	void Draw();	// 描画
	void Fin();		// 終了

public:
	// AABBを生成する
	CollisionAABB* CreateAABB();
	// AABBを削除する
	void DeleteAABB(CollisionAABB* targetAABB);
	// Sphereを生成する
	CollisionSphere* CreateSphere();
	// Sphereを削除する
	void DeleteSphere(CollisionSphere* targetSphere);
	//OBBを作成
	CollisionOBB* CreateOBB();
	//OBBを削除
	void DeleteOBB(CollisionOBB* targetOBB);
	// Cylinderを生成
	CollisionCylinder* CreateCylinder();
	// Cylinderを削除
	void DeleteCylinder(CollisionCylinder* targetCylinder);
public:
	// 当たり判定のチェック
	void CheckCollision();


private:
	// CollisionManagerインスタンス
	static CollisionManager* m_Instance;
	// 当たり判定管理用配列
	CollisionAABB* m_AABB[COLLISION_MAX];
	CollisionSphere* m_Sphere[COLLISION_MAX];
	CollisionOBB* m_OBB[COLLISION_MAX];
	CollisionCylinder* m_Cylinder[COLLISION_MAX];
	
};
