#include "PlayerHoverBeam.h"
#include "../Player/Player.h"
#include "../MyEffekseer/Effekseer.h"
#include "../MyEffekseer/EffekseerManager.h"
#include "../Collision/CollisionManager.h"
#include "../Collision/CollisionOBB.h"
#include "../Collision/CollisionAABB.h"
#include "../Collision/CollisionCylinder.h"
#include "../ParameterData/AttackDataManager.h"
#include "../StageObject/StageObjectManager.h"
#include "../StageObject/StageObject.h"
#include "../Gimmick/GimmickManager.h"
#include "../Gimmick/GimmickBase.h"

#include <cmath>

namespace
{
    constexpr float BEAM_HAND_OFFSET_X = 0.25f;
    constexpr float BEAM_HAND_OFFSET_Y = 0.25f;

    // Effekseer側で設定しているビームの最大長
    constexpr float EFFECT_BEAM_MAX_LENGTH = 100.0f;

    // ビームの長さ補正
    constexpr float BEAM_LENGTH_SCALE = 2.5f;

    // 距離をEffekseer用の倍率に変換
    float CalculateBeamLengthRatio(float distance)
    {
        return (distance / EFFECT_BEAM_MAX_LENGTH) * BEAM_LENGTH_SCALE;
    }

    // オブジェクトとのRay判定
    bool CheckObjectRayHit(
        StageObject* obj,
        const VECTOR& rayStart,
        const VECTOR& rayEnd,
        float& hitDistance)
    {
        if (!obj)
        {
            return false;
        }

        float t = 0.0f;
        bool isHit = false;

        // 専用コリジョンを優先
        if (CollisionCylinder* cylinder = obj->GetCylinder())
        {
            isHit = cylinder->CheckRayHit(
                rayStart, rayEnd, &t);
        }
        else if (CollisionOBB* obb = obj->GetOBB())
        {
            isHit = obb->CheckRayHit(
                rayStart, rayEnd, &t);
        }
        else if (CollisionAABB* aabb = obj->GetAABB())
        {
            isHit = aabb->CheckRayHit(
                rayStart, rayEnd, &t);
        }

        if (!isHit || t < 0.0f || t > 1.0f)
        {
            return false;
        }

        hitDistance = t;
        return true;
    }
}

PlayerHoverBeam::PlayerHoverBeam()
    : m_pPlayer(nullptr)
    , m_AttackData(nullptr)
    , m_LeftBeamEffect(nullptr)
    , m_RightBeamEffect(nullptr)
    , m_LeftBeamHitEffect(nullptr)
    , m_RightBeamHitEffect(nullptr)
    , m_LeftBeamOBB(nullptr)
    , m_RightBeamOBB(nullptr)
{
}

PlayerHoverBeam::~PlayerHoverBeam()
{
    Fin();
}

void PlayerHoverBeam::Start(
    Player* player,
    const AttackData* attackData)
{
    // 既存のリソースを解放
    Fin();

    if (!player || !attackData)
    {
        return;
    }

    m_pPlayer = player;
    m_AttackData = attackData;

    // 左ビームエフェクトを生成
    m_LeftBeamEffect =
        EffekseerManager::GetInstance()->PlayEffect(
            EFFEKSEER_BEAM,
            m_pPlayer->GetPos());

    // 右ビームエフェクトを生成
    m_RightBeamEffect =
        EffekseerManager::GetInstance()->PlayEffect(
            EFFEKSEER_BEAM,
            m_pPlayer->GetPos());

    // Rayの最大距離に合わせて初期化
    const float maxLengthRatio =
        CalculateBeamLengthRatio(m_AttackData->rayLength);

    if (m_LeftBeamEffect)
    {
        m_LeftBeamEffect->SetBeamLengthRatio(maxLengthRatio);
    }

    if (m_RightBeamEffect)
    {
        m_RightBeamEffect->SetBeamLengthRatio(maxLengthRatio);
    }

    // ビーム攻撃用のOBBを生成
    m_LeftBeamOBB =
        CollisionManager::GetInstance()->CreateOBB();

    m_RightBeamOBB =
        CollisionManager::GetInstance()->CreateOBB();

    const VECTOR hitboxSize = VGet(
        m_AttackData->hitboxSizeX,
        m_AttackData->hitboxSizeY,
        m_AttackData->hitboxSizeZ);

    if (m_LeftBeamOBB)
    {
        m_LeftBeamOBB->SetTargetPos(m_pPlayer->GetPosPtr());
        m_LeftBeamOBB->SetSize(hitboxSize);
        m_LeftBeamOBB->SetActive(true);
    }

    if (m_RightBeamOBB)
    {
        m_RightBeamOBB->SetTargetPos(m_pPlayer->GetPosPtr());
        m_RightBeamOBB->SetSize(hitboxSize);
        m_RightBeamOBB->SetActive(true);
    }
}

void PlayerHoverBeam::Update()
{
    if (!m_pPlayer || !m_AttackData)
    {
        return;
    }

    UpdateBeamOBB();
    UpdateBeamEffects();
}

void PlayerHoverBeam::UpdateBeamOBB()
{
    const float yaw = m_pPlayer->GetRot().y;

    const float cosY = cosf(yaw);
    const float sinY = sinf(yaw);

    const float offsetX = m_AttackData->hitboxOffsetX;

    // 左ビームの位置
    const VECTOR leftOBBPos = VGet(
        cosY * -offsetX,
        m_AttackData->hitboxOffsetY,
        -sinY * -offsetX);

    // 右ビームの位置
    const VECTOR rightOBBPos = VGet(
        cosY * offsetX,
        m_AttackData->hitboxOffsetY,
        -sinY * offsetX);

    if (m_LeftBeamOBB)
    {
        m_LeftBeamOBB->SetLocalPos(leftOBBPos);
        m_LeftBeamOBB->SetRotation(yaw);
    }

    if (m_RightBeamOBB)
    {
        m_RightBeamOBB->SetLocalPos(rightOBBPos);
        m_RightBeamOBB->SetRotation(yaw);
    }
}

void PlayerHoverBeam::UpdateBeamEffects()
{
    const float yaw = m_pPlayer->GetRot().y;

    const float cosY = cosf(yaw);
    const float sinY = sinf(yaw);

    const VECTOR playerPos = m_pPlayer->GetPos();

    const VECTOR right = VGet(
        cosY,
        0.0f,
        -sinY);

    const VECTOR leftPos = VAdd(
        playerPos,
        VGet(
            -right.x * BEAM_HAND_OFFSET_X,
            BEAM_HAND_OFFSET_Y,
            -right.z * BEAM_HAND_OFFSET_X));

    const VECTOR rightPos = VAdd(
        playerPos,
        VGet(
            right.x * BEAM_HAND_OFFSET_X,
            BEAM_HAND_OFFSET_Y,
            right.z * BEAM_HAND_OFFSET_X));

    // ビーム位置を更新
    if (m_LeftBeamEffect && m_LeftBeamEffect->IsActive())
    {
        m_LeftBeamEffect->SetPos(leftPos);
    }

    if (m_RightBeamEffect && m_RightBeamEffect->IsActive())
    {
        m_RightBeamEffect->SetPos(rightPos);
    }

    // 左右のビーム
    EffekseerEffect* beamEffects[] =
    {
        m_LeftBeamEffect,
        m_RightBeamEffect
    };

    EffekseerEffect* hitEffects[] =
    {
        m_LeftBeamHitEffect,
        m_RightBeamHitEffect
    };

    const VECTOR beamPositions[] =
    {
        leftPos,
        rightPos
    };

    for (int i = 0; i < 2; i++)
    {
        VECTOR hitPos = VGet(0.0f, 0.0f, 0.0f);
        float hitDistance = 0.0f;

        if (GetNearestBeamHit(
            beamPositions[i],
            hitDistance,
            hitPos))
        {
            const float lengthRatio =
                CalculateBeamLengthRatio(hitDistance);

            if (beamEffects[i] && beamEffects[i]->IsActive())
            {
                beamEffects[i]->SetBeamLengthRatio(lengthRatio);
            }

            // 着弾エフェクト
            if (!hitEffects[i] || !hitEffects[i]->IsActive())
            {
                hitEffects[i] =
                    EffekseerManager::GetInstance()->PlayEffect(
                        EFFEKSEER_BEAM_HIT,
                        hitPos);
            }
            else
            {
                hitEffects[i]->SetPos(hitPos);
            }
        }
        else
        {
            const float maxLengthRatio =
                CalculateBeamLengthRatio(m_AttackData->rayLength);

            if (beamEffects[i] && beamEffects[i]->IsActive())
            {
                beamEffects[i]->SetBeamLengthRatio(maxLengthRatio);
            }

            if (hitEffects[i])
            {
                hitEffects[i]->Stop();
                hitEffects[i] = nullptr;
            }
        }
    }

    m_LeftBeamHitEffect = hitEffects[0];
    m_RightBeamHitEffect = hitEffects[1];
}

bool PlayerHoverBeam::CheckAttackHit(CollisionAABB* target)
{
    if (!target)
    {
        return false;
    }

    // 左ビームの攻撃判定
    if (m_LeftBeamOBB && m_LeftBeamOBB->IsActive())
    {
        if (target->CheckOBB(m_LeftBeamOBB))
        {
            return true;
        }
    }

    // 右ビームの攻撃判定
    if (m_RightBeamOBB && m_RightBeamOBB->IsActive())
    {
        if (target->CheckOBB(m_RightBeamOBB))
        {
            return true;
        }
    }

    return false;
}

bool PlayerHoverBeam::GetNearestBeamHit(const VECTOR& rayStart,float& hitDistance,VECTOR& hitPosition) const
{
    const VECTOR rayEnd = VAdd(rayStart,VGet(0.0f, -m_AttackData->rayLength, 0.0f));

    float nearestT = 1.0f;
    bool isHit = false;

    const auto& objects = StageObjectManager::GetInstance()->GetStageObjects();

    const auto& gimmicks = GimmickManager::GetInstance()->GetGimmicks();

    // ステージオブジェクト
    for (StageObject* obj : objects)
    {
        float t = 0.0f;

        if (CheckObjectRayHit(obj, rayStart, rayEnd, t)
            && (!isHit || t < nearestT))
        {
            nearestT = t;
            isHit = true;
        }
    }

    // ギミック
    for (GimmickBase* gimmick : gimmicks)
    {
        float t = 0.0f;

        if (CheckObjectRayHit(
            gimmick, rayStart, rayEnd, t)
            && (!isHit || t < nearestT))
        {
            nearestT = t;
            isHit = true;
        }
    }

    if (!isHit)
    {
        return false;
    }

    hitDistance = m_AttackData->rayLength * nearestT;

    hitPosition = VAdd(rayStart,VScale(VSub(rayEnd, rayStart),nearestT));

    return true;
}

void PlayerHoverBeam::Fin()
{
    // 左ビームエフェクトを停止
    if (m_LeftBeamEffect)
    {
        m_LeftBeamEffect->Stop();
        m_LeftBeamEffect = nullptr;
    }

    // 右ビームエフェクトを停止
    if (m_RightBeamEffect)
    {
        m_RightBeamEffect->Stop();
        m_RightBeamEffect = nullptr;
    }

    // 左着弾エフェクトを停止
    if (m_LeftBeamHitEffect)
    {
        m_LeftBeamHitEffect->Stop();
        m_LeftBeamHitEffect = nullptr;
    }

    // 右着弾エフェクトを停止
    if (m_RightBeamHitEffect)
    {
        m_RightBeamHitEffect->Stop();
        m_RightBeamHitEffect = nullptr;
    }

    // 左ビームのOBBを削除
    if (m_LeftBeamOBB)
    {
        CollisionManager::GetInstance()->DeleteOBB(
            m_LeftBeamOBB);

        m_LeftBeamOBB = nullptr;
    }

    // 右ビームのOBBを削除
    if (m_RightBeamOBB)
    {
        CollisionManager::GetInstance()->DeleteOBB(
            m_RightBeamOBB);

        m_RightBeamOBB = nullptr;
    }

    m_pPlayer = nullptr;
    m_AttackData = nullptr;
}
