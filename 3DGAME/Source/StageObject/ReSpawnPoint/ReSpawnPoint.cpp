#include "ReSpawnPoint.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionCylinder.h"

void ReSpawnPoint::Start()
{
    if (m_Cylinder != nullptr)
    {
        return;
    }

    m_Cylinder = CollisionManager::GetInstance()->CreateCylinder();

    if (!m_Cylinder)
    {
        return;
    }

    m_Cylinder->SetTargetPos(&m_Pos);
    m_Cylinder->SetRadius(1.1f);
    m_Cylinder->SetHeight(1.0f);
    m_Cylinder->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
    m_Cylinder->SetActive(true);
}

void ReSpawnPoint::Fin()
{
    if (m_Cylinder)
    {
        CollisionManager::GetInstance()->DeleteCylinder(m_Cylinder);
        m_Cylinder = nullptr;
    }

    StageObject::Fin();
}

StageObject* ReSpawnPoint::Clone()
{
    ReSpawnPoint* clone = new ReSpawnPoint(*this);

    clone->m_Handle = MV1DuplicateModel(m_Handle);

    clone->m_AABB = nullptr;
    clone->m_Cylinder = nullptr;

    return clone;
}