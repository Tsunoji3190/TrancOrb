#include "pch.h"
#include "Player.h"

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
    , m_fevertime{0},
      m_feverInterval{0}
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

}

void Player::Update(float elapsedTime)
{
    //↓最終これだけになるはず
    //m_state->Update(elapsedTime);


    auto kb = Keyboard::Get().GetState();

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

    //対応したキーごとに移動する方向を変える
    if (kb.W)
        m_direction += SimpleMath::Vector3::Forward;
    if (kb.S)
        m_direction += SimpleMath::Vector3::Backward;
    if (kb.A)
        m_direction += SimpleMath::Vector3::Left;
    if (kb.D)
        m_direction += SimpleMath::Vector3::Right;


    //向きを取得して移動させる
    if (m_direction.LengthSquared() > 0.0f)
    {
        m_direction.Normalize();
        SimpleMath::Vector3 worldDir = SimpleMath::Vector3::Transform(m_direction, rotY);

        m_velocity.x = worldDir.x * GetStatus().speed;
        m_velocity.z = worldDir.z * GetStatus().speed;
    }
    else
    {
        m_velocity.x = 0.0f;
        m_velocity.z = 0.0f;
    }

    //スペースキーでジャンプ
    if (m_gameContext.keyboardTracker.pressed.Space && m_isGround)
    {
        m_gameContext.audio.PlayOneShot("Jump");
        m_velocity.y = GetStatus().jump;
        m_isGround = false;

    }
    else if (m_velocity.y>=0 && !m_isGround)
    {
        //落下させる
        m_velocity.y -= 0.05 * elapsedTime;
    }

    // 重力を速度に加える
    if (!m_isGround)
    {
        m_velocity.y -= Itsuki::Physics::GRAVITY * elapsedTime;
    }

    //位置の計算を行う
    m_position += m_velocity * elapsedTime;

    //一定のところまで落下したら
    if (m_position.y <= -10)
    {
        //初期位置へ戻す
        m_position = {0, 1, 0};

    }

    // 当たり判定も移動させる
    m_collider->SetPosition(m_position);


    //もしフィーバースキルがアンロックされていて、Intervalが終わっていてEキーが押されたら
    if (m_unlockedSkills.contains(SkillID::fever) && m_feverInterval<0 && kb.E)
    {
        //フィーバー状態にする
        SetFever(true);

        //インターバルを戻しておく
        m_feverInterval = m_maxFeverInterval;
    }

    //フィーバー状態だったら
    if (GetFever())
    {
        //フィーバー時間を経過させる
        m_feverelapsed += elapsedTime;
        
        //制限時間に達したら
        if (m_feverelapsed > m_fevertime)
        {
            //フィーバータイムを終了する
            SetFever(false);

            //リセットしておく
            m_feverelapsed = 0;
        }
    }
    else    //ちがかったら
    {
        //インターバルを減らす
        m_feverInterval -= elapsedTime;
    }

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
