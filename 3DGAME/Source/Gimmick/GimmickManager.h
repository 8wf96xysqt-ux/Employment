#pragma once

#include <vector>
#include "../Stage/StageParameter.h"

class GimmickBase;
class BounceFloor;
class MovingFloor;
class RotatingFloor;
class DamageFloor;
class SpikeTrapCenter;

class GimmickManager
{
public:
    GimmickManager();
    ~GimmickManager();

    static void CreateInstance();
    static GimmickManager* GetInstance();
    static void DeleteInstance();

    void Init();
    void Load();
    void Start();
    void Update();
    void Draw();
    void Fin();

    GimmickBase* CreateGimmick(
        int id,
        VECTOR pos,
        VECTOR rot,
        VECTOR scale,
        float moveSpeed = 0.0f,
        const std::vector<VECTOR>& pathPoints = {},
        float bouncePower = 0.0f,
        float rotateSpeed = 0.0f,
        bool clockwise = true,
        int rotationAxis = 1,
        int damage = 1,
        float damageInterval = 1.0f,
        float damageBouncePower = 0.3f,
        int spikeDamage = 1
    );

    // 管理中のギミックを取得
    const std::vector<GimmickBase*>& GetGimmicks() const
    {
        return m_Gimmicks;
    }

private:
    static GimmickManager* m_Instance;

    // 複製元のモデル
    BounceFloor* m_OriginalBounceFloor;
    MovingFloor* m_OriginalMovingFloor;
    RotatingFloor* m_OriginalRotatingFloor;
    DamageFloor* m_OriginalDamageFloor;
    SpikeTrapCenter* m_OriginalSpikeTrapCenter;

    // 生成したギミック
    std::vector<GimmickBase*> m_Gimmicks;
};
