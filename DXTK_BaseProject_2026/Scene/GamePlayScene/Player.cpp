#include "pch.h"
#include "Player.h"
#include"PlayerState/PlayerStand.h"
#include"PlayerState/PlayerWalk.h"
#include"PlayerState/PlayerJump.h"

using namespace DirectX;

Player::Player(const GameContext& gameContext, const DirectX::SimpleMath::Matrix& view,
               const DirectX::SimpleMath::Matrix& projection, DirectX::Model* pModel,
               std::unique_ptr<Itsuki::Collider> collider)
    : m_gameContext(gameContext)
    , m_view(view)
    , m_projection(projection)
    , m_pModel(pModel)
    , m_position(.0,.0,.0) 
    , m_velocity(.0f,.0f,.0f)
    , m_facingAngleRad(.0f, .0f, .0f)
    , m_isGround{true}
    , m_isCleared{false}
    , m_feverelapsed{0}
    , m_isfevered{false}
    , m_fevertime{0}
    , m_feverInterval{0}
    , m_state{nullptr}
{
    //当たり判定を設定する
    SetCollider(std::move(collider));


}

Player::~Player()
{
}

void Player::Initialze()
{

    m_status.speed = MOVE_SPEED;
    m_status.jump = JUMP_SPEED;
    m_status.luck = 0;
    m_status.haveFruit = 0;

    //フィーバー関連の初期化
    m_maxFeverInterval = FIRST_FEVER_INTERVAL;
    m_feverInterval = m_maxFeverInterval;
    m_feverelapsed = 0;
    m_fevertime = MAX_FEVER_TIME;
    m_isfevered = false;


    //クリア判定の初期化
    m_isCleared = false;

    //位置の設定
    SetPosition(m_collider->GetParam().pos);

    AddPlayerState(State::Stand, std::make_unique<PlayerStand>(this));
    AddPlayerState(State::Walk, std::make_unique<PlayerWalk>(this));
    AddPlayerState(State::Jump, std::make_unique<PlayerJump>(this));

    //最初のステートを”立ち”に設定する
    ChangePlayerState(State::Stand);

}

void Player::Update(float elapsedTime)
{

    // マウスの取得
    auto state = Mouse::Get().GetState();
    
    // マウスの更新
    m_mouse.Update(state);


    // マウスの相対移動量（Relative モード時）
    float dx = state.x;
    float dy = state.y;

    if (m_nextmousedelta)
    {
        dx = 0.0f;
        dy = 0.0f;
        m_nextmousedelta = false;
    }

    const float mouseSensitivity = 0.005f; // 調整用

    // Yaw（左右回転）
    m_facingAngleRad.y -= dx * mouseSensitivity;
    // Pitch（上下回転）
    m_facingAngleRad.x -= dy * mouseSensitivity;
    // ピッチの制限（上下向きすぎ防止）
    m_facingAngleRad.x = std::clamp(m_facingAngleRad.x, XMConvertToRadians(-80.0f), XMConvertToRadians(80.0f));

    // 回転行列を作成する
    SimpleMath::Matrix rotY = SimpleMath::Matrix::CreateRotationY(m_facingAngleRad.y);

    //移動する方向の初期化
    m_direction = SimpleMath::Vector3::Zero;


    // ↓最終これだけになるはず
    m_state->Update(elapsedTime);



    ////もしフィーバースキルがアンロックされていて、Intervalが終わっていてEキーが押されたら
    //if (m_unlockedSkills.contains(SkillID::fever) && m_feverInterval<0 && kb.E)
    //{
    //    //フィーバー状態にする
    //    SetFever(true);

    //    //インターバルを戻しておく
    //    m_feverInterval = m_maxFeverInterval;
    //}

    ////フィーバー状態だったら
    //if (GetFever())
    //{
    //    //フィーバー時間を経過させる
    //    m_feverelapsed += elapsedTime;
    //    
    //    //制限時間に達したら
    //    if (m_feverelapsed > m_fevertime)
    //    {
    //        //フィーバータイムを終了する
    //        SetFever(false);

    //        //リセットしておく
    //        m_feverelapsed = 0;
    //    }
    //}
    //else    //ちがかったら
    //{
    //    //インターバルを減らす
    //    m_feverInterval -= elapsedTime;
    //}

}

void Player::Render()
{
    SimpleMath::Matrix world;

    // ワールド行列を作成する
    world = SimpleMath::Matrix::CreateRotationY(m_facingAngleRad.y) * 
            SimpleMath::Matrix::CreateTranslation(m_position);

    // モデルの描画
    m_pModel->Draw(m_gameContext.deviceResources.GetD3DDeviceContext(), m_gameContext.commonStates, world, m_view,
                   m_projection);

    Imase::DebugRenderer& debugRenderer = m_gameContext.debugRenderer;

   //向きを知る
   //std::wstring textX = L"Xradius: " + std::to_wstring(m_facingAngleRad.x);

   //debugRenderer.DrawText({0, 500.0f},textX);

}
