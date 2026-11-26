#include "ChasePlayer.h"
#include "../Blackboard/BlackBoard.h"
#include "../../Enemy/EnemyBase.h"
#include "../../Player/Player.h"
#include "../../MyMath/MyMath.h"
#include "../../StageObject/StageObjectManager.h"
#include "../../StageObject/StageObject.h"
#include "../../Collision/CollisionAABB.h"
#include "../../Animation/NormalEnemyAnimParam..h"

#include <cmath>

namespace
{
    constexpr float MOVE_SPEED = 0.055f;
    constexpr float ROTATE_SPEED = 0.08f;
    constexpr float RAY_DISTANCE = 3.0f;
    constexpr float RAY_HEIGHT = 0.5f;
    constexpr float ENEMY_RADIUS = 0.5f;
    constexpr float MOVE_EPSILON = 0.001f;

    // 障害物にレイが当たるか
    bool IsBlockedByStage(VECTOR start, VECTOR end)
    {
        auto objects =
            StageObjectManager::GetInstance()->GetStageObjects();

        for (auto obj : objects)
        {
            if (obj == nullptr || !obj->IsPathfindingTarget())
            {
                continue;
            }

            CollisionAABB* aabb = obj->GetAABB();

            if (aabb == nullptr)
            {
                continue;
            }

            if (aabb->CheckRayHit(start, end))
            {
                return true;
            }
        }

        return false;
    }

    // 指定方向に敵が通れるか判定する
    bool CanMoveDirection(VECTOR start, VECTOR direction)
    {
        const VECTOR right =
            VGet(direction.z, 0.0f, -direction.x);

        const VECTOR left =
            MyMath::VecScale(right, -1.0f);

        const VECTOR centerEnd =
            MyMath::VecAdd(
                start,
                MyMath::VecScale(direction, RAY_DISTANCE));

        const VECTOR leftStart =
            MyMath::VecAdd(
                start,
                MyMath::VecScale(left, ENEMY_RADIUS));

        const VECTOR rightStart =
            MyMath::VecAdd(
                start,
                MyMath::VecScale(right, ENEMY_RADIUS));

        const VECTOR leftEnd =
            MyMath::VecAdd(
                leftStart,
                MyMath::VecScale(direction, RAY_DISTANCE));

        const VECTOR rightEnd =
            MyMath::VecAdd(
                rightStart,
                MyMath::VecScale(direction, RAY_DISTANCE));

        return
            !IsBlockedByStage(start, centerEnd) &&
            !IsBlockedByStage(leftStart, leftEnd) &&
            !IsBlockedByStage(rightStart, rightEnd);
    }

    // 回避方向を決定する
    bool TryGetAvoidanceDirection(
        VECTOR rayStart,
        VECTOR direction,
        VECTOR& moveDirection)
    {
        const VECTOR right =
            VGet(direction.z, 0.0f, -direction.x);

        const VECTOR left =
            MyMath::VecScale(right, -1.0f);

        const VECTOR leftDiagonal =
            MyMath::VecNormalize(
                MyMath::VecAdd(direction, left));

        const VECTOR rightDiagonal =
            MyMath::VecNormalize(
                MyMath::VecAdd(direction, right));

        const bool canMoveLeft =
            CanMoveDirection(rayStart, leftDiagonal);

        const bool canMoveRight =
            CanMoveDirection(rayStart, rightDiagonal);

        if (!canMoveLeft && !canMoveRight)
        {
            return false;
        }

        if (canMoveLeft && canMoveRight)
        {
            const float leftScore =
                MyMath::VecDot(leftDiagonal, direction);

            const float rightScore =
                MyMath::VecDot(rightDiagonal, direction);

            moveDirection =
                (leftScore >= rightScore)
                ? leftDiagonal
                : rightDiagonal;
        }
        else if (canMoveLeft)
        {
            moveDirection = leftDiagonal;
        }
        else
        {
            moveDirection = rightDiagonal;
        }

        return true;
    }
}

ChasePlayer::ChasePlayer(BlackBoard* blackBoard)
    : LeafNodeBase(blackBoard, "ChasePlayer")
{
}

void ChasePlayer::Tick()
{
    SetCurrentNode();

    EnemyBase* enemy =
        m_BlackBoard->GetValue<EnemyBase*>("Enemy");

    Player* player =
        m_BlackBoard->GetValue<Player*>("Player");

    if (enemy == nullptr || player == nullptr)
    {
        m_NodeResult = NodeResult::Fail;
        return;
    }

    const VECTOR enemyPos = enemy->GetPos();
    const VECTOR playerPos = player->GetPos();

    // 水平方向の移動方向
    VECTOR direction =
        MyMath::VecCreate(enemyPos, playerPos);

    direction.y = 0.0f;

    const float distance = MyMath::VecLong(direction);

    if (distance < MOVE_EPSILON)
    {
        enemy->SetMove(VGet(0.0f, 0.0f, 0.0f));
        enemy->PlayAnimation(NORMAL_ANIMATION_IDLE, true, 1.0f);

        m_NodeResult = NodeResult::Running;
        return;
    }

    direction = MyMath::VecNormalize(direction);

    const VECTOR rayStart =
        MyMath::VecAdd(
            enemyPos,
            VGet(0.0f, RAY_HEIGHT, 0.0f));

    // 基本の移動方向
    VECTOR moveDirection = direction;

    // 正面に障害物がある場合は回避
    if (!CanMoveDirection(rayStart, direction))
    {
        if (!TryGetAvoidanceDirection(
            rayStart,
            direction,
            moveDirection))
        {
            enemy->SetMove(VGet(0.0f, 0.0f, 0.0f));

            // プレイヤーを見失ったため、追跡を終了して帰還する
            m_BlackBoard->SetValue("IsChasing", false);
            m_BlackBoard->SetValue("ReturnToBase", true);

            m_NodeResult = NodeResult::Fail;
            return;
        }
    }

    // 移動方向に向けて回転
    const float targetYaw =
        atan2f(moveDirection.x, moveDirection.z);

    enemy->RotateToward(targetYaw, ROTATE_SPEED);

    // 水平方向の移動
    const VECTOR move =
        MyMath::VecScale(moveDirection, MOVE_SPEED);

    enemy->SetMove(VGet(move.x, 0.0f, move.z));

    enemy->PlayAnimation(
        NORMAL_ANIMATION_DISCOVERY,
        true,
        0.8f);

    m_NodeResult = NodeResult::Running;
}
