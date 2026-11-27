#pragma once
#include "DxLib.h"
#include "../Library/json/json.hpp"
#include <string>
#include <vector>

/// <summary>
/// Unityから出力された地形・背景などの一般オブジェクト用データ構造体
/// </summary>
struct GameObject
{
    int id = -1;
    VECTOR pos = {};
    VECTOR rot = {};
    VECTOR scale = {};
    std::string name = "";
};

/// <summary>
/// Unityから出力されたエネミー専用の移動経路パラメータ付きデータ構造体
/// </summary>
struct EnemyObject
{
    int id = -1;
    VECTOR pos = {};
    VECTOR rot = {};
    VECTOR scale = {};
    std::string name = "";

    // 移動経路制御パラメータ
    int movementType = 0;
    float circleRadius = 0.0f;
    bool clockwise = true;
    std::vector<VECTOR> patrolPoints;
};

/// <summary>
/// Unityから出力されたギミック専用データ
/// </summary>
struct GimmickObject
{
    int id = -1;
    VECTOR pos = {};
    VECTOR rot = {};
    VECTOR scale = {};
    std::string name = "";

    float moveSpeed = 0.0f;
    std::vector<VECTOR> pathPoints;

    float rotateSpeed = 0.0f;
    bool clockwise = true;
    int rotationAxis = 1;

    float bouncePower = 0.0f;

    // DamageFloor
    int damage = 1;
    float damageInterval = 1.0f;
    float damageBouncePower = 0.2f;

    // SpikeTrapCenter
    int spikeDamage = 1;
};

/// <summary>
/// Unityから出力されたイベントトリガー専用データ
/// </summary>
struct EventTriggerObject
{
    int id = -1;
    int type = 0;
    int checkPointID = 0;
    float range = 3.0f;
    VECTOR aabbSize = {};

    VECTOR pos = {};
    VECTOR rot = {};
    VECTOR scale = {};
    std::string name = "";
};

/// <summary>
/// Unityの配置アセットに対応する地形オブジェクトID定義
/// </summary>
enum LocateObjectID
{
    FLOOR_00,
    BLOCK_00,
    DIRT_FLOOR_01,
    GRASS_FLOOR_01,
    FENCE_00,
    HALF_BLOCK_00,
    SPAWN_POINT_00,
    ROPE_00,
    LOCATE_OBJECT_MAX
};

/// <summary>
/// Unityのエネミー個別アセットに対応するID定義
/// </summary>
enum EnemyObjectID
{
    NORMAL_ENEMY = 0,
    SPIKE_ENEMY = 1
};

/// <summary>
/// ギミック個別ID
/// Unity側のGimmickIDと順番を一致させる
/// </summary>
enum GimmickObjectID
{
    BOUNCE_FLOOR_00,
    MOVING_FLOOR_00,
    ROTATING_FLOOR_00,
    ROTATING_CROSS_FLOOR_00,
    DAMAGE_FLOOR_00,
    SPIKE_TRAP_CENTER_00,
    GIMMICK_OBJECT_MAX
};

/// <summary>
/// イベントトリガーの種類
/// </summary>
enum EventTriggerType
{
    CHECK_POINT,
    CAMERA_2D,
    CAMERA_3D,
    CAMERA_FIXED
};

/// <summary>
/// エネミーの巡回移動タイプ定義
/// </summary>
enum EnemyMovementType
{
    Circle = 0,
    Patrol = 1
};

/// <summary>
/// nlohmann/jsonの内包データをDxLibのVECTOR構造体に変換する
/// </summary>
inline void jsonConvXYZ(const nlohmann::json& j, VECTOR& v)
{
    v.x = j.value("x", 0.0f);
    v.y = j.value("y", 0.0f);
    v.z = j.value("z", 0.0f);
}

inline void ConvertRotation(VECTOR& rot)
{
    rot.x *= DX_PI_F / 180.0f;
    rot.y = (rot.y + 180.0f) * DX_PI_F / 180.0f;
    rot.z *= DX_PI_F / 180.0f;
}

/// <summary>
/// jsonから一般オブジェクトへの自動マッピング関数
/// </summary>
inline void from_json(const nlohmann::json& j, GameObject& obj)
{
    obj.id = j.value("id", 0);
    obj.name = j.value("name", "");

    jsonConvXYZ(j.at("position"), obj.pos);
    jsonConvXYZ(j.at("rotation"), obj.rot);
    jsonConvXYZ(j.at("scale"), obj.scale);

    ConvertRotation(obj.rot);
}

/// <summary>
/// jsonからエネミーオブジェクトへの自動マッピング関数
/// </summary>
inline void from_json(const nlohmann::json& j, EnemyObject& enemy)
{
    enemy.id = j.value("id", 0);
    enemy.name = j.value("name", "");

    jsonConvXYZ(j.at("position"), enemy.pos);
    jsonConvXYZ(j.at("rotation"), enemy.rot);
    jsonConvXYZ(j.at("scale"), enemy.scale);

    ConvertRotation(enemy.rot);

    // 移動パラメータ
    enemy.movementType = j.value("movementType", 0);
    enemy.circleRadius = j.value("circleRadius", 0.0f);
    enemy.clockwise = j.value("clockwise", true);

    // 巡回地点リスト
    enemy.patrolPoints.clear();

    if (j.contains("patrolPoints") && j.at("patrolPoints").is_array())
    {
        for (const auto& pointJson : j.at("patrolPoints"))
        {
            VECTOR pt = {};
            jsonConvXYZ(pointJson, pt);
            enemy.patrolPoints.push_back(pt);
        }
    }
}

/// <summary>
/// jsonからギミックオブジェクトへの自動マッピング関数
/// </summary>
inline void from_json(const nlohmann::json& j, GimmickObject& gimmick)
{
    gimmick.id = j.value("id", -1);
    gimmick.name = j.value("name", "");

    jsonConvXYZ(j.at("position"), gimmick.pos);
    jsonConvXYZ(j.at("rotation"), gimmick.rot);
    jsonConvXYZ(j.at("scale"), gimmick.scale);

    ConvertRotation(gimmick.rot);

    // 移動床用
    gimmick.moveSpeed = j.value("moveSpeed", 0.0f);

    gimmick.pathPoints.clear();

    if (j.contains("pathPoints") && j.at("pathPoints").is_array())
    {
        for (const auto& pointJson : j.at("pathPoints"))
        {
            VECTOR point = {};
            jsonConvXYZ(pointJson, point);
            gimmick.pathPoints.push_back(point);
        }
    }

    // 回転床用
    gimmick.rotateSpeed = j.value("rotateSpeed", 0.0f);
    gimmick.clockwise = j.value("clockwise", true);
    gimmick.rotationAxis = j.value("rotationAxis", 1);

    // 跳ねる床用
    gimmick.bouncePower = j.value("bouncePower", 0.0f);

    // ダメージ床用
    gimmick.damage = j.value("damage", 1);
    gimmick.damageInterval = j.value("damageInterval", 1.0f);
    gimmick.damageBouncePower = j.value("damageBouncePower", 0.2f);

    // スパイク用
    gimmick.spikeDamage = j.value("spikeDamage", 1);
}

/// <summary>
/// jsonからイベントトリガーオブジェクトへの自動マッピング関数
/// </summary>
inline void from_json(const nlohmann::json& j, EventTriggerObject& trigger)
{
    trigger.id = j.value("id", -1);
    trigger.type = j.value("type", 0);
    trigger.checkPointID = j.value("checkPointID", 0);
    trigger.range = j.value("range", 3.0f);
    trigger.name = j.value("name", "");

    jsonConvXYZ(j.at("position"), trigger.pos);
    jsonConvXYZ(j.at("rotation"), trigger.rot);
    jsonConvXYZ(j.at("scale"), trigger.scale);

    // カメラ切り替え用AABBサイズ
    if (j.contains("aabbSize") && j.at("aabbSize").is_object())
    {
        jsonConvXYZ(j.at("aabbSize"), trigger.aabbSize);
    }

    ConvertRotation(trigger.rot);
}
