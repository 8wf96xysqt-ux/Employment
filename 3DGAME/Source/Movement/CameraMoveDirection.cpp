#include "CameraMoveDirection.h"
#include "../Input/Input.h"
#include "../Camera/CameraManager.h"
#include "../MyMath/MyMath.h"

VECTOR CameraMoveDirection::GetMoveDirection()
{
    CameraManager* cameraManager = CameraManager::GetInstance();

    if (cameraManager == nullptr)
    {
        return VGet(0.0f, 0.0f, 0.0f);
    }

    auto* camera = cameraManager->GetCamera();

    if (camera == nullptr)
    {
        return VGet(0.0f, 0.0f, 0.0f);
    }

    const float camYaw = camera->GetYaw();

    const VECTOR camForward = MyMath::VecForwardZX(camYaw);

    const VECTOR camRight = VGet(camForward.z, 0.0f, -camForward.x);

    const VECTOR input = Input::GetMove();

    VECTOR move = VGet(0.0f, 0.0f, 0.0f);

    move = MyMath::VecAdd(move,MyMath::VecScale(camRight, input.x));

    move = MyMath::VecAdd(move,MyMath::VecScale(camForward, input.z));

    return move;
}