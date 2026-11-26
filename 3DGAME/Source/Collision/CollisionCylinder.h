#pragma once

#include "DxLib.h"

class CollisionAABB;
class CollisionSphere;
class CollisionOBB;

class CollisionCylinder
{
public:
    CollisionCylinder();
    ~CollisionCylinder();

public:
    void Draw();

public:
    void SetTargetPos(const VECTOR* targetPos) { m_TargetPos = targetPos; }
    void SetLocalPos(VECTOR localPos) { m_LocalPos = localPos; }
    void SetRadius(float radius) { m_Radius = radius; }
    void SetHeight(float height) { m_Height = height; }
    void SetActive(bool active) { m_IsActive = active; }

    VECTOR GetTargetPos() const { return *m_TargetPos; }
    VECTOR GetLocalPos() const { return m_LocalPos; }

    float GetRadius() const { return m_Radius; }
    float GetHeight() const { return m_Height; }

    bool IsActive() const { return m_IsActive; }

public:
    bool CheckCylinder(const CollisionCylinder* other) const;
    bool CheckAABB(const CollisionAABB* aabb) const;
    bool CheckSphere(const CollisionSphere* sphere) const;
    bool CheckOBB(const CollisionOBB* obb) const;
    bool CheckRayHit(
        VECTOR rayStart,
        VECTOR rayEnd,
        float* outT = nullptr) const;

private:
    // 対象の座標
    const VECTOR* m_TargetPos;

    // 対象の座標を原点としたローカル座標
    VECTOR m_LocalPos;

    // 円柱の半径
    float m_Radius;

    // 円柱の高さ
    float m_Height;

    // アクティブか
    bool m_IsActive;
};