
#include "DxLib.h"
#include "PlayScene.h"
#include "../Scene/SceneManager.h"
#include "../Input/Input.h"
#include "../Collision/CollisionManager.h"
#include "../Player/PlayerManager.h"
#include "../Player/Player.h"
#include "../Camera/CameraManager.h"
#include "../Stage/StageManager.h"
#include "../StageObject/StageObjectManager.h"
#include "../Gimmick/GimmickManager.h"
#include "../MyEffekseer/EffekseerManager.h"
#include "../ParameterData/AttackDataManager.h"
#include "../ShadowMap/ShadowMap.h"
#include "../ParameterData/PlayerDataManager.h"
#include "../Enemy/EnemyManager.h"

PlayScene::PlayScene() : SceneBase()
{
}

PlayScene::~PlayScene()
{
    Fin();
}

void PlayScene::Init()
{

     // Zバッファを有効にする
    SetUseZBuffer3D(TRUE);
    // Zバッファへの書き込みを有効にする
    SetWriteZBuffer3D(TRUE);

    // コリジョンマネージャー生成
    CollisionManager::CreateInstance();

    // プレイヤーデータ生成・ロード
    PlayerDataManager::CreateInstance();
    PlayerDataManager::GetInstance()->Load();

    // アタックマネージャー生成・ロード
    AttackDataManager::CreateInstance();
    AttackDataManager::GetInstance()->Load();

    // Effekseer初期化
    EffekseerManager::CreateInstence();
    EffekseerManager::GetInstance()->Setup();
    EffekseerManager::GetInstance()->Init();

    // プレイヤー生成
    PlayerManager::CreateInstance();
    PlayerManager::GetInstance()->CreatePlayer();
    PlayerManager::GetInstance()->Init();

    // カメラ生成
    CameraManager::CreateInstance();
    CameraManager::GetInstance()->CreateCamera();
    CameraManager::GetInstance()->Init();

    // ステージオブジェクト生成・初期化
    StageObjectManager::CreateInstance();
    StageObjectManager::GetInstance()->Init();

    // ギミックマネージャー生成・初期化
    GimmickManager::CreateInstance();
    GimmickManager::GetInstance()->Init();

    // エネミーマネージャー生成
    EnemyManager::CreateInstance();
    EnemyManager::GetInstance()->Init();

    // シャドウマップ生成
    ShadowMap::CreateInstance();
    ShadowMap::GetInstance()->Init();
}

void PlayScene::Load()
{
    // プレイヤーロード
    PlayerManager::GetInstance()->Load();

    // カメラロード
    CameraManager::GetInstance()->Load();

    // ステージオブジェクトロード
    StageObjectManager::GetInstance()->Load();

    // ステージロード
    StageManager::GetInstance()->Load("Data/Stage/SampleScene.json");

    // ギミックロード
    GimmickManager::GetInstance()->Load();

    // エネミーロード
    EnemyManager::GetInstance()->Load();

    // Effekseerロード
    EffekseerManager::GetInstance()->Load();
}

void PlayScene::Start()
{
    // Effekseer開始
    EffekseerManager::GetInstance()->Start();

    // ステージ生成
    StageManager::GetInstance()->Start();

    // ステージオブジェクト開始
    StageObjectManager::GetInstance()->Start();

    // ギミック開始
    GimmickManager::GetInstance()->Start();

    // プレイヤー開始
    PlayerManager::GetInstance()->Start();

    // エネミー開始
    EnemyManager::GetInstance()->Start();

    // カメラ開始
    CameraManager::GetInstance()->Start();
}
void PlayScene::Step()
{
    // ギミック更新（移動床を先に移動させる）
    GimmickManager::GetInstance()->Update();

    // プレイヤー入力・共通処理
    PlayerManager::GetInstance()->Step();

    // エネミー入力・共通処理
    EnemyManager::GetInstance()->Step();

    // 当たり判定
    CollisionManager::GetInstance()->CheckCollision();

    // Effekseer更新
    EffekseerManager::GetInstance()->Step();
}
void PlayScene::Update()
{
    // カメラ更新
    CameraManager::GetInstance()->Update();

    // ステージオブジェクト更新
    StageObjectManager::GetInstance()->Update();

    // プレイヤー更新
    PlayerManager::GetInstance()->Update();

    // プレイヤー取得
    Player* player = PlayerManager::GetInstance()->GetPlayer();

    // シャドウマップをプレイヤーに追従
    if (player != nullptr)
    {
        ShadowMap::GetInstance()->Update(player->GetPos());
    }

    // プレイヤーが復活したら敵を再配置
    if (player != nullptr && player->HasRespawned())
    {
        StageManager::GetInstance()->ResetEnemies();
        player->ResetRespawned();
    }

    // エネミー更新
    EnemyManager::GetInstance()->Update();

    // Effekseer更新
    EffekseerManager::GetInstance()->Update();
}
void PlayScene::Draw()
{
    ShadowMap* shadowMap = ShadowMap::GetInstance();

    // シャドウマップへの書き込み開始
    shadowMap->StartDrawShadowMap();

    // 影を落とすオブジェクトを描画
    PlayerManager::GetInstance()->Draw();
    EnemyManager::GetInstance()->Draw();

    StageObjectManager::GetInstance()->Draw();
    GimmickManager::GetInstance()->Draw();
    StageManager::GetInstance()->Draw();

    // シャドウマップへの書き込み終了
    shadowMap->EndDrawShadowMap();


    // 通常描画開始（シャドウマップを反映）
    shadowMap->StartAppearsShadowMap();

    PlayerManager::GetInstance()->Draw();
    EnemyManager::GetInstance()->Draw();

    StageObjectManager::GetInstance()->Draw();
    GimmickManager::GetInstance()->Draw();
    StageManager::GetInstance()->Draw();

    // シャドウマップの反映終了
    shadowMap->EndAppearsShadowMap();

    CameraManager::GetInstance()->Draw();

    EffekseerManager::GetInstance()->Draw();

    CollisionManager::GetInstance()->Draw();

    PlayerManager::GetInstance()->DrawDebug();
    EnemyManager::GetInstance()->DrawDebug();
}

void PlayScene::Fin()
{

     // Zバッファを有効にする
    SetUseZBuffer3D(TRUE);
    // Zバッファへの書き込みを有効にする
    SetWriteZBuffer3D(TRUE);

    // アタックデータ削除
    AttackDataManager::DeleteInstance();

    // プレイヤー終了
    if (PlayerManager::GetInstance())
    {
        PlayerManager::GetInstance()->Fin();
        PlayerManager::DeleteInstance();
    }

    // カメラ終了
    if (CameraManager::GetInstance())
    {
        CameraManager::GetInstance()->Fin();
        CameraManager::DeleteInstance();
    }

    // エネミー終了
    if (EnemyManager::GetInstance())
    {
        EnemyManager::GetInstance()->Fin();
        EnemyManager::DeleteInstance();
    }

    // ギミック削除
    GimmickManager::DeleteInstance();

    // ステージオブジェクト削除
    StageObjectManager::DeleteInstance();

    // ステージ削除
    StageManager::DeleteInstance();

    // コリジョンマネージャー削除
    CollisionManager::DeleteInstance();

    // シャドウマップ削除
    ShadowMap::DeleteInstance();

    // Effekseer終了
    EffekseerManager::DeleteInstance();
}
