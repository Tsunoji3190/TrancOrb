#include "pch.h"
#include "PlayerWalk.h"
#include "../Player.h"


PlayerWalk::PlayerWalk(Player* player) 
    : PlayerStateBase(player)
    ,m_player(player)
{
}

void PlayerWalk::Update(float elapsedtime)
{
    auto dir = SetMoveDirection();
    ApplyHorizontalVelocity(dir); // 方向変更にも追従する

    if (dir.LengthSquared() == 0.0f)
    {
        m_player->ChangePlayerState(Player::State::Stand);
    }
    else if (Keyboard::Get().GetState().Space && m_player->GetIsGround())
    {
        m_player->ChangePlayerState(Player::State::Jump);
    }

    //位置の更新
    PosUpdate(elapsedtime);
}
