#pragma once
#include "DxLib.h"
#include "../Physics/Gravity.h"
#include "../Animation/AnimationController.h"
#include <vector>
#include "../Timer/Timer.h"

class StageObject;
class CollisionAABB;

class CharacterBase
{
public:
    CharacterBase();
    virtual ~CharacterBase();

    // ダメージ処理
    virtual void TakeDamage(int damage);

    // 死亡処理
    virtual void Die();

    // 無敵処理
    void StartInvincible(float time);
    void EndInvincible();

    // 重力
    void StopGravity();
    void ResetGravity();

    // 座標・回転
    VECTOR GetPos() const;

    // 座標を読み取り専用ポインタで取得する
    const VECTOR* GetPosPtr() const;

    VECTOR GetRot() const;
    void SetPos(VECTOR pos);
    void SetRot(VECTOR rot);

    // 目標方向へ回転
    void RotateToward(float targetYaw, float rotationSpeed);

    // HP
    int GetHP() const;
    int GetMaxHP() const;

    // 状態
    bool IsDead() const;
    bool IsInvincible() const;
    bool IsGround() const;
    void SetGround(bool value);

    CollisionAABB* GetAABB() const
    {
        return m_AABB;
    }

    // 移動量
    VECTOR GetMove() const { return m_Move; }
    void SetMove(VECTOR move) { m_Move = move; }

    // アニメーション時間取得
    float GetAnimationNowTime() const;
    float GetAnimationTotalTime() const;

private:
    float RotCap(float rot);

protected:
    // 無敵時間更新
    void UpdateInvincible();

    // ステージ当たり判定の共通処理（軸分離方式）
    // クラスは必要に応じてこのヘルパを呼び、固有処理を追加する
    void ResolveStageCollisions(const std::vector<StageObject*>& objects);

    VECTOR m_Pos;
    VECTOR m_Rot;
    VECTOR m_PrevPos;

    // モデル
    int m_Handle;
    VECTOR m_Scale;

    // 移動
    VECTOR m_Move;

    // 当たり判定
    CollisionAABB* m_AABB;
    StageObject* m_GroundObject;

    // 衝突したステージオブジェクト
    std::vector<StageObject*> m_HitStageObjects;

    // アニメーション
    AnimationController m_Animation;

    // 接地
    bool m_IsGround;

    // HP
    int m_HP;
    int m_MaxHP;

    bool m_IsDead;

    // 無敵
    Timer m_InvincibleTimer;

    // 重力
    Gravity m_Gravity;
};
