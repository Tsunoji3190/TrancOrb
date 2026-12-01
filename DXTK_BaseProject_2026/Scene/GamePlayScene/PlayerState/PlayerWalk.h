#pragma once
#include "pch.h"
#include"IPlayerState.h"
#include "../Player.h"

class Player;

class PlayerWalk:protected IPlayerState
{
public:
    //コンストラクタ
    PlayerWalk(Player* player)
        : m_player(player)
    {

    }

    void Update(float elapsedtime) override
    {
        auto kb = Keyboard::Get().GetState();

        if (m_tracker.released.W || m_tracker.released.A || m_tracker.released.S || m_tracker.released.D)
        {
            SimpleMath::Vector3 vel = {0.0f, m_player->GetVelocity().y, 0.0f};

            m_player->SetVelocity(vel);
            m_player->ChangePlayerState(Player::State::Stand);
        }

    }

private:

    Player* m_player;

    //キーボードの状態
    DirectX::Keyboard::KeyboardStateTracker m_tracker;
};

#pragma once
