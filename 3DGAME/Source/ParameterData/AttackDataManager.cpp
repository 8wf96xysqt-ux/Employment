#include "AttackDataManager.h"
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <Windows.h>
#include <string>
#include <stdexcept>

AttackDataManager* AttackDataManager::m_Instance = nullptr;

AttackDataManager::AttackDataManager()
{
}

AttackDataManager::~AttackDataManager()
{
}

void AttackDataManager::Load()
{
    std::ifstream file("Data/Parameter/PlayerAttack.csv");

    if (!file.is_open())
    {
        OutputDebugStringA("Error: Failed to load PlayerAttack.csv.\n");
        return;
    }

    // 文字列から攻撃タイプへの変換用マップ
    static const std::unordered_map<std::string, PlayerAttackType> typeMap = {
        {"Ground1", PlayerAttackType::GROUND_1},
        {"Ground2", PlayerAttackType::GROUND_2},
        {"Air1", PlayerAttackType::AIR_1},
        {"Air2", PlayerAttackType::AIR_2},
        {"Dash1", PlayerAttackType::DASH_1},
        {"Dash2", PlayerAttackType::DASH_2},
        {"Hover", PlayerAttackType::HOVER}
    };

    // 文字列からアニメーションタイプへの変換用マップ
    static const std::unordered_map<std::string, PlayerAnimationType> animMap = {
        {"GDCOMBO1", PLAYER_ANIMATION_GDCOMBO1},
        {"GDCOMBO2", PLAYER_ANIMATION_GDCOMBO2},
        {"AIRCOMBO1", PLAYER_ANIMATION_AIRCOMBO1},
        {"AIRCOMBO2", PLAYER_ANIMATION_AIRCOMBO2},
        {"DASHCOMBO1", PLAYER_ANIMATION_DASHCOMBO1},
        {"DASHCOMBO2", PLAYER_ANIMATION_DASHCOMBO2},
        {"HOVER", PLAYER_ANIMATION_HOVER}
    };

    std::string line;
    int lineNumber = 1;

    // ヘッダー行を読み飛ばす
    std::getline(file, line);

    m_AttackData.clear();
    m_AttackData.reserve(16);

    while (std::getline(file, line))
    {
        lineNumber++;

        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line);
        std::string value;
        AttackData data;

        // 攻撃名の取得
        if (!std::getline(ss, data.name, ','))
        {
            OutputDebugStringA(
                ("Error: Attack name is missing. Line: "
                    + std::to_string(lineNumber) + "\n").c_str()
            );
            continue;
        }

        // 攻撃タイプへの変換
        auto typeIt = typeMap.find(data.name);

        if (typeIt == typeMap.end())
        {
            OutputDebugStringA(
                ("Warning: Unknown attack type. Name: " + data.name
                    + " Line: " + std::to_string(lineNumber) + "\n").c_str()
            );
            continue;
        }

        data.type = typeIt->second;

        // アニメーション名の取得
        if (!std::getline(ss, value, ','))
        {
            OutputDebugStringA(
                ("Error: Animation name is missing. Line: "
                    + std::to_string(lineNumber) + "\n").c_str()
            );
            continue;
        }

        // アニメーションタイプへの変換
        auto animIt = animMap.find(value);

        if (animIt == animMap.end())
        {
            OutputDebugStringA(
                ("Warning: Unknown animation name. Name: " + value
                    + " Line: " + std::to_string(lineNumber) + "\n").c_str()
            );
            continue;
        }

        data.animation = animIt->second;

        try
        {
            // アニメーション速度
            if (!std::getline(ss, value, ','))
            {
                OutputDebugStringA(
                    ("Error: Attack data is missing. Line: "
                        + std::to_string(lineNumber) + "\n").c_str()
                );
                continue;
            }
            data.animationSpeed = std::stof(value);

            // 攻撃開始時間
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("start");
            data.start = std::stof(value);

            // 攻撃継続時間
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("duration");
            data.duration = std::stof(value);

            // ダメージ
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("damage");
            data.damage = std::stoi(value);

            // 攻撃間隔
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("interval");
            data.interval = std::stoi(value);

            // コンボ受付率
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("chainRate");
            data.chainRate = std::stof(value);

            // 攻撃中の移動速度
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("moveSpeed");
            data.moveSpeed = std::stof(value);

            // 当たり判定サイズ
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("hitboxSizeX");
            data.hitboxSizeX = std::stof(value);

            if (!std::getline(ss, value, ','))
                throw std::runtime_error("hitboxSizeY");
            data.hitboxSizeY = std::stof(value);

            if (!std::getline(ss, value, ','))
                throw std::runtime_error("hitboxSizeZ");
            data.hitboxSizeZ = std::stof(value);

            // 当たり判定位置
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("hitboxOffsetX");
            data.hitboxOffsetX = std::stof(value);

            if (!std::getline(ss, value, ','))
                throw std::runtime_error("hitboxOffsetY");
            data.hitboxOffsetY = std::stof(value);

            if (!std::getline(ss, value, ','))
                throw std::runtime_error("hitboxOffsetZ");
            data.hitboxOffsetZ = std::stof(value);

            // 攻撃判定の射程
            if (!std::getline(ss, value, ','))
                throw std::runtime_error("rayLength");
            data.rayLength = std::stof(value);
        }
        catch (const std::exception& e)
        {
            OutputDebugStringA(
                ("Error: Failed to load attack data. Line: "
                    + std::to_string(lineNumber)
                    + " Reason: " + e.what() + "\n").c_str()
            );
            continue;
        }

        m_AttackData.push_back(data);
    }
}

const AttackData* AttackDataManager::GetAttackData(PlayerAttackType type) const
{
    for (const auto& data : m_AttackData)
    {
        if (data.type == type)
        {
            return &data;
        }
    }

    return nullptr;
}