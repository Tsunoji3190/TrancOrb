#include "pch.h"
#include "PlayerWalk.h"
#include "../Player.h"

PlayerWalk::PlayerWalk(Player* player) : m_player(player)
{
}

void PlayerWalk::Update(float elapsedtime)
{
    auto kb = Keyboard::Get().GetState();

    auto pos = m_player->GetPosition() + (m_player->GetVelocity() * elapsedtime);


    if(!(kb.W || kb.A || kb.S || kb.D))
    {
        SimpleMath::Vector3 vel = {0.0f, m_player->GetVelocity().y, 0.0f};

        m_player->SetVelocity(vel);
        m_player->ChangePlayerState(Player::State::Stand);
    }

    // 地面についてるならスペースキーでジャンプする
    if (kb.Space && m_player->GetIsGround())
    {
        // 速度の設定
        auto velY = m_player->GetVelocity().y - 0.05f * elapsedtime;
        SimpleMath::Vector3 vel = {m_player->GetVelocity().x, velY, m_player->GetVelocity().z};

        m_player->SetVelocity(vel);
        m_player->ChangePlayerState(Player::State::Jump);
        m_player->SetIsGround(false);
    }

    // 位置の設定
    m_player->SetPosition(pos);
    m_player->GetCollider()->SetPosition(pos);
}
