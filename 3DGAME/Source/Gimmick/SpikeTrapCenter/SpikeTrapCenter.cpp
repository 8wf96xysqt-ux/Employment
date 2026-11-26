#include "SpikeTrapCenter.h"
#include "../../Collision/CollisionManager.h"
#include "../../Collision/CollisionAABB.h"

// ‰Šú‰»
void SpikeTrapCenter::Init()
{
    if (m_AABB != nullptr) return;

    CollisionManager* collisionManager = CollisionManager::GetInstance();

    if (collisionManager == nullptr) return;

    m_AABB = collisionManager->CreateAABB();

    if (m_AABB == nullptr) return;

    m_AABB->SetTargetPos(&m_Pos);
    m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
    m_AABB->SetSize(VGet(0.5f, 0.8f, 0.8f));
}

// •¡»
StageObject* SpikeTrapCenter::Clone()
{
    SpikeTrapCenter* clone = new SpikeTrapCenter;

    *clone = *this;

    // ƒ‚ƒfƒ‹‚ð•¡»
    clone->m_Handle = MV1DuplicateModel(m_Handle);

    // ƒRƒŠƒWƒ‡ƒ“‚ÍŒÂ•Ê‚É¶¬‚·‚é
    clone->m_AABB = nullptr;

    return clone;
}