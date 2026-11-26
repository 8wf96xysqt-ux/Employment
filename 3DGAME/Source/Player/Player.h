#pragma once
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "../Animation/AnimationController.h"
#include "../FPS/FPS.h"
#include "../Character/CharacterBase.h"
#include "../State/PlayerStateBase.h"
#include "../Attack/AttackComponent.h"
#include "../Animation/PlayerAnimParam.h"
#include "../Timer/Timer.h"

#include <vector>
#include <memory>

class CollisionAABB;
class StageObject;
struct PlayerData;

class Player : public CharacterBase
{
public:
    Player();
    ~Player();

    void Init();
    void Load();
    void Start();
    void Step();
    void Update();
    void Draw();
    void DrawDebug();
    void Fin();

    const char* GetStateTypeName() const;
    void DirectionRot();
    float GetGroundY() const { return m_LastGroundY; }

    // State用
    void SetTargetYaw(float yaw) { m_TargetYawValue = yaw; }
    bool HasHovered() const { return m_HasHovered; }
    void SetHasHovered(bool value) { m_HasHovered = value; }
    PlayerStateType GetStateType() const;

    // 攻撃コンポーネントを取得
    AttackComponent* GetAttackComponent()
    {
        return &m_AttackComponent;
    }

    // 攻撃コンポーネントを読み取り専用で取得
    const AttackComponent* GetAttackComponent() const
    {
        return &m_AttackComponent;
    }

    // コヨーテタイム
    float GetCoyoteTime() const
    {
        if (!m_CoyoteTimer.IsRunning())
        {
            return 0.0f;
        }

        return m_CoyoteTimer.GetRemainingTime();
    }

    // ジャンプバッファ
    void SetJumpBuffer()
    {
        m_JumpBufferTimer.Start(m_JumpBufferTimeMax);
    }

    bool IsJumpBuffered() const
    {
        return m_JumpBufferTimer.IsRunning();
    }

    void ResetJumpBuffer()
    {
        m_JumpBufferTimer.Reset();
    }

    void UpdateJumpBuffer()
    {
        m_JumpBufferTimer.Update(FPSSystem::GetDeltaTime());
    }

    void PlayAnimation(PlayerAnimationType anim, bool isLoop, float speed)
    {
        m_Animation.Play(anim, isLoop, speed);
    }

    bool IsBouncing() const
    {
        return m_IsBouncing;
    }

    // ダメージ処理
    void TakeDamage(int damage) override;

    // 即死処理
    void Kill();

    // リスポーン地点
    void SetRespawnPoint(VECTOR pos, VECTOR rot);
    VECTOR GetRespawnPoint() const;
    void Respawn();

    // チェックポイントの更新
    void SetCheckPoint(int id, VECTOR pos, VECTOR rot);

    // リスポーン通知
    bool HasRespawned() const { return m_HasRespawned; }
    void ResetRespawned() { m_HasRespawned = false; }

    // 移動床の移動量をプレイヤーに反映
    void CheckHitStageObjects(const std::vector<StageObject*>& objects);
    void ApplyGimmickMovement();
    bool CheckAttackHit(CollisionAABB* target);

private:
    // 移動状態のリセット
    void ResetMovementState();

    // 接地状態とコヨーテタイムの更新
    void UpdateGroundState(bool wasGround);

    // チェックポイントの範囲判定
    void CheckCheckPoints();

private:
    // プレイヤーの状態を管理
    std::unique_ptr<PlayerStateBase> m_pState;

    // プレイヤーのパラメータ
    const PlayerData* m_PlayerData;
    float m_TargetYawValue;

    // 攻撃
    AttackComponent m_AttackComponent;

    // 判定
    bool m_HasHovered;

    // コヨーテタイム,ジャンプバッファ
    Timer m_CoyoteTimer;
    Timer m_JumpBufferTimer;

    float m_CoyoteTimeMax;
    float m_JumpBufferTimeMax;

    // リスポーン地点
    VECTOR m_RespawnPos;
    VECTOR m_RespawnRot;

    // 現在到達しているチェックポイントID
    int m_CurrentCheckPointID = 0;

    // リスポーン通知
    bool m_HasRespawned = false;

    float m_LastGroundY;

    bool m_IsBouncing = false;
};
