#pragma once
#include "../GimmickBase.h"

class DamageFloor : public GimmickBase
{
public:
    void Init() override;
    StageObject* Clone() override;

    // É_ÉÅÅ[ÉWê›íË
    void SetDamageData(int damage, float damageInterval, float bouncePower)
    {
        m_Damage = damage;
        m_DamageInterval = damageInterval;
        m_BouncePower = bouncePower;
    }

    int GetDamage() const
    {
        return m_Damage;
    }

    float GetDamageInterval() const
    {
        return m_DamageInterval;
    }

    float GetBouncePower() const
    {
        return m_BouncePower;
    }

private:
    int m_Damage = 1;
    float m_DamageInterval = 1.0f;
    float m_BouncePower = 0.3f;
};
