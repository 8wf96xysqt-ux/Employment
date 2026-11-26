#include "BounceFloor.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionAABB.h"
    
void BounceFloor::Init()
{
    if (m_AABB)
    {
        return;
    }

    CollisionManager* collisionManager = CollisionManager::GetInstance();

    if (!collisionManager)
    {
        return;
    }

    m_AABB = collisionManager->CreateAABB();

    if (!m_AABB)
    {
        return;
    }

    m_AABB->SetTargetPos(&m_Pos);
    m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
    m_AABB->SetSize(VGet(2.0f, 1.0f, 2.0f));
}

StageObject* BounceFloor::Clone()
{
    BounceFloor* clone = new BounceFloor;
    *clone = *this;

    clone->m_Handle = MV1DuplicateModel(m_Handle);
    clone->m_AABB = nullptr;

    return clone;
}
