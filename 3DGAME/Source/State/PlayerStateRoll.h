#pragma once
#include "DxLib.h"
#include "PlayerStateBase.h"
#include "../Timer/Timer.h"

struct PlayerData;

class PlayerStateRoll : public PlayerStateBase
{
public:
    PlayerStateRoll();

    void Enter(Player* player) override;
    void Update() override;
    void Exit() override;

    PlayerStateType GetStateType() const override
    {
        return PlayerStateType::ROLL;
    }

private:
    Timer m_RollTimer;
    VECTOR m_RollDir;
    const PlayerData* m_PlayerData;
};