#pragma once
#include "DxLib.h"

class CollisionAABB;
class CollisionOBB;
class CollisionCylinder;

class StageObject
{
public:
    StageObject();
    virtual ~StageObject();
    virtual void Start();
    void Load(const char* fileName);
    virtual void Update();
    void Draw();
    virtual void Fin();
    virtual StageObject* Clone() = 0;

    CollisionAABB* GetAABB() const { return m_AABB; }

    // OBBを持たないオブジェクトはnullptrを返す
    virtual CollisionOBB* GetOBB() const { return nullptr; }

    // Cylinderを持たないオブジェクトはnullptrを返す
    virtual CollisionCylinder* GetCylinder() const { return nullptr; }

    void SetTransform(VECTOR pos, VECTOR rot, VECTOR scale) { m_Pos = pos; m_Rot = rot; m_Scale = scale; }

    //透明化の対象か
    virtual bool IsOcclusionTarget() { return false; }

    // カメラ位置調整の対象か
    virtual bool IsCameraCollisionTarget() const { return false; }

    void SetTransparency(float alpha) { m_TargetAlpha = alpha; }
    float GetTransparency() const { return m_Alpha; }

    // 敵の経路探索で障害物として扱うか
    virtual bool IsPathfindingTarget() const { return false; }

protected:
    int m_Handle;
    VECTOR m_Pos;
    VECTOR m_Rot;
    VECTOR m_Scale;
    CollisionAABB* m_AABB;

    float m_Alpha = 255.0f;
    float m_TargetAlpha = 255.0f;
};