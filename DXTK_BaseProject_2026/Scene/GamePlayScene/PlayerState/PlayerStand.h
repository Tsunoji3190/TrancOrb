#pragma once
#include "pch.h"
#include"IPlayerState.h"
#include "../Player.h"

class Player;

class PlayerStand:protected IPlayerState
{
public:
    //コンストラクタ
    PlayerStand(Player* player)
        : m_player(player)
    {

    }

    void Update(float elapsedtime) override
    {
        auto kb = Keyboard::Get().GetState();

        // TODO:対応したキーごとに移動する方向を変え,WalkStateに変える
        if (kb.W)
            m_player->SetDirection(SimpleMath::Vector3::Forward);
        m_player->ChangePlayerState(Player::State::Walk);
        if (kb.S)
            m_player->SetDirection(SimpleMath::Vector3::Backward);
        m_player->ChangePlayerState(Player::State::Walk);
        if (kb.A)
            m_player->SetDirection(SimpleMath::Vector3::Left);
        m_player->ChangePlayerState(Player::State::Walk);
        if (kb.D)
            m_player->SetDirection(SimpleMath::Vector3::Right);
        m_player->ChangePlayerState(Player::State::Walk);


    }

private:

    Player* m_player;
};

