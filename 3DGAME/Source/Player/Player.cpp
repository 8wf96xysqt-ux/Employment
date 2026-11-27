#include "Player.h"
#include "../FPS/FPS.h"
#include "../Input/Input.h"
#include "../GameSetting/Color.h"
#include "../ParameterData/PlayerDataManager.h"
#include "../Collision/CollisionManager.h"
#include "../Collision/CollisionAABB.h"
#include "../StageObject/StageObject.h"
#include "../State/PlayerStateIdle.h"
#include "../State/PlayerStateDead.h"
#include "../Gimmick/GimmickManager.h"
#include "../Gimmick/MovingFloor/MovingFloor.h"
#include "../Gimmick/BounceFloor/BounceFloor.h"
#include "../Gimmick/RotatingFloor/RotatingFloor.h"
#include "../Gimmick/DamageFloor/DamageFloor.h"
#include "../Gimmick/SpikeTrapCenter/SpikeTrapCenter.h"
#include "../Stage/StageManager.h"
#include "../MyMath/MyMath.h"
#include <Windows.h>


namespace
{
    // 落下による即死判定の高さ
    constexpr float FALL_DEATH_HEIGHT = -5.0f;
}

// コンストラクタ
Player::Player()
    : m_pState(nullptr)
    , m_PlayerData(nullptr)
    , m_TargetYawValue(0.0f)
    , m_HasHovered(false)
    , m_CoyoteTimer()
    , m_JumpBufferTimer()
    , m_CoyoteTimeMax(0.0f)
    , m_JumpBufferTimeMax(0.0f)
    , m_RespawnPos(VGet(0.0f, 1.0f, 0.0f))
    , m_RespawnRot(VGet(0.0f, 0.0f, 0.0f))
    , m_LastGroundY(0.0f)
    , m_IsBouncing(false)
{
}

// デストラクタ
Player::~Player()
{
    Fin();
}

// 初期化
void Player::Init()
{
    PlayerDataManager* manager = PlayerDataManager::GetInstance();

    if (manager == nullptr)
    {
        OutputDebugStringA("Error: PlayerDataManager is null.\n");
        return;
    }

    m_PlayerData = manager->GetParameter();

    if (m_PlayerData == nullptr)
    {
        OutputDebugStringA("Error: PlayerData is null.\n");
        return;
    }

    // 当たり判定の生成
    CollisionManager* collisionManager = CollisionManager::GetInstance();

    if (collisionManager != nullptr)
    {
        m_AABB = collisionManager->CreateAABB();

        if (m_AABB != nullptr)
        {
            m_AABB->SetTargetPos(&m_Pos);

            m_AABB->SetLocalPos(
                VGet(
                    m_PlayerData->aabbOffsetX,
                    m_PlayerData->aabbOffsetY,
                    m_PlayerData->aabbOffsetZ));

            m_AABB->SetSize(
                VGet(
                    m_PlayerData->aabbSizeX,
                    m_PlayerData->aabbSizeY,
                    m_PlayerData->aabbSizeZ));
        }
        else
        {
            OutputDebugStringA("Error: Failed to create Player AABB.\n");
        }
    }
    else
    {
        OutputDebugStringA("Error: CollisionManager is null.\n");
    }

    // 攻撃コンポーネントの初期化
    m_AttackComponent.Init(&m_Pos);

    // タイマーの最大時間を設定
    m_CoyoteTimeMax = m_PlayerData->coyoteTime;
    m_JumpBufferTimeMax = m_PlayerData->jumpBufferTime;

    // タイマーを初期化
    m_CoyoteTimer.Reset();
    m_JumpBufferTimer.Reset();
}

// モデルのロード
void Player::Load()
{
    // 二重ロードを防止
    if (m_Handle != -1)
    {
        return;
    }

    m_Handle = MV1LoadModel("Data/Player/Player1.x");

    if (m_Handle == -1)
    {
        OutputDebugStringA("Error: Failed to load model Data/Player/Player1.x\n");
    }
}

// 開始
void Player::Start()
{
    // 初期化に失敗している場合は開始しない
    if (m_PlayerData == nullptr)
    {
        OutputDebugStringA("Error: Player is not initialized.\n");
        return;
    }

    // 既存ステートがある場合は終了
    if (m_pState != nullptr)
    {
        m_pState->Exit();
        m_pState.reset();
    }

    // HP初期化
    m_MaxHP = m_PlayerData->maxHP;
    m_HP = m_MaxHP;
    m_IsDead = false;

    // 初期位置・回転
    m_Pos = VGet(0.0f, 1.0f, 0.0f);
    m_Rot = VGet(0.0f, 0.0f, 0.0f);
    m_PrevPos = m_Pos;

    // 初期リスポーン地点を登録
    SetRespawnPoint(m_Pos, m_Rot);

    // チェックポイントIDを初期化
    m_CurrentCheckPointID = 0;

    // スケール設定
    m_Scale = VGet(
        m_PlayerData->scale,
        m_PlayerData->scale,
        m_PlayerData->scale);

    // 移動状態を初期化
    m_Move = VGet(0.0f, 0.0f, 0.0f);
    m_IsGround = false;
    m_GroundObject = nullptr;
    m_HasHovered = false;
    m_LastGroundY = m_Pos.y;

    // タイマーを初期化
    m_CoyoteTimer.Reset();
    m_JumpBufferTimer.Reset();

    // リスポーン通知を初期化
    m_HasRespawned = false;

    // モデルがロードされている場合のみアニメーションを初期化
    if (m_Handle != -1)
    {
        m_Animation.Init(m_Handle);

        m_Animation.Play(PLAYER_ANIMATION_IDLE, true, m_PlayerData->animSpeedIdle);
    }

    // 初期ステートを設定
    m_pState = std::make_unique<PlayerStateIdle>();
    m_pState->Enter(this);
}

// フレーム開始時の更新
void Player::Step()
{
#ifdef _DEBUG
    // デバッグ用ワープ入力
    static const int debugKeys[9] =
    {
        KEY_INPUT_1,
        KEY_INPUT_2,
        KEY_INPUT_3,
        KEY_INPUT_4,
        KEY_INPUT_5,
        KEY_INPUT_6,
        KEY_INPUT_7,
        KEY_INPUT_8,
        KEY_INPUT_9
    };

    // 前回のキー入力状態
    static bool prevKeyStates[9] = {};

    StageManager* stageManager = StageManager::GetInstance();

    if (stageManager != nullptr)
    {
        const std::vector<EventTriggerObject>& triggers =
            stageManager->GetEventTriggers();

        for (int i = 0; i < 9; i++)
        {
            bool isKeyDown = CheckHitKey(debugKeys[i]) != 0;

            // キーを押した瞬間だけ処理
            if (isKeyDown && !prevKeyStates[i])
            {
                int eventID = i + 1;

                for (const EventTriggerObject& trigger : triggers)
                {
                    // チェックポイント以外は無視
                    if (trigger.type != CHECK_POINT)
                    {
                        continue;
                    }

                    // eventIDが一致するチェックポイントを検索
                    if (trigger.id != eventID)
                    {
                        continue;
                    }

                    // リスポーン地点を更新
                    SetRespawnPoint(trigger.pos, trigger.rot);

                    // チェックポイントIDも更新
                    m_CurrentCheckPointID = trigger.checkPointID;

                    // 指定地点へ移動
                    Respawn();

                    OutputDebugStringA("Debug Respawn!\n");

                    break;
                }
            }

            prevKeyStates[i] = isKeyDown;
        }
    }
#endif

    if (IsDead())
    {
        return;
    }

    // 落下による即死判定
    if (m_Pos.y <= FALL_DEATH_HEIGHT)
    {
        Kill();
        return;
    }

    // 前フレームの位置を保存
    m_PrevPos = m_Pos;

    // 既存の入力バッファを更新してから新しい入力を登録
    UpdateJumpBuffer();

    if (Input::IsTriggerJump())
    {
        SetJumpBuffer();
    }

    // 重力・無敵時間を更新
    m_Gravity.Update(m_Move.y);
    UpdateInvincible();

    // チェックポイント判定
    CheckCheckPoints();
}

// ステート・モデル更新
void Player::Update()
{
    if (m_pState == nullptr)
    {
        return;
    }

    // 次のステートがあれば切り替える
    std::unique_ptr<PlayerStateBase> nextState =
        m_pState->TakeNextState();

    if (nextState != nullptr)
    {
        m_pState->Exit();

        m_pState = std::move(nextState);

        m_pState->Enter(this);
    }

    // ステート更新
    m_pState->Update();

    // モデルがない場合は描画関連の更新を行わない
    if (m_Handle != -1)
    {
        MV1SetPosition(m_Handle, m_Pos);
        MV1SetRotationXYZ(m_Handle, m_Rot);
        MV1SetScale(m_Handle, m_Scale);

        m_Animation.Update();
    }

    // 攻撃判定の更新
    m_AttackComponent.Update(m_Animation.GetNowTime(), m_Rot.y);
}

// ステート名取得
const char* Player::GetStateTypeName() const
{
    if (m_pState == nullptr)
    {
        return "None";
    }

    return GetPlayerStateTypeName(m_pState->GetStateType());
}

// 描画
void Player::Draw()
{
    if (m_Handle == -1)
    {
        return;
    }

    MV1DrawModel(m_Handle);
}

// デバッグ描画
void Player::DrawDebug()
{
#ifdef _DEBUG

    SetUseZBuffer3D(FALSE);

    DrawFormatString(
        0, 0, Color::White(),
        "座標[%.2f, %.2f, %.2f]",
        m_Pos.x, m_Pos.y, m_Pos.z);

    DrawFormatString(
        0, 20, Color::White(),
        "回転[%.2f, %.2f, %.2f]",
        m_Rot.x, m_Rot.y, m_Rot.z);

    DrawFormatString(
        0, 40, Color::Red(),
        "State : %s",
        GetStateTypeName());

    DrawFormatString(
        0, 60, Color::White(),
        "IsGround : %s",
        IsGround() ? "TRUE" : "FALSE");

    DrawFormatString(
        0, 80, Color::White(),
        "VelocityY : %.3f",
        m_Move.y);

    DrawFormatString(
        0, 100, Color::White(),
        "HasHovered : %s",
        HasHovered() ? "TRUE" : "FALSE");

    DrawFormatString(
        0, 120, Color::White(),
        "HasAirAttacked : %s",
        m_AttackComponent.HasAirAttacked()
        ? "TRUE" : "FALSE");

    DrawFormatString(
        0, 140, Color::White(),
        "CoyoteTime : %.3f",
        GetCoyoteTime());

    DrawFormatString(
        0, 160, Color::White(),
        "JumpBufferTime : %.3f",
        m_JumpBufferTimer.GetRemainingTime());

    DrawFormatString(
        0, 180, Color::White(),
        "CoyoteTimeMax : %.3f",
        m_CoyoteTimeMax);

    DrawFormatString(
        0, 200, Color::White(),
        "InvincibleTime : %.3f",
        m_InvincibleTimer.GetRemainingTime());

    DrawFormatString(
        0, 220, Color::White(),
        "DeltaTime : %.4f",
        FPSSystem::GetDeltaTime());

    DrawFormatString(
        0, 240, Color::White(),
        "HP : %d / %d",
        GetHP(), GetMaxHP());

    SetUseZBuffer3D(TRUE);

#endif
}

// 終了
void Player::Fin()
{
    if (m_pState != nullptr)
    {
        m_pState->Exit();
        m_pState.reset();
    }

    if (m_AABB != nullptr)
    {
        CollisionManager* collisionManager = CollisionManager::GetInstance();

        if (collisionManager != nullptr)
        {
            collisionManager->DeleteAABB(m_AABB);
        }

        m_AABB = nullptr;
    }

    m_AttackComponent.Fin();

    if (m_Handle != -1)
    {
        MV1DeleteModel(m_Handle);
        m_Handle = -1;
    }

    m_CoyoteTimer.Reset();
    m_JumpBufferTimer.Reset();
}

// 方向回転
void Player::DirectionRot()
{
    if (m_PlayerData == nullptr)
    {
        return;
    }

    RotateToward(m_TargetYawValue, m_PlayerData->rotationSpeed);
}

// ダメージ処理
void Player::TakeDamage(int damage)
{
    if (IsDead() || IsInvincible() || damage <= 0)
    {
        return;
    }

    CharacterBase::TakeDamage(damage);

    if (IsDead() && m_pState != nullptr)
    {
        m_pState->ChangeState(std::make_unique<PlayerStateDead>());
    }
}

// 即死処理
void Player::Kill()
{
    if (IsDead())
    {
        return;
    }

    CharacterBase::TakeDamage(m_HP);

    if (m_pState != nullptr)
    {
        m_pState->ChangeState(std::make_unique<PlayerStateDead>());
    }
}

// リスポーン地点を設定
void Player::SetRespawnPoint(VECTOR pos, VECTOR rot)
{
    m_RespawnPos = pos;
    m_RespawnRot = rot;
}

// リスポーン地点を取得
VECTOR Player::GetRespawnPoint() const
{
    return m_RespawnPos;
}

// チェックポイント判定
void Player::CheckCheckPoints()
{
    StageManager* stageManager = StageManager::GetInstance();
    if (stageManager == nullptr) return;

    const std::vector<EventTriggerObject>& triggers =
        stageManager->GetEventTriggers();

    // イベントトリガーが読み込まれているか確認
    if (triggers.empty())
    {
        static bool isEmptyMessageDisplayed = false;

        if (!isEmptyMessageDisplayed)
        {
            OutputDebugStringA("EventTrigger is Empty!\n");
            isEmptyMessageDisplayed = true;
        }

        return;
    }

    // 最初の1回だけトリガー情報を出力
    static bool isDebugDisplayed = false;

    if (!isDebugDisplayed)
    {
        char debug[256];

        sprintf_s(debug, "EventTrigger Count: %d\n", (int)triggers.size());
        OutputDebugStringA(debug);

        for (const EventTriggerObject& trigger : triggers)
        {
            sprintf_s(
                debug,
                "ID: %d Type: %d CheckPointID: %d Range: %.2f Pos: %.2f, %.2f, %.2f\n",
                trigger.id,
                trigger.type,
                trigger.checkPointID,
                trigger.range,
                trigger.pos.x,
                trigger.pos.y,
                trigger.pos.z
            );

            OutputDebugStringA(debug);
        }

        isDebugDisplayed = true;
    }

    for (const EventTriggerObject& trigger : triggers)
    {
        if (trigger.type != CHECK_POINT) continue;

        float distance = MyMath::VecDistance(m_Pos, trigger.pos);

        if (distance <= trigger.range)
        {
            SetCheckPoint(trigger.checkPointID, trigger.pos, trigger.rot);
        }
    }
}

// チェックポイントの更新
void Player::SetCheckPoint(int id, VECTOR pos, VECTOR rot)
{
    // 既に到達したチェックポイント以下なら更新しない
    if (id <= m_CurrentCheckPointID)
    {
        return;
    }

    // 現在のチェックポイントIDを更新
    m_CurrentCheckPointID = id;

    // リスポーン地点を更新
    SetRespawnPoint(pos, rot);

    OutputDebugStringA("CheckPoint Updated!\n");
}

// 移動状態のリセット
void Player::ResetMovementState()
{
    m_Move = VGet(0.0f, 0.0f, 0.0f);

    m_IsGround = false;
    m_GroundObject = nullptr;
    m_HasHovered = false;

    m_CoyoteTimer.Reset();
    m_JumpBufferTimer.Reset();

    ResetGravity();

    m_AttackComponent.SetHasAirAttacked(false);
}

// リスポーン
void Player::Respawn()
{
    if (m_PlayerData == nullptr)
    {
        return;
    }

    // 登録地点へ移動
    m_Pos = m_RespawnPos;
    m_Rot = m_RespawnRot;
    m_PrevPos = m_Pos;

    // 移動関連の状態を初期化
    ResetMovementState();

    m_LastGroundY = m_Pos.y;

    // HPを全回復
    m_HP = m_MaxHP;
    m_IsDead = false;
    m_IsBouncing = false;

    // 無敵状態を解除
    EndInvincible();

    // 復活通知
    m_HasRespawned = true;

    // 待機ステートへ遷移
    if (m_pState != nullptr)
    {
        m_pState->ChangeState(std::make_unique<PlayerStateIdle>());
    }
}

// 接地状態の更新
void Player::UpdateGroundState(bool wasGround)
{
    if (m_IsGround)
    {
        // 接地中はコヨーテタイムを終了
        m_CoyoteTimer.Reset();

        // 着地後に空中攻撃を再使用可能にする
        m_AttackComponent.SetHasAirAttacked(false);

        m_LastGroundY = m_Pos.y;

        // 上方向に跳ねていない通常着地の場合だけ解除
        if (!m_IsBouncing || m_Move.y <= 0.0f)
        {
            m_IsBouncing = false;
        }

        return;
    }

    if (wasGround)
    {
        // 地面から離れた瞬間にタイマー開始
        m_CoyoteTimer.Start(m_CoyoteTimeMax);
    }
    else
    {
        // 空中にいる間だけ時間を進める
        m_CoyoteTimer.Update(FPSSystem::GetDeltaTime());
    }
}

// ステージとの当たり判定
void Player::CheckHitStageObjects(const std::vector<StageObject*>& objects)
{
    const bool wasGround = m_IsGround;

    // ギミックによる移動を反映
    ApplyGimmickMovement();

    // 衝突解決
    ResolveStageCollisions(objects);

    // バウンス床に着地した瞬間
    if (m_IsGround && !wasGround && m_Move.y <= 0.0f)
    {
        BounceFloor* bounceFloor =
            dynamic_cast<BounceFloor*>(m_GroundObject);

        if (bounceFloor != nullptr)
        {
            m_Move.y = bounceFloor->GetBouncePower();

            m_IsGround = false;
            m_GroundObject = nullptr;

            // バウンス状態にする
            m_IsBouncing = true;
        }
    }

    // ダメージ床に着地した瞬間
    if (m_IsGround && !wasGround && m_Move.y <= 0.0f)
    {
        DamageFloor* damageFloor = dynamic_cast<DamageFloor*>(m_GroundObject);

        if (damageFloor != nullptr)
        {
            TakeDamage(damageFloor->GetDamage());

            if (!IsDead())
            {
                m_Move.y = damageFloor->GetBouncePower();

                m_IsGround = false;
                m_GroundObject = nullptr;

                m_IsBouncing = true;
            }
        }
    }

    // SpikeTrapCenterとの接触判定
    for (StageObject* obj : m_HitStageObjects)
    {
        SpikeTrapCenter* spikeTrap =
            dynamic_cast<SpikeTrapCenter*>(obj);

        if (spikeTrap == nullptr)
        {
            continue;
        }

        // 接触したら即死
        Kill();
        break;
    }

    // 接地状態に応じた処理
    UpdateGroundState(wasGround);
}

void Player::ApplyGimmickMovement()
{
    if (!m_IsGround || m_Move.y > 0.0f)
    {
        return;
    }

    // 移動床の追従
    MovingFloor* movingFloor = dynamic_cast<MovingFloor*>(m_GroundObject);

    if (movingFloor != nullptr)
    {
        const VECTOR delta = movingFloor->GetDelta();

        m_Pos = VAdd(m_Pos, delta);
        m_PrevPos = VAdd(m_PrevPos, delta);

        return;
    }

    // 回転床の追従
    RotatingFloor* rotatingFloor = dynamic_cast<RotatingFloor*>(m_GroundObject);

    if (rotatingFloor != nullptr)
    {
        m_Pos = rotatingFloor->ApplyRotation(m_Pos);
        m_PrevPos = rotatingFloor->ApplyRotation(m_PrevPos);
    }
}

// 攻撃判定
bool Player::CheckAttackHit(CollisionAABB* target)
{
    if (target == nullptr)
    {
        return false;
    }

    // パンチ判定
    if (m_AttackComponent.CheckHit(target))
    {
        return true;
    }

    // ステート固有の攻撃判定
    if (m_pState != nullptr)
    {
        return m_pState->CheckAttackHit(target);
    }

    return false;
}

// ステート種別取得
PlayerStateType Player::GetStateType() const
{
    if (m_pState == nullptr)
    {
        return PlayerStateType::IDLE;
    }

    return m_pState->GetStateType();
}
