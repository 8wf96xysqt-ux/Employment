#pragma once
#include "../GimmickBase.h"

class BounceFloor : public GimmickBase
{
public:
    void Init() override;
    StageObject* Clone() override;

    void SetBouncePower(float power)
    {
        m_BouncePower = power;
    }

    float GetBouncePower() const
    {
        return m_BouncePower;
    }

private:
    float m_BouncePower = 0.0f;
};