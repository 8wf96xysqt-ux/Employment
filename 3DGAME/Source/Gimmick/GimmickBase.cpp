#include "GimmickBase.h"
#include "../Collision/CollisionManager.h"
#include "../Collision/CollisionAABB.h"

GimmickBase::~GimmickBase() = default;

void GimmickBase::Init()
{
}

void GimmickBase::Start()
{
}

void GimmickBase::Fin()
{
    if (m_AABB)
    {
        CollisionManager* collisionManager = CollisionManager::GetInstance();

        if (collisionManager)
        {
            collisionManager->DeleteAABB(m_AABB);
        }

        m_AABB = nullptr;
    }

    StageObject::Fin();
}