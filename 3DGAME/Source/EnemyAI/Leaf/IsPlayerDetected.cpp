#include "IsPlayerDetected.h"
#include "../Blackboard/BlackBoard.h"
#include "../../Enemy/EnemyBase.h"
#include "../../Player/Player.h"
#include "../../MyMath/MyMath.h"

#include <cmath>

namespace
{
    constexpr float FOLLOW_START_RANGE = 4.0f;
    constexpr float FOLLOW_END_RANGE = 5.0f;

    // 視野角の半分（左右45度、合計90度）
    constexpr float FOLLOW_HALF_ANGLE = DX_PI_F / 3.0f;

    constexpr float DETECT_DISTANCE_EPSILON = 0.0001f;

    // 扇形の範囲内にプレイヤーがいるか
    bool IsInsideDetectionAngle(
        VECTOR forward,
        VECTOR direction)
    {
        const float dot = MyMath::VecDot(forward, direction);
        const float threshold = cosf(FOLLOW_HALF_ANGLE);

        return dot >= threshold;
    }
}

IsPlayerDetected::IsPlayerDetected(BlackBoard* blackBoard)
    : LeafNodeBase(blackBoard, "IsPlayerDetected")
{
}

void IsPlayerDetected::Tick()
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

    // 水平方向の距離
    VECTOR direction = MyMath::VecCreate(enemyPos, playerPos);
    direction.y = 0.0f;

    const float distance = MyMath::VecLong(direction);

    const bool isChasing = m_BlackBoard->GetValue<bool>("IsChasing");

    // 追跡開始判定
    if (!isChasing)
    {
        if (distance > FOLLOW_START_RANGE)
        {
            m_NodeResult = NodeResult::Fail;
            return;
        }

        // 敵とプレイヤーがほぼ同じ位置なら検知
        if (distance > DETECT_DISTANCE_EPSILON)
        {
            direction = MyMath::VecNormalize(direction);

            const VECTOR forward =
                MyMath::VecForwardZX(enemy->GetRot().y);

            if (!IsInsideDetectionAngle(forward, direction))
            {
                m_NodeResult = NodeResult::Fail;
                return;
            }
        }

        m_BlackBoard->SetValue("IsChasing", true);

        m_NodeResult = NodeResult::Success;
        return;
    }

    // 追跡中は高さの差・視野角を判定しない
    if (distance >= FOLLOW_END_RANGE)
    {
        m_BlackBoard->SetValue("IsChasing", false);
        m_BlackBoard->SetValue("ReturnToBase", true);

        m_NodeResult = NodeResult::Fail;
        return;
    }

    m_NodeResult = NodeResult::Success;
}
