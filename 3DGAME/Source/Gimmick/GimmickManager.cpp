#include "GimmickManager.h"
#include "GimmickBase.h"
#include "BounceFloor/BounceFloor.h"
#include "MovingFloor/MovingFloor.h"
#include "RotatingFloor/RotatingFloor.h"
#include "DamageFloor/DamageFloor.h"
#include "SpikeTrapCenter/SpikeTrapCenter.h"

GimmickManager* GimmickManager::m_Instance = nullptr;

GimmickManager::GimmickManager()
    : m_Gimmicks({})
    , m_OriginalBounceFloor(nullptr)
    , m_OriginalMovingFloor(nullptr)
    , m_OriginalRotatingFloor(nullptr)
    , m_OriginalDamageFloor(nullptr)
    , m_OriginalSpikeTrapCenter(nullptr)
{
}

GimmickManager::~GimmickManager()
{
    Fin();
}

void GimmickManager::CreateInstance()
{
    if (m_Instance == nullptr)
    {
        m_Instance = new GimmickManager;
    }
}

GimmickManager* GimmickManager::GetInstance()
{
    return m_Instance;
}

void GimmickManager::DeleteInstance()
{
    if (m_Instance != nullptr)
    {
        delete m_Instance;
        m_Instance = nullptr;
    }
}

void GimmickManager::Init()
{
    if (m_OriginalBounceFloor ||
        m_OriginalMovingFloor ||
        m_OriginalRotatingFloor ||
        m_OriginalDamageFloor ||
        m_OriginalSpikeTrapCenter)
    {
        return;
    }

    m_OriginalBounceFloor = new BounceFloor;
    m_OriginalMovingFloor = new MovingFloor;
    m_OriginalRotatingFloor = new RotatingFloor;
    m_OriginalDamageFloor = new DamageFloor;
    m_OriginalSpikeTrapCenter = new SpikeTrapCenter;
}

void GimmickManager::Load()
{
    if (!m_OriginalBounceFloor ||
        !m_OriginalMovingFloor ||
        !m_OriginalRotatingFloor ||
        !m_OriginalDamageFloor ||
        !m_OriginalSpikeTrapCenter)
    {
        return;
    }

    // •¡»Œ³ƒ‚ƒfƒ‹‚Ìƒ[ƒh
    m_OriginalBounceFloor->Load("Data/Gimmick/BounceFloor.x");
    m_OriginalMovingFloor->Load("Data/Gimmick/MovingFloor.x");
    m_OriginalRotatingFloor->Load("Data/Gimmick/RotatingFloor.x");
    m_OriginalDamageFloor->Load("Data/Gimmick/DamageFloor.x");
    m_OriginalSpikeTrapCenter->Load("Data/Gimmick/Spike_Center.x");
}

GimmickBase* GimmickManager::CreateGimmick(
    int id,
    VECTOR pos,
    VECTOR rot,
    VECTOR scale,
    float moveSpeed,
    const std::vector<VECTOR>& pathPoints,
    float bouncePower,
    float rotateSpeed,
    bool clockwise,
    int rotationAxis,
    int damage,
    float damageInterval,
    float damageBouncePower,
    int spikeDamage
)
{
    GimmickBase* gimmick = nullptr;

    switch (id)
    {
    case BOUNCE_FLOOR_00:
    {
        if (!m_OriginalBounceFloor) return nullptr;

        BounceFloor* bounceFloor = static_cast<BounceFloor*>(m_OriginalBounceFloor->Clone());

        if (bounceFloor)
        {
            bounceFloor->SetBouncePower(bouncePower);
        }

        gimmick = bounceFloor;
        break;
    }

    case MOVING_FLOOR_00:
    {
        if (!m_OriginalMovingFloor) return nullptr;

        MovingFloor* movingFloor = static_cast<MovingFloor*>(m_OriginalMovingFloor->Clone());

        if (movingFloor)
        {
            movingFloor->SetMoveData(moveSpeed, pathPoints);
        }

        gimmick = movingFloor;
        break;
    }

    case ROTATING_FLOOR_00:
    {
        if (!m_OriginalRotatingFloor) return nullptr;

        RotatingFloor* rotatingFloor = static_cast<RotatingFloor*>(m_OriginalRotatingFloor->Clone());

        if (rotatingFloor)
        {
            rotatingFloor->SetRotationData(
                rotateSpeed,
                clockwise,
                rotationAxis
            );
        }

        gimmick = rotatingFloor;
        break;
    }

    case DAMAGE_FLOOR_00:
    {
        if (!m_OriginalDamageFloor) return nullptr;

        DamageFloor* damageFloor = static_cast<DamageFloor*>(m_OriginalDamageFloor->Clone());

        if (damageFloor)
        {
            damageFloor->SetDamageData(
                damage,
                damageInterval,
                damageBouncePower
            );
        }

        gimmick = damageFloor;
        break;
    }

    case SPIKE_TRAP_CENTER_00:
    {
        if (!m_OriginalSpikeTrapCenter) return nullptr;

        SpikeTrapCenter* spikeTrapCenter =
            static_cast<SpikeTrapCenter*>(
                m_OriginalSpikeTrapCenter->Clone()
                );

        if (spikeTrapCenter)
        {
            spikeTrapCenter->SetDamage(spikeDamage);
        }

        gimmick = spikeTrapCenter;
        break;
    }

    default:
        return nullptr;
    }

    if (gimmick == nullptr)
    {
        return nullptr;
    }

    gimmick->SetTransform(pos, rot, scale);
    gimmick->Init();

    m_Gimmicks.push_back(gimmick);

    return gimmick;
}

void GimmickManager::Start()
{
    for (GimmickBase* gimmick : m_Gimmicks)
    {
        if (!gimmick) continue;

        gimmick->Start();
    }
}

void GimmickManager::Update()
{
    for (GimmickBase* gimmick : m_Gimmicks)
    {
        if (!gimmick) continue;

        gimmick->Update();
    }
}

void GimmickManager::Draw()
{
    for (GimmickBase* gimmick : m_Gimmicks)
    {
        if (!gimmick) continue;

        gimmick->Draw();
    }
}

void GimmickManager::Fin()
{
    for (GimmickBase* gimmick : m_Gimmicks)
    {
        delete gimmick;
    }

    m_Gimmicks.clear();

    delete m_OriginalBounceFloor;
    delete m_OriginalMovingFloor;
    delete m_OriginalRotatingFloor;
    delete m_OriginalDamageFloor;
    delete m_OriginalSpikeTrapCenter;

    m_OriginalBounceFloor = nullptr;
    m_OriginalMovingFloor = nullptr;
    m_OriginalRotatingFloor = nullptr;
    m_OriginalDamageFloor = nullptr;
    m_OriginalSpikeTrapCenter = nullptr;
}
