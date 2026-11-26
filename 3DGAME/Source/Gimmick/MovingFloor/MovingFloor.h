#pragma once
#include "../GimmickBase.h"
#include <vector>
#include "../../Timer/Timer.h"

class MovingFloor : public GimmickBase
{
public:
    void Init() override;
    void Update() override;
    StageObject* Clone() override;

    void SetMoveData(float speed, const std::vector<VECTOR>& pathPoints);

    VECTOR GetDelta() const { return m_Delta; }

private:
    void Move();

private:
    float m_MoveSpeed = 0.0f;
    std::vector<VECTOR> m_PathPoints;

    int m_TargetIndex = 0;
    int m_Direction = 1;

    VECTOR m_Delta = {};

    // í‚é~èàóù
    Timer m_StopTimer;
    float m_StopDuration = 1.0f;
    bool m_IsStopped = false;
};