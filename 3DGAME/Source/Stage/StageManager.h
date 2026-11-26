#pragma once
#include <vector>
#include <string>
#include "StageParameter.h"

// ステージの読み込みと各オブジェクトの配置を管理するクラス
class StageManager
{
public:
    // デストラクタ
    ~StageManager();

    // マネージャーのインスタンス（実体）を取得する関数（シングルトン設計）
    static StageManager* GetInstance()
    {
        if (m_Instance == nullptr) {
            m_Instance = new StageManager();
        }
        return m_Instance;
    }

    // 使い終わったマネージャーのインスタンスを削除する関数
    static void DeleteInstance()
    {
        if (m_Instance != nullptr) {
            delete m_Instance;
            m_Instance = nullptr;
        }
    }

    void Load(const char* fileName);
    void Start();
    void ResetEnemies();  // 敵を初期配置に戻す
    void Draw();
    void Fin();

    // イベントトリガーの配置データを取得
    const std::vector<EventTriggerObject>& GetEventTriggers() const
    {
        return m_EventTriggers;
    }

private:
    // コンストラクタ（外部からの生成を禁止）
    StageManager();

    // 唯一のマネージャー実体を指す静的ポインタ変数
    static StageManager* m_Instance;

    // JSONから読み込んだ初期配置データ
    std::vector<GameObject> m_Objects;
    std::vector<EnemyObject> m_Enemies;
    std::vector<GimmickObject> m_Gimmicks;
    std::vector<EventTriggerObject> m_EventTriggers;
};