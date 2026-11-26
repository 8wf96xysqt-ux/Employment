#include "CollisionCylinder.h"
#include "CollisionAABB.h"
#include "CollisionSphere.h"
#include "CollisionOBB.h"
#include "../MyMath/MyMath.h"
#include <cmath>
#include <algorithm>

namespace
{
    constexpr int CYLINDER_DIVISION = 24;
    constexpr float PI = 3.14159265358979323846f;
}

CollisionCylinder::CollisionCylinder()
    : m_TargetPos(nullptr)
    , m_LocalPos(VGet(0.0f, 0.0f, 0.0f))
    , m_Radius(0.0f)
    , m_Height(0.0f)
    , m_IsActive(false)
{
}

CollisionCylinder::~CollisionCylinder()
{
}

void CollisionCylinder::Draw()
{
#ifdef _DEBUG

    if (!m_IsActive || !m_TargetPos)
        return;

    const VECTOR center =
        MyMath::VecAdd(*m_TargetPos, m_LocalPos);

    const float halfHeight = m_Height * 0.5f;

    const float topY = center.y + halfHeight;
    const float bottomY = center.y - halfHeight;

    const int color = GetColor(0, 255, 255);

    for (int i = 0; i < CYLINDER_DIVISION; i++)
    {
        const float angle1 =
            2.0f * PI * i / CYLINDER_DIVISION;

        const float angle2 =
            2.0f * PI * (i + 1) / CYLINDER_DIVISION;

        const float x1 = cosf(angle1) * m_Radius;
        const float z1 = sinf(angle1) * m_Radius;

        const float x2 = cosf(angle2) * m_Radius;
        const float z2 = sinf(angle2) * m_Radius;

        VECTOR top1 = VGet(center.x + x1, topY, center.z + z1);
        VECTOR top2 = VGet(center.x + x2, topY, center.z + z2);

        VECTOR bottom1 = VGet(center.x + x1, bottomY, center.z + z1);
        VECTOR bottom2 = VGet(center.x + x2, bottomY, center.z + z2);

        // è„ñ Ç∆â∫ñ 
        DrawLine3D(top1, top2, color);
        DrawLine3D(bottom1, bottom2, color);

        // ë§ñ 
        if (i % 3 == 0)
        {
            DrawLine3D(top1, bottom1, color);
        }
    }

#endif
}

bool CollisionCylinder::CheckCylinder(
    const CollisionCylinder* other) const
{
    if (!other || !m_IsActive || !other->IsActive())
        return false;

    if (!m_TargetPos || !other->m_TargetPos)
        return false;

    const VECTOR posA =
        MyMath::VecAdd(*m_TargetPos, m_LocalPos);

    const VECTOR posB =
        MyMath::VecAdd(*other->m_TargetPos, other->m_LocalPos);

    // Yï˚å¸ÇÃèdÇ»ÇËîªíË
    const float halfHeightA = m_Height * 0.5f;
    const float halfHeightB = other->m_Height * 0.5f;

    if (fabsf(posA.y - posB.y) > halfHeightA + halfHeightB)
        return false;

    // XZïΩñ ÇÃâ~ìØémÇÃîªíË
    const float dx = posA.x - posB.x;
    const float dz = posA.z - posB.z;

    const float radiusSum = m_Radius + other->m_Radius;

    return dx * dx + dz * dz <= radiusSum * radiusSum;
}

bool CollisionCylinder::CheckAABB(
    const CollisionAABB* aabb) const
{
    if (!aabb || !m_IsActive || !m_TargetPos)
        return false;

    const VECTOR center =
        MyMath::VecAdd(*m_TargetPos, m_LocalPos);

    const VECTOR aabbCenter =
        MyMath::VecAdd(aabb->GetTargetPos(), aabb->GetLocalPos());

    const VECTOR size = aabb->GetSize();

    // Yï˚å¸
    const float cylinderTop = center.y + m_Height * 0.5f;
    const float cylinderBottom = center.y - m_Height * 0.5f;

    const float aabbTop = aabbCenter.y + size.y * 0.5f;
    const float aabbBottom = aabbCenter.y - size.y * 0.5f;

    if (cylinderBottom > aabbTop || cylinderTop < aabbBottom)
        return false;

    // XZïΩñ ÇÃç≈ãﬂê⁄ì_
    const float minX = aabbCenter.x - size.x * 0.5f;
    const float maxX = aabbCenter.x + size.x * 0.5f;

    const float minZ = aabbCenter.z - size.z * 0.5f;
    const float maxZ = aabbCenter.z + size.z * 0.5f;

    const float closestX =
        (center.x < minX) ? minX :
        (center.x > maxX) ? maxX : center.x;

    const float closestZ =
        (center.z < minZ) ? minZ :
        (center.z > maxZ) ? maxZ : center.z;

    const float dx = center.x - closestX;
    const float dz = center.z - closestZ;

    return dx * dx + dz * dz <= m_Radius * m_Radius;
}

bool CollisionCylinder::CheckSphere(
    const CollisionSphere* sphere) const
{
    if (!sphere || !m_IsActive || !m_TargetPos)
        return false;

    const VECTOR center =
        MyMath::VecAdd(*m_TargetPos, m_LocalPos);

    const VECTOR sphereCenter =
        MyMath::VecAdd(sphere->GetTargetPos(), sphere->GetLocalPos());

    const float halfHeight = m_Height * 0.5f;

    // â~íåÇÃYîÕàÕì‡Ç…ãÖÇÃíÜêSÇ™Ç†ÇÈèÍçáÇ‡çló∂Ç∑ÇÈ
    const float closestY =
        (sphereCenter.y < center.y - halfHeight)
        ? center.y - halfHeight
        : (sphereCenter.y > center.y + halfHeight)
        ? center.y + halfHeight
        : sphereCenter.y;

    const float dx = sphereCenter.x - center.x;
    const float dy = sphereCenter.y - closestY;
    const float dz = sphereCenter.z - center.z;

    const float horizontalDistance =
        sqrtf(dx * dx + dz * dz);

    const float distanceOutside =
        horizontalDistance > m_Radius
        ? horizontalDistance - m_Radius
        : 0.0f;

    const float distanceSq =
        distanceOutside * distanceOutside + dy * dy;

    const float radius = sphere->GetRadius();

    return distanceSq <= radius * radius;
}

bool CollisionCylinder::CheckOBB(
    const CollisionOBB* obb) const
{
    if (!obb || !m_IsActive || !m_TargetPos || !obb->IsActive())
        return false;

    const VECTOR center =
        MyMath::VecAdd(*m_TargetPos, m_LocalPos);

    const VECTOR obbCenter =
        MyMath::VecAdd(obb->GetTargetPos(), obb->GetLocalPos());

    const VECTOR size = obb->GetSize();

    // Yï˚å¸ÇÃèdÇ»ÇË
    const float cylinderTop = center.y + m_Height * 0.5f;
    const float cylinderBottom = center.y - m_Height * 0.5f;

    const float obbTop = obbCenter.y + size.y * 0.5f;
    const float obbBottom = obbCenter.y - size.y * 0.5f;

    if (cylinderBottom > obbTop || cylinderTop < obbBottom)
        return false;

    // OBBÇÃÉçÅ[ÉJÉãç¿ïWÇ…ïœä∑
    const float rotation = obb->GetRotation();

    const float s = sinf(rotation);
    const float c = cosf(rotation);

    const float dx = center.x - obbCenter.x;
    const float dz = center.z - obbCenter.z;

    const float localX = dx * c - dz * s;
    const float localZ = dx * s + dz * c;

    const float halfX = size.x * 0.5f;
    const float halfZ = size.z * 0.5f;

    // OBBì‡ÇÃç≈ãﬂê⁄ì_
    const float closestX =
        (localX < -halfX) ? -halfX :
        (localX > halfX) ? halfX : localX;

    const float closestZ =
        (localZ < -halfZ) ? -halfZ :
        (localZ > halfZ) ? halfZ : localZ;

    const float nearestX = localX - closestX;
    const float nearestZ = localZ - closestZ;

    return nearestX * nearestX + nearestZ * nearestZ
        <= m_Radius * m_Radius;
}

bool CollisionCylinder::CheckRayHit(
    VECTOR rayStart,
    VECTOR rayEnd,
    float* outT) const
{
    if (!m_TargetPos || !m_IsActive)
    {
        return false;
    }

    const VECTOR center = VAdd(*m_TargetPos, m_LocalPos);

    // â~íåÇÃíÜêSÇå¥ì_Ç∆ÇµÇΩRayÇ…ïœä∑
    const VECTOR direction = VSub(rayEnd, rayStart);
    const VECTOR start = VSub(rayStart, center);

    const float halfHeight = m_Height * 0.5f;

    float nearestT = 1.0f;
    bool isHit = false;

    // â~íåë§ñ ÇÃîªíË
    const float a =
        direction.x * direction.x +
        direction.z * direction.z;

    const float b =
        2.0f * (start.x * direction.x +
            start.z * direction.z);

    const float c =
        start.x * start.x +
        start.z * start.z -
        m_Radius * m_Radius;

    if (a > 0.000001f)
    {
        const float discriminant = b * b - 4.0f * a * c;

        if (discriminant >= 0.0f)
        {
            const float sqrtD = std::sqrt(discriminant);

            const float t1 = (-b - sqrtD) / (2.0f * a);
            const float t2 = (-b + sqrtD) / (2.0f * a);

            const float candidates[] = { t1, t2 };

            for (float t : candidates)
            {
                if (t < 0.0f || t > 1.0f || t >= nearestT)
                {
                    continue;
                }

                const float hitY =
                    start.y + direction.y * t;

                if (hitY >= -halfHeight && hitY <= halfHeight)
                {
                    nearestT = t;
                    isHit = true;
                }
            }
        }
    }

    // â~íåè„â∫ÇÃäWÇÃîªíË
    if (std::fabs(direction.y) > 0.000001f)
    {
        const float capPositions[] =
        {
            -halfHeight,
             halfHeight
        };

        for (float capY : capPositions)
        {
            const float t = (capY - start.y) / direction.y;

            if (t < 0.0f || t > 1.0f || t >= nearestT)
            {
                continue;
            }

            const float hitX = start.x + direction.x * t;
            const float hitZ = start.z + direction.z * t;

            if (hitX * hitX + hitZ * hitZ <=
                m_Radius * m_Radius)
            {
                nearestT = t;
                isHit = true;
            }
        }
    }

    if (isHit && outT)
    {
        *outT = nearestT;
    }

    return isHit;
}