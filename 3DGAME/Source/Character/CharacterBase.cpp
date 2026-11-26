#include "CharacterBase.h"
#include "../Collision/CollisionAABB.h"
#include "../StageObject/StageObject.h"
#include "../FPS/FPS.h"
#include "../Collision/CollisionOBB.h"
#include "../Collision/CollisionCylinder.h"
#include <corecrt_math.h>

// コンストラクタ
CharacterBase::CharacterBase()
    : m_Pos(VGet(0.0f, 0.0f, 0.0f))
    , m_Rot(VGet(0.0f, 0.0f, 0.0f))
    , m_PrevPos(VGet(0.0f, 0.0f, 0.0f))
    , m_Handle(-1)
    , m_Scale(VGet(1.0f, 1.0f, 1.0f))
    , m_Move(VGet(0.0f, 0.0f, 0.0f))
    , m_AABB(nullptr)
    , m_GroundObject(nullptr)
    , m_HitStageObjects()
    , m_IsGround(true)
    , m_HP(1)
    , m_MaxHP(1)
    , m_IsDead(false)
{
}

// デストラクタ
CharacterBase::~CharacterBase()
{
}

// ダメージ処理
void CharacterBase::TakeDamage(int damage)
{
    // 死亡中・無敵中・不正なダメージは無視
    if (IsDead() || IsInvincible() || damage <= 0)
    {
        return;
    }

    m_HP -= damage;

    if (m_HP <= 0)
    {
        m_HP = 0;
        Die();
    }
}

// 死亡処理
void CharacterBase::Die()
{
    m_IsDead = true;
}

// 無敵開始
void CharacterBase::StartInvincible(float time)
{
    m_InvincibleTimer.Start(time);
}

// 無敵終了
void CharacterBase::EndInvincible()
{
    m_InvincibleTimer.Reset();
}

// 重力停止
void CharacterBase::StopGravity()
{
    m_Gravity.Stop();
}

// 重力再開
void CharacterBase::ResetGravity()
{
    m_Gravity.Reset();
}

// 座標設定
void CharacterBase::SetPos(VECTOR pos)
{
    m_Pos = pos;
}

// 現在のアニメーション時間
float CharacterBase::GetAnimationNowTime() const
{
    return m_Animation.GetNowTime();
}

// アニメーション全体の時間
float CharacterBase::GetAnimationTotalTime() const
{
    return m_Animation.GetTotalTime();
}

// 回転設定
void CharacterBase::SetRot(VECTOR rot)
{
    m_Rot = rot;
}

// 目標方向へ回転
void CharacterBase::RotateToward(float targetYaw, float rotationSpeed)
{
    targetYaw = RotCap(targetYaw);

    float difference = targetYaw - m_Rot.y;

    if (difference > DX_PI_F)
    {
        difference -= DX_TWO_PI_F;
    }
    else if (difference < -DX_PI_F)
    {
        difference += DX_TWO_PI_F;
    }

    if (fabsf(difference) <= rotationSpeed)
    {
        m_Rot.y = targetYaw;
    }
    else if (difference > 0.0f)
    {
        m_Rot.y += rotationSpeed;
    }
    else
    {
        m_Rot.y -= rotationSpeed;
    }

    m_Rot.y = RotCap(m_Rot.y);
}

float CharacterBase::RotCap(float rot)
{
    while (rot < 0.0f)
    {
        rot += DX_TWO_PI_F;
    }

    while (rot >= DX_TWO_PI_F)
    {
        rot -= DX_TWO_PI_F;
    }

    return rot;
}

// 無敵時間更新
void CharacterBase::UpdateInvincible()
{
    m_InvincibleTimer.Update(FPSSystem::GetDeltaTime());
}

// ステージ当たり判定の共通処理
void CharacterBase::ResolveStageCollisions(
    const std::vector<StageObject*>& objects)
{
    if (!m_AABB)
    {
        return;
    }

    // 前回の接触記録をクリア
    m_HitStageObjects.clear();

    // 前フレームに乗っていたオブジェクトを保存
    StageObject* previousGroundObject = m_GroundObject;

    m_GroundObject = nullptr;

    // 移動量の計算に使う時間補正値
    const float deltaTime = FPSSystem::GetDeltaTime();
    const float frameScale = TARGET_FPS * deltaTime;

    // オブジェクトの当たり判定を確認する
    const auto checkCollision = [this](const StageObject* obj)
    {
        if (!obj)
        {
            return false;
        }

        const CollisionAABB* objAABB = obj->GetAABB();

        if (objAABB)
        {
            return m_AABB->CheckAABB(objAABB);
        }

        const CollisionOBB* objOBB = obj->GetOBB();

        if (objOBB)
        {
            return m_AABB->CheckOBB(objOBB);
        }

        const CollisionCylinder* objCylinder = obj->GetCylinder();

        if (objCylinder)
        {
            return objCylinder->CheckAABB(m_AABB);
        }

        return false;
    };

    // X方向の移動と衝突判定
    const float prevX = m_Pos.x;

    m_Pos.x += m_Move.x * frameScale;

    for (auto obj : objects)
    {
        if (obj == previousGroundObject)
        {
            continue;
        }

        if (checkCollision(obj))
        {
            // 押し戻す前に接触オブジェクトを記録
            m_HitStageObjects.push_back(obj);

            m_Pos.x = prevX;
            break;
        }
    }

    // Y方向の移動と衝突判定
    bool hitGround = false;
    const float moveY = m_Move.y * frameScale;

    m_Pos.y += moveY;

    // プレイヤーの当たり判定情報
    const VECTOR playerLocalPos = m_AABB->GetLocalPos();
    const VECTOR playerSize = m_AABB->GetSize();

    for (auto obj : objects)
    {
        if (!checkCollision(obj))
        {
            continue;
        }

        // 押し戻す前に接触オブジェクトを記録
        m_HitStageObjects.push_back(obj);

        if (moveY < 0.0f)
        {
            float floorTop = 0.0f;

            const CollisionAABB* objAABB = obj->GetAABB();
            const CollisionOBB* objOBB = obj->GetOBB();
            const CollisionCylinder* objCylinder = obj->GetCylinder();

            if (objAABB)
            {
                floorTop =
                    objAABB->GetTargetPos().y +
                    objAABB->GetLocalPos().y +
                    objAABB->GetSize().y * 0.5f;
            }
            else if (objOBB)
            {
                floorTop =
                    objOBB->GetTargetPos().y +
                    objOBB->GetLocalPos().y +
                    objOBB->GetSize().y * 0.5f;
            }
            else if (objCylinder)
            {
                floorTop =
                    objCylinder->GetTargetPos().y +
                    objCylinder->GetLocalPos().y +
                    objCylinder->GetHeight() * 0.5f;
            }

            // プレイヤーの足元を床の上面に合わせる
            m_Pos.y =
                floorTop -
                playerLocalPos.y +
                playerSize.y * 0.5f;

            hitGround = true;
            m_GroundObject = obj;
        }
        else
        {
            // 上方向への衝突時は前フレームの位置に戻す
            m_Pos.y = m_PrevPos.y;
        }

        m_Move.y = 0.0f;
        break;
    }

    m_IsGround = hitGround;

    // Z方向の移動と衝突判定
    const float prevZ = m_Pos.z;

    m_Pos.z += m_Move.z * frameScale;

    for (auto obj : objects)
    {
        if (obj == previousGroundObject)
        {
            continue;
        }

        if (checkCollision(obj))
        {
            // 押し戻す前に接触オブジェクトを記録
            m_HitStageObjects.push_back(obj);

            m_Pos.z = prevZ;
            break;
        }
    }
}

// 座標取得
VECTOR CharacterBase::GetPos() const
{
    return m_Pos;
}

// 座標ポインタ取得
const VECTOR* CharacterBase::GetPosPtr() const
{
    return &m_Pos;
}

// 回転取得
VECTOR CharacterBase::GetRot() const
{
    return m_Rot;
}

// HP取得
int CharacterBase::GetHP() const
{
    return m_HP;
}

// 最大HP取得
int CharacterBase::GetMaxHP() const
{
    return m_MaxHP;
}

// 死亡状態取得
bool CharacterBase::IsDead() const
{
    return m_IsDead;
}

// 無敵状態取得
bool CharacterBase::IsInvincible() const
{
    return m_InvincibleTimer.IsRunning();
}

// 接地状態取得
bool CharacterBase::IsGround() const
{
    return m_IsGround;
}

// 接地状態設定
void CharacterBase::SetGround(bool value)
{
    m_IsGround = value;
}
