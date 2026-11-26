
#pragma once

#include "DxLib.h"

class CollisionOBB
{
public:
    CollisionOBB();
    ~CollisionOBB();

    void Draw();

    // 座標設定
    void SetTargetPos(const VECTOR* pTargetPos)
    {
        m_TargetPos = pTargetPos;
    }

    void SetLocalPos(VECTOR localPos)
    {
        m_LocalPos = localPos;
    }

    void SetSize(VECTOR size)
    {
        m_Size = size;
    }

    // Y軸回転設定（ラジアン）
    void SetRotation(float rotY)
    {
        m_RotY = rotY;
    }

    void SetActive(bool active)
    {
        m_IsActive = active;
    }

    // 取得
    VECTOR GetTargetPos() const { return *m_TargetPos; }
    VECTOR GetLocalPos() const { return m_LocalPos; }
    VECTOR GetSize() const { return m_Size; }

    float GetRotation() const { return m_RotY; }

    bool IsActive() const { return m_IsActive; }

    // 衝突判定
    bool CheckOBB(const CollisionOBB* other) const;

    bool CheckRayHit(
        VECTOR rayStart,
        VECTOR rayEnd,
        float* outT = nullptr
    ) const;

private:
    // 対象の座標
    const VECTOR* m_TargetPos = nullptr;

    // ローカル座標
    VECTOR m_LocalPos = VGet(0.0f, 0.0f, 0.0f);

    // サイズ
    VECTOR m_Size = VGet(0.0f, 0.0f, 0.0f);

    // Y軸回転角度（ラジアン）
    float m_RotY = 0.0f;

    // アクティブ状態
    bool m_IsActive = false;
};
