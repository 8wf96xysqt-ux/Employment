#include "PlayerGroundMovement.h"
#include "CameraMoveDirection.h"
#include "../Player/Player.h"
#include "../MyMath/MyMath.h"

#include <cmath>

bool PlayerGroundMovement::Update(Player* player,float speed,float inputThreshold)
{
    if (player == nullptr)
    {
        return false;
    }

    // カメラ基準の移動方向を取得
    VECTOR move = CameraMoveDirection::GetMoveDirection();

    const float inputLength = MyMath::VecLong(move);

    // 入力がなければ水平方向の移動を止める
    if (inputLength <= inputThreshold)
    {
        VECTOR velocity = player->GetMove();

        velocity.x = 0.0f;
        velocity.z = 0.0f;

        player->SetMove(velocity);

        return false;
    }

    // 移動方向を正規化
    move = MyMath::VecNormalize(move);

    // 入力の大きさに応じて移動速度を調整
    const float moveSpeed = speed * inputLength;

    VECTOR velocity = player->GetMove();

    velocity.x = move.x * moveSpeed;
    velocity.z = move.z * moveSpeed;

    player->SetMove(velocity);

    // 移動方向へプレイヤーを向ける
    player->SetTargetYaw(atan2f(move.x, move.z));
    player->DirectionRot();

    return true;
}
