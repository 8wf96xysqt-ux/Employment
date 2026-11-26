#pragma once
#include "../Character/CharacterBase.h"
#include <vector>

class StageObject;
class CollisionAABB;

class EnemyBase : public CharacterBase
{
public:
    EnemyBase();
    virtual ~EnemyBase();

    // 純粋仮想関数
    virtual void Init() = 0;
    virtual void Load() = 0;
    virtual void Start() = 0;
    virtual void Step() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void Fin() = 0;

    // 共通の公開関数
    void TakeDamage(int damage) override;
    void CheckHitStageObjects(const std::vector<StageObject*>& objects);
    bool IsKnockback() const;
    virtual bool IsDeathAnimationFinished() const;

    // 移動設定
    void SetMovementParameter(
        int moveType,
        float radius,
        bool clockwise,
        const std::vector<VECTOR>& points
    );

    void UpdateMovementPattern();
    void SetBasePos(VECTOR pos);

    // アニメーション再生
    virtual void PlayAnimation(int anim, bool isLoop, float speed) = 0;

protected:
    // ノックバック制御
    void StartKnockback(const VECTOR& direction, float power);
    void UpdateKnockback();

    // ノックバック用変数
    VECTOR m_KnockbackVelocity;
    Timer m_KnockbackTimer;
    bool m_IsKnockback;

    // 移動設定
    int m_MovementType;
    float m_CircleRadius;
    bool m_Clockwise;
    std::vector<VECTOR> m_PatrolPoints;

    // 移動計算用変数
    VECTOR m_BasePos;
    float m_Angle;
    int m_TargetPointIdx;
    float m_MovementSpeed;

    // 移動タイミング制御
    Timer m_MoveWaitTimer;
    bool m_IsMoveWaiting;

    // 死亡アニメーション制御
    bool m_IsDeathAnimationStarted;
};