
#include "CameraManager.h"
#include "Camera2DStrategy.h"
#include "FollowCameraStrategy.h"
#include "../Stage/StageManager.h"
#include "../Player/PlayerManager.h"
#include "../Player/Player.h"
#include <cmath>

// 静的変数の初期化
CameraManager* CameraManager::m_Instance = nullptr;

// コンストラクタ
CameraManager::CameraManager()

// 生成されていなければnullptr
    :m_Camera(nullptr)
{
}

// デストラクタ
CameraManager::~CameraManager()
{
    // 削除時の後始末忘れを防止する
    Fin();
}

void CameraManager::CreateCamera()
{
    // プレイヤーが生成されていなければ生成する
    if (!m_Camera)
    {
        m_Camera = new Camera;
    }
}

void CameraManager::SetFollowCamera()
{
    if (m_Camera)
    {
        m_Camera->SetStrategy(std::make_unique<FollowCameraStrategy>());
    }
}

void CameraManager::Set2DCamera()
{
    if (m_Camera)
    {
        m_Camera->SetStrategy(std::make_unique<Camera2DStrategy>());
    }
}

// イベントトリガーによるカメラ切り替え
void CameraManager::CheckCameraTrigger()
{
    if (!m_Camera) return;

    // プレイヤーを取得
    Player* player = PlayerManager::GetInstance()->GetPlayer();

    if (!player) return;

    // プレイヤーの座標を取得
    VECTOR playerPos = player->GetPos();

    // イベントトリガー一覧を取得
    const auto& triggers =
        StageManager::GetInstance()->GetEventTriggers();

    for (const auto& trigger : triggers)
    {
        // カメラ切り替え以外は無視
        if (trigger.type != CAMERA_2D &&
            trigger.type != CAMERA_3D)
        {
            continue;
        }

        // AABBの半分のサイズ
        float halfX = trigger.aabbSize.x * 0.5f;
        float halfY = trigger.aabbSize.y * 0.5f;
        float halfZ = trigger.aabbSize.z * 0.5f;

        // プレイヤーが範囲内にいるか判定
        bool isInside =
            fabsf(playerPos.x - trigger.pos.x) <= halfX &&
            fabsf(playerPos.y - trigger.pos.y) <= halfY &&
            fabsf(playerPos.z - trigger.pos.z) <= halfZ;

        if (!isInside)
        {
            continue;
        }

        // 現在のカメラタイプと異なる場合だけ切り替える
        if (m_CurrentCameraType != trigger.type)
        {
            if (trigger.type == CAMERA_2D)
            {
                Set2DCamera();
            }
            else if (trigger.type == CAMERA_3D)
            {
                SetFollowCamera();
            }

            m_CurrentCameraType = trigger.type;
        }

        // 最初に見つかったカメラトリガーを優先
        return;
    }
}

void CameraManager::StartShake(float power, float duration)
{
    if (!m_Camera) return;

    m_Camera->StartShake(power, duration);
}

void CameraManager::Init()
{
    if (m_Camera)
    {
        m_Camera->Init();
    }
}

void CameraManager::Load()
{
    if (m_Camera)
    {
        m_Camera->Load();
    }
}

void CameraManager::Start()
{
    if (m_Camera)
    {
        m_Camera->Start();

        // 初期カメラは3D
        m_CurrentCameraType = CAMERA_3D;

        m_Camera->SetStrategy(std::make_unique<FollowCameraStrategy>());
    }
}

void CameraManager::Step()
{
    if (m_Camera)
    {
        m_Camera->Step();
    }
}

void CameraManager::Update()
{
    if (m_Camera)
    {
        // イベントトリガーによるカメラ切り替え
        CheckCameraTrigger();

        m_Camera->Update();
    }
}

void CameraManager::Draw()
{
    if (m_Camera)
    {
        m_Camera->Draw();
    }
}

void CameraManager::Fin()
{
    if (m_Camera)
    {
        m_Camera->Fin();
    }
}
