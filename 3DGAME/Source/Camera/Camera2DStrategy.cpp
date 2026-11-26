#include "Camera2DStrategy.h"
#include "Camera.h"
#include "../Player/Player.h"
#include "../MyMath/MyMath.h"

namespace
{
    constexpr float CAMERA_HEIGHT = 4.0f;
    constexpr float CAMERA_DISTANCE = -5.0f;
    constexpr float CAMERA_Y_FOLLOW_SPEED = 0.055f;
    constexpr float CAMERA_X_FOLLOW_SPEED = 0.1f;
    constexpr float CAMERA_TARGET_HEIGHT = 1.2f;
}

// 2Dカメラに切り替わった瞬間に1度だけ呼ばれる初期化
void Camera2DStrategy::Start(Camera* camera)
{
    camera->SetRotation(VGet(-0.1f, 0.0f, 0.0f));
    camera->SetTargetYaw(0.0f);

    auto* player = camera->GetTargetPlayer();

    if (player)
    {
        m_CameraX = player->GetPos().x;
        m_CameraY = player->GetGroundY();
    }
}

// 毎フレームの座標計算
void Camera2DStrategy::Update(Camera* camera)
{
    auto* player = camera->GetTargetPlayer();

    if (!player)
    {
        return;
    }

    VECTOR playerPos = player->GetPos();

    // プレイヤーが最後に着地した床の高さを取得
    float groundY = player->GetGroundY();

    // バウンス中だけプレイヤーの高さを追従
    if (player->IsBouncing())
    {
        groundY = playerPos.y;
    }

    // カメラのX座標を滑らかに追従
    m_CameraX += (playerPos.x - m_CameraX) * CAMERA_X_FOLLOW_SPEED;

    // カメラの高さを床に合わせて滑らかに追従
    m_CameraY += (groundY - m_CameraY) * CAMERA_Y_FOLLOW_SPEED;

    // カメラの基準位置
    VECTOR cameraPlayerPos = playerPos;

    // X・Y方向を滑らかに追従
    cameraPlayerPos.x = m_CameraX;
    cameraPlayerPos.y = m_CameraY;

    // カメラの回転行列を作成
    VECTOR cameraRot = camera->GetRotation();

    MATRIX matYaw = MyMath::MatRotationYaw(cameraRot.y);
    MATRIX matPitch = MyMath::MatRotationPitch(cameraRot.x);
    MATRIX matRot = MyMath::MatMult(matYaw, matPitch);

    // カメラの相対位置
    VECTOR offset = VGet(
        0.0f,
        CAMERA_HEIGHT,
        CAMERA_DISTANCE
    );

    // 回転行列でオフセットを変換
    offset = MyMath::MatTransform(matRot, offset);

    // 理想カメラ位置
    VECTOR idealPos = MyMath::VecAdd(cameraPlayerPos, offset);

    // 注視点
    VECTOR targetPos = cameraPlayerPos;
    targetPos.y += CAMERA_TARGET_HEIGHT;

    // 注視点の高さを制限
    targetPos.y = MyMath::Clamp(
        targetPos.y,
        m_CameraY - 1.0f,
        m_CameraY + 2.0f
    );

    // カメラ情報を設定
    camera->SetIdealPos(idealPos);
    camera->SetTarget(targetPos);

    // レイキャスト用の注視点
    camera->SetRaycastTarget(
        VAdd(playerPos, VGet(0.0f, 1.5f, 0.0f))
    );

    // 上方向
    camera->SetUpVec(VGet(0.0f, 1.0f, 0.0f));
}