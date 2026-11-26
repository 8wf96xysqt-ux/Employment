#include "RotatingFloor.h"
#include "../../MyMath/MyMath.h"
#include "../../FPS/FPS.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionOBB.h"
#include <cmath>

namespace
{
    constexpr float DEGREE_TO_RADIAN = DX_PI_F / 180.0f;
}

void RotatingFloor::Init()
{
    if (m_OBB != nullptr)
    {
        return;
    }

    m_OBB = CollisionManager::GetInstance()->CreateOBB();

    if (!m_OBB)
    {
        return;
    }

    m_OBB->SetTargetPos(&m_Pos);
    m_OBB->SetSize(VGet(18.0f, 1.0f, 2.0f));
    m_OBB->SetLocalPos(VGet(0.0f, 0.5f, 0.0f));
    m_OBB->SetRotation(m_Rot.y);
    m_OBB->SetActive(true);
}

void RotatingFloor::Update()
{
    m_RotationDelta = 0.0f;

    const float deltaTime = FPSSystem::GetDeltaTime();

    // í‚é~íÜ
    if (m_IsStopped)
    {
        m_StopTimer.Update(deltaTime);

        if (m_StopTimer.IsFinished())
        {
            m_IsStopped = false;
        }
    }
    else if (m_RotateSpeed > 0.0f)
    {
        const float direction = m_Clockwise ? -1.0f : 1.0f;

        m_RotationDelta =
            m_RotateSpeed * DEGREE_TO_RADIAN *
            deltaTime * direction;

        m_RotatedAngle += std::fabs(m_RotationDelta);

        // 180ìxâÒì]ÇµÇΩÇÁí‚é~
        if (m_RotatedAngle >= DX_PI_F)
        {
            const float excessAngle = m_RotatedAngle - DX_PI_F;

            m_RotationDelta -=
                std::copysign(excessAngle, m_RotationDelta);

            m_RotatedAngle = 0.0f;
            m_IsStopped = true;
            m_StopTimer.Start(m_StopDuration);
        }

        switch (m_RotationAxis)
        {
        case 0:
            m_Rot.x += m_RotationDelta;
            break;

        case 1:
            m_Rot.y += m_RotationDelta;
            break;

        case 2:
            m_Rot.z += m_RotationDelta;
            break;
        }
    }

    // OBBÇ…è∞ÇÃâÒì]ÇîΩâf
    if (m_OBB)
    {
        m_OBB->SetRotation(m_Rot.y);
    }

    StageObject::Update();
}

void RotatingFloor::SetRotationData(
    float speed,
    bool clockwise,
    int axis)
{  
    m_RotateSpeed = std::fabs(speed);
    m_Clockwise = clockwise;

    // ïsê≥Ç»é≤Ç™éwíËÇ≥ÇÍÇΩèÍçáÇÕYé≤Ç…Ç∑ÇÈ
    if (axis < 0 || axis > 2)
    {
        axis = 1;
    }

    m_RotationAxis = axis;
    m_RotationDelta = 0.0f;
    // âÒì]í‚é~èàóùÇÃèâä˙âª
    m_RotatedAngle = 0.0f;
    m_IsStopped = false;
    m_StopTimer.Reset();
}

VECTOR RotatingFloor::ApplyRotation(VECTOR position) const
{
    VECTOR relativePos = MyMath::VecSub(position, m_Pos);

    MATRIX rotationMat = MyMath::MatCreate();

    switch (m_RotationAxis)
    {
    case 0:
        rotationMat = MyMath::MatRotationPitch(m_RotationDelta);
        break;

    case 1:
        rotationMat = MyMath::MatRotationYaw(m_RotationDelta);
        break;

    case 2:
        rotationMat = MyMath::MatRotationRoll(m_RotationDelta);
        break;
    }

    relativePos = MyMath::MatTransform(rotationMat, relativePos);

    return MyMath::VecAdd(relativePos, m_Pos);
}

void RotatingFloor::Fin()
{
    if (m_OBB)
    {
        CollisionManager::GetInstance()->DeleteOBB(m_OBB);
        m_OBB = nullptr;
    }

    GimmickBase::Fin();
}

StageObject* RotatingFloor::Clone()
{
    RotatingFloor* clone = new RotatingFloor(*this);

    clone->m_Handle = MV1DuplicateModel(m_Handle);

    // ÉRÉäÉWÉáÉìÇÕï°êªêÊÇ≈êVÇµÇ≠ê∂ê¨Ç∑ÇÈ
    clone->m_AABB = nullptr;
    clone->m_OBB = nullptr;

    // âÒì]èÛë‘Çèâä˙âª
    clone->m_RotationDelta = 0.0f;
    clone->m_RotatedAngle = 0.0f;
    clone->m_IsStopped = false;
    clone->m_StopTimer.Reset();

    return clone;
}