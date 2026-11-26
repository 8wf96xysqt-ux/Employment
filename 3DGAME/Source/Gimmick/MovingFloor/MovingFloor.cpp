#include "MovingFloor.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionAABB.h"
#include "../../FPS/FPS.h"
#include "../../MyMath/MyMath.h"

static constexpr float ARRIVAL_THRESHOLD = 0.0001f;

// コンストラクタ相当の初期化
void MovingFloor::SetMoveData(float speed, const std::vector<VECTOR>& pathPoints)
{
    m_MoveSpeed = speed;
    m_PathPoints = pathPoints;
    m_TargetIndex = 1;
    m_Direction = 1;
    m_Delta = VGet(0.0f, 0.0f, 0.0f);
}

void MovingFloor::Init()
{
    if (m_AABB)
    {
        return;
    }

    CollisionManager* collisionManager = CollisionManager::GetInstance();
    if (!collisionManager) return;

    // 経路の最初の地点を開始位置にする
    if (m_PathPoints.size() >= 2)
    {
        m_Pos = m_PathPoints[0];
        m_TargetIndex = 1;
        m_Direction = 1;
    }

    m_AABB = collisionManager->CreateAABB();
    if (!m_AABB) return;

    m_AABB->SetTargetPos(&m_Pos);
    m_AABB->SetSize(VGet(2.0f, 1.0f, 2.0f));
    m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
}

void MovingFloor::Update()
{
    Move();

    // モデルの座標を反映
    StageObject::Update();
}

void MovingFloor::Move()
{
    m_Delta = VGet(0.0f, 0.0f, 0.0f);

    if (m_PathPoints.size() < 2 || m_MoveSpeed <= 0.0f)
    {
        return;
    }

    // 停止中ならタイマーを更新
    if (m_IsStopped)
    {
        m_StopTimer.Update(FPSSystem::GetDeltaTime());

        if (m_StopTimer.IsFinished())
        {
            m_IsStopped = false;
        }
        else
        {
            return;
        }
    }

    VECTOR oldPos = m_Pos;

    float moveDistance = m_MoveSpeed * FPSSystem::GetDeltaTime();

    while (moveDistance > 0.0f)
    {
        VECTOR target = m_PathPoints[m_TargetIndex];

        VECTOR direction = MyMath::VecCreate(m_Pos, target);
        float distance = MyMath::VecLong(direction);

        // 目的地に到着した場合
        if (distance <= moveDistance || distance <= ARRIVAL_THRESHOLD)
        {
            m_Pos = target;

            // 次の目的地を設定
            if (m_TargetIndex == (int)m_PathPoints.size() - 1)
            {
                m_TargetIndex = 0;
            }
            else
            {
                ++m_TargetIndex;
            }

            // 到着後に停止
            m_IsStopped = true;
            m_StopTimer.Start(m_StopDuration);

            break;
        }
        else
        {
            VECTOR moveDirection = MyMath::VecNormalize(direction);

            m_Pos = MyMath::VecAdd(m_Pos,MyMath::VecScale(moveDirection, moveDistance));

            moveDistance = 0.0f;
        }
    }

    m_Delta = MyMath::VecSub(m_Pos, oldPos);
}

StageObject* MovingFloor::Clone()
{
    MovingFloor* clone = new MovingFloor;
    *clone = *this;

    clone->m_Handle = MV1DuplicateModel(m_Handle);
    clone->m_AABB = nullptr;

    return clone;
}