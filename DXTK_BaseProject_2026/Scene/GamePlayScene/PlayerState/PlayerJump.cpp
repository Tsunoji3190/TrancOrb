#include "pch.h"
#include "PlayerJump.h"
#include"../Player.h"

PlayerJump::PlayerJump(Player* player) : m_player{player}
{
}

void PlayerJump::Update(float elapsedtime)
{

    //地面についていない状態であれば
    if (m_player->GetVelocity().y > 0.0 && !m_player->GetIsGround())
    {
        //速度の設定
        auto velY = m_player->GetVelocity().y - 0.05f * elapsedtime;

        SimpleMath::Vector3 vel = {m_player->GetVelocity().x, velY, m_player->GetVelocity().z};
        m_player->SetVelocity(vel);
    }

    // 重力を速度に加える
     if (!m_player->GetIsGround())
    {
         // 速度の設定
         auto velY = m_player->GetVelocity().y - Itsuki::Physics::GRAVITY * elapsedtime;

         SimpleMath::Vector3 vel = {m_player->GetVelocity().x, velY, m_player->GetVelocity().z};
         m_player->SetVelocity(vel);

     }

    //地面についたら
    if (m_player->GetIsGround())
    {
        m_player->ChangePlayerState(Player::State::Stand);
    }

    //一定のところまで落下したら
    if (m_player->GetPosition().y <= -10)
    {
         //初期位置へ戻す
        m_player->SetPosition({0, 1, 0});

    }

    auto pos = m_player->GetPosition() + (m_player->GetVelocity() * elapsedtime);

    m_player->SetPosition(pos);
    m_player->GetCollider()->SetPosition(pos);
}
