#pragma once
#include "../GimmickBase.h"

class SpikeTrapCenter : public GimmickBase
{
public:
    void Init() override;
    StageObject* Clone() override;

    // ƒ_ƒ[ƒWİ’è
    void SetDamage(int damage)
    {
        m_Damage = damage;
    }

    int GetDamage() const
    {
        return m_Damage;
    }

private:
    int m_Damage = 1;
};