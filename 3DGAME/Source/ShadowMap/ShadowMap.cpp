#include "DxLib.h"
#include "ShadowMap.h"
#include <cmath>

namespace
{
    constexpr int SHADOW_MAP_SIZE_X = 4096;
    constexpr int SHADOW_MAP_SIZE_Y = 4096;

    // シャドウマップの描画範囲
    constexpr float SHADOW_MAP_AREA_X = 20.0f;
    constexpr float SHADOW_MAP_AREA_Y = 30.0f;
    constexpr float SHADOW_MAP_AREA_Z = 20.0f;

    // ライト方向
    const VECTOR LIGHT_DIRECTION = VNorm(VGet(0.3f, -1.0f, 0.2f));
}

ShadowMap* ShadowMap::m_Instance = nullptr;

ShadowMap::ShadowMap()
    : m_Handle(0)
{
}

ShadowMap::~ShadowMap()
{
    Fin();
}

void ShadowMap::Init()
{
    m_Handle = MakeShadowMap(
        SHADOW_MAP_SIZE_X,
        SHADOW_MAP_SIZE_Y
    );

    SetShadowMapLightDirection(m_Handle, LIGHT_DIRECTION);

    SetShadowMapAdjustDepth(m_Handle, 0.002f);
}

// プレイヤーに追従してシャドウマップの範囲を更新
void ShadowMap::Update(const VECTOR& targetPos)
{
    // シャドウマップ1ピクセルあたりのワールドサイズ
    constexpr float TEXEL_SIZE_X = (SHADOW_MAP_AREA_X * 2.0f) / SHADOW_MAP_SIZE_X;

    constexpr float TEXEL_SIZE_Z = (SHADOW_MAP_AREA_Z * 2.0f) / SHADOW_MAP_SIZE_Y;

    // プレイヤー位置をテクセル単位に丸める
    const float snappedX = std::round(targetPos.x / TEXEL_SIZE_X) * TEXEL_SIZE_X;

    const float snappedZ = std::round(targetPos.z / TEXEL_SIZE_Z) * TEXEL_SIZE_Z;

    // 描画範囲を設定
    const VECTOR areaMin = VGet(
        snappedX - SHADOW_MAP_AREA_X,
        targetPos.y - SHADOW_MAP_AREA_Y,
        snappedZ - SHADOW_MAP_AREA_Z
    );

    const VECTOR areaMax = VGet(
        snappedX + SHADOW_MAP_AREA_X,
        targetPos.y + SHADOW_MAP_AREA_Y,
        snappedZ + SHADOW_MAP_AREA_Z
    );

    SetShadowMapDrawArea(m_Handle, areaMin, areaMax);
}

void ShadowMap::Fin()
{
    if (m_Handle != 0)
    {
        DeleteShadowMap(m_Handle);
        m_Handle = 0;
    }
}

void ShadowMap::StartDrawShadowMap()
{
    ShadowMap_DrawSetup(m_Handle);
}

void ShadowMap::EndDrawShadowMap()
{
    ShadowMap_DrawEnd();
}

void ShadowMap::StartAppearsShadowMap()
{
    SetUseShadowMap(0, m_Handle);
}

void ShadowMap::EndAppearsShadowMap()
{
    SetUseShadowMap(0, -1);
}
