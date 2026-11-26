#pragma once
#include "../GimmickBase.h"
#include "../../Timer/Timer.h"

class CollisionOBB;

class RotatingFloor : public GimmickBase
{
public:
    void Init() override;
    void Update() override;
    void Fin() override;

    StageObject* Clone() override;

    CollisionOBB* GetOBB() const override { return m_OBB; }

    void SetRotationData(float speed, bool clockwise, int axis);

    VECTOR ApplyRotation(VECTOR position) const;

private:
    float m_RotateSpeed = 0.0f;
    bool m_Clockwise = true;
    int m_RotationAxis = 1;
    float m_RotationDelta = 0.0f;

    CollisionOBB* m_OBB = nullptr;

    // ‰ñ“]’â~ˆ—
    Timer m_StopTimer;
    float m_StopDuration = 0.5f;

    // ‘O‰ñ‚Ì’â~ˆÊ’u‚©‚ç‚Ì—İÏ‰ñ“]Šp“x
    float m_RotatedAngle = 0.0f;

    bool m_IsStopped = false;
};