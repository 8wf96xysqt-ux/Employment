#include "Prop.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionAABB.h"

#include <cmath>

void Prop::Start()
{
    constexpr float COLLISION_WIDTH = 2.0f;
    constexpr float COLLISION_HEIGHT = 1.0f;
    constexpr float COLLISION_LENGTH = 0.5f;
    constexpr float ROTATION_THRESHOLD = 0.01f;

    float rotationY = std::fmod(m_Rot.y, DX_PI_F * 2.0f);

    if (rotationY < 0.0f)
    {
        rotationY += DX_PI_F * 2.0f;
    }

    const bool isRotated =
        std::abs(rotationY - DX_PI_F * 0.5f) < ROTATION_THRESHOLD ||
        std::abs(rotationY - DX_PI_F * 1.5f) < ROTATION_THRESHOLD;

    VECTOR collisionSize = isRotated
        ? VGet(COLLISION_LENGTH, COLLISION_HEIGHT, COLLISION_WIDTH)
        : VGet(COLLISION_WIDTH, COLLISION_HEIGHT, COLLISION_LENGTH);

    m_AABB = CollisionManager::GetInstance()->CreateAABB();

    if (m_AABB == nullptr) return;

    m_AABB->SetTargetPos(&m_Pos);
    m_AABB->SetSize(collisionSize);
    m_AABB->SetLocalPos(VGet(0.0f, 0.5f, 0.0f));
}

StageObject* Prop::Clone()
{
    Prop* clone = new Prop;

    *clone = *this;
    clone->m_Handle = MV1DuplicateModel(m_Handle);

    return clone;
}