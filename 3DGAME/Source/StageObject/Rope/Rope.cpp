#include "Rope.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionAABB.h"

#include <cmath>

void Rope::Start()
{
    m_AABB = CollisionManager::GetInstance()->CreateAABB();

    if (m_AABB == nullptr) return;

    m_AABB->SetTargetPos(&m_Pos);
    m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));

    constexpr float COLLISION_WIDTH = 0.2f;
    constexpr float COLLISION_HEIGHT = 0.25f;
    constexpr float COLLISION_LENGTH = 1.0f;
    constexpr float ROTATION_THRESHOLD = 0.01f;

    // Yé≤âÒì]Ç0Å`360ìxÇ…ê≥ãKâª
    float rotationY = std::fmod(m_Rot.y, DX_TWO_PI_F);

    if (rotationY < 0.0f)
    {
        rotationY += DX_TWO_PI_F;
    }

    // 90ìxÇ‹ÇΩÇÕ270ìxÇ»ÇÁXÇ∆ZÇì¸ÇÍë÷Ç¶ÇÈ
    const bool isRotated =
        std::abs(rotationY - DX_PI_F * 0.5f) < ROTATION_THRESHOLD ||
        std::abs(rotationY - DX_PI_F * 1.5f) < ROTATION_THRESHOLD;

    if (isRotated)
    {
        m_AABB->SetSize(VGet(
            COLLISION_LENGTH,
            COLLISION_HEIGHT,
            COLLISION_WIDTH
        ));
    }
    else
    {
        m_AABB->SetSize(VGet(
            COLLISION_WIDTH,
            COLLISION_HEIGHT,
            COLLISION_LENGTH
        ));
    }
}

StageObject* Rope::Clone()
{
    Rope* clone = new Rope;

    *clone = *this;
    clone->m_Handle = MV1DuplicateModel(m_Handle);

    return clone;
}