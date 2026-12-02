#pragma once
#include "../../ItsukiLib/Obj.h"

#include"ItsukiLib/SphereCollider.h"
#include "GameContext.h"
#include <unordered_set>
#include "PlayerState/IPlayerState.h"
#include <utility>

class PlayerStand;
class PlayerWalk;


// プレイヤーが持っているスキル
enum class SkillID
{
    Dash = 0, // 走れるように
    Vacuum,   // 存在するフルーツをすべて吸い込む
    fever,    //  
};



class Player :public Obj
{
private:

    struct Status
    {
        // 移動の速さ
        float speed;

        // ジャンプ力の高さ
        float jump;

        // 運
        int luck;

        // 持っているフルーツの数
        int haveFruit;

        //掴む強さ
        int CarryPower = 1;
        
    };

public:

    // プレイヤーの基本動作
    enum class State
    {
        Walk,  // 歩いてる状態
        Jump,  // 飛んでいる状態
        Stand, // たっている状態
    };

public:

	Player(const GameContext& gameContext, const DirectX::SimpleMath::Matrix& view,
           const DirectX::SimpleMath::Matrix& projection, DirectX::Model* pModel,
           std::unique_ptr<Itsuki::Collider> collider);

	~Player();

    void Initialze();

	void Update(float elapsedTime) override;

	void Render();

	// 位置を取得する関数
    DirectX::SimpleMath::Vector3 GetPosition() const
    {
        return m_position;
    }

    //プレイヤーと当たり判定の位置を設定する
    void SetPosition(DirectX::SimpleMath::Vector3 position)
    {
        //位置を変える
        m_position = position;

    }

    // 速度を取得する関数
    DirectX::SimpleMath::Vector3 GetVelocity() const
    {
        return m_velocity;
    }

    //速度を設定する関数
    void SetVelocity(DirectX::SimpleMath::Vector3 velocity) 
    {
        m_velocity = velocity;
    }

    //移動の方向を返す
    DirectX::SimpleMath::Vector3 GetDirection()
    {
        return m_direction;
    }

    //移動の方向を設定する
    void SetDirection(DirectX::SimpleMath::Vector3 direction)
    {
        m_direction = direction;
    }

    // 向いている角度を取得する関数
    DirectX::SimpleMath::Vector3 GetFacingAngleRad() const
    {
        return m_facingAngleRad;
    }

    //視点の方向を取得する
    SimpleMath::Vector3 GetWorldDirection()
    {
        // 回転行列を作成する
        SimpleMath::Matrix rotY = SimpleMath::Matrix::CreateRotationY(m_facingAngleRad.y);


        SimpleMath::Vector3 worldDir = SimpleMath::Vector3::Transform(m_direction, rotY);

        return worldDir;
    }

    void ResetAngle()
    {
        m_facingAngleRad = DirectX::SimpleMath::Vector3::Zero;
        m_nextmousedelta = true;
    }

    //地面についているか設定する
    void SetIsGround(bool isGround)
    {
        m_isGround = isGround;
    }

    //地面についているか取得
    bool GetIsGround()
    {
        return m_isGround;
    }
    
    //指定の音を一回鳴らす
    void PlayOneShot(std::string sound)
    {
        m_gameContext.audio.PlayOneShot(sound);
    }

    //ステートを追加する
    void AddPlayerState(State stateID,std::unique_ptr<IPlayerState> state)
    {
        // 中身が無い場合は登録しない
        if (state == nullptr)
        {
            return;
        }
        // ステートIDと一緒に持つ
        m_states.emplace_back(stateID, std::move(state));

    }

    //プレイヤーのステートを変更する
    void ChangePlayerState(State statename)
    {
        //ステート格納庫を見る
        for (auto& [id, name] : m_states)
        {
            //もしIDが一致するものがあればそれに変更する
            if (id == statename)
            {
                m_state = name.get();
            }
        }
    }

    //-----------------------強化に使う部分-----------------------//

    //ステータスを取得する関数
    Status& GetStatus()
    {
        return m_status;
    }

    //スキルの追加
    void GetSkill(SkillID skill)
    {
        m_unlockedSkills.insert(skill);
    }

    //フィーバーかどうか設定する関数
    void SetFever(bool fever)
    {
        m_isfevered = fever;
    }

    //フィーバー状態か返す関数
    bool GetFever()
    {
        return m_isfevered;
    }

    void SetFeverInterval(float interval)
    {
        m_feverInterval = interval;
    }

    //掴む強さを返す
    int GetCarryPower() const
    {
        return m_status.CarryPower;
    }


public:

    void SetMouseModeRelative()
    {
        if (Mouse::Get().GetState().positionMode != Mouse::MODE_RELATIVE)
        {
            Mouse::Get().SetMode(Mouse::MODE_RELATIVE);
        }
        m_nextmousedelta = true;

    }

    void SetMouseModeAbsolute()
    {

        Mouse::Get().SetMode(Mouse::MODE_ABSOLUTE);

    }

    // マウスのクリック判定を返す
    bool IsMousePressed()
    {
        return m_mouse.leftButton == Mouse::ButtonStateTracker::ButtonState::PRESSED ? true : false;
    }


    //クリアかどうか返す関数
    bool GetIsCleared()
    {
        return m_isCleared;
    }

    //クリアの判定を設定する関数
    void SetIsCleared(bool clear)
    {
        m_isCleared = clear;
    }

    bool& GetIsHeld()
    {
        return m_isHeld;
    }

    void SetIsHeld()
    {
        m_isHeld = !m_isHeld;
    }

private:

    //X軸回転の最大までむける角度
    static constexpr float MAX_ROTATE_X = 85.0f;

    // 回転の速さ（１秒間あたりの角度）
    static constexpr float ROTATE_SPEED_DEG = 100.0f;

    // 移動の速さ（１秒間あたりの移動量）
    static constexpr float MOVE_SPEED = 1.5f;
    
    //ジャンプの加速度
    static constexpr float JUMP_SPEED = 4.0f;

    //フィーバータイムの持続時間
    static constexpr float MAX_FEVER_TIME = 5;

    //最初のフィーバータイムのインターバル
    static constexpr float FIRST_FEVER_INTERVAL = 60;

private:

    // ゲームコンテキスト
    const GameContext& m_gameContext;
    
    // ビュー行列
    const DirectX::SimpleMath::Matrix& m_view;

    // プロジェクション行列
    const DirectX::SimpleMath::Matrix& m_projection;

    // モデルへのポインタ
    DirectX::Model* m_pModel = nullptr;

    //位置
    DirectX::SimpleMath::Vector3 m_position;

    //速度
    DirectX::SimpleMath::Vector3 m_velocity;

    // それぞれ向いている角度（ラジアン）
    DirectX::SimpleMath::Vector3 m_facingAngleRad;

    // 向きを作成
    SimpleMath::Vector3 m_direction = SimpleMath::Vector3::Zero;

    // マウス
    DirectX::Mouse::ButtonStateTracker m_mouse;

    //マウスの変更を遅らせる
    bool m_nextmousedelta = false;

    // 設置しているかどうか判定
    bool m_isGround;

    //持っているかどうか判定
    bool m_isHeld = false;

    // ステートの保管庫
    std::vector<std::pair<State, std::unique_ptr<IPlayerState>>> m_states;

    //実際に行うステート
    IPlayerState* m_state;

    //----------変化するパラメータ----------//
private:

    //ステータス
    Status m_status;

    //クリアしたか
    bool m_isCleared;

    //フィーバー状態か
    bool m_isfevered;

    //フィーバー出来る時間
    float m_fevertime;

    //フィーバータイムのインターバル
    float m_feverInterval;

    //フィーバータイムの最大インターバル
    float m_maxFeverInterval;

    //フィーバータイム経過時間
    float m_feverelapsed;

    // 解放済みスキル一覧
    std::unordered_set<SkillID> m_unlockedSkills; 
};

