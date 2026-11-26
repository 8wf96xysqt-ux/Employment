#pragma once
#include "../StageObject.h"

class CollisionCylinder;

class ReSpawnPoint : public StageObject
{
public:
    ReSpawnPoint() = default;
    virtual ~ReSpawnPoint() = default;

    void Start() override;
    void Fin() override;
    StageObject* Clone() override;

    CollisionCylinder* GetCylinder() const override { return m_Cylinder; }

    bool IsOcclusionTarget() override { return true; }
    bool IsCameraCollisionTarget() const override { return true; }

private:
    CollisionCylinder* m_Cylinder = nullptr;
};