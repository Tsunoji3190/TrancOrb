#include "pch.h"
#include "PlayerStand.h"
#include"../Player.h"

PlayerStand::PlayerStand(Player* player) 
    : PlayerStateBase(player)
     ,m_player(player)

{

}

void PlayerStand::Update(float elapsedtime)
{
    auto kb = Keyboard::Get().GetState();

    // TODO:対応したキーごとに移動する方向を変え,WalkStateに変える
    if (SetMoveDirection() != SimpleMath::Vector3::Zero)
    {
        m_player->ChangePlayerState(Player::State::Walk);
    }

    //スペースキーでジャンプする
    if (kb.Space && m_player->GetIsGround())
    {
        m_player->PlayOneShot("Jump");

        m_player->SetVelocity({0.0, m_player->GetStatus().jump, 0.0f});
        m_player->ChangePlayerState(Player::State::Jump);
        m_player->SetIsGround(false);

    }
    else if (!m_player->GetIsGround())  //もし地面に接していなかったら
    {  
        //そのまま落下させる
        m_player->ChangePlayerState(Player::State::Jump);

    }


    //位置の更新
    PosUpdate(elapsedtime);

}
