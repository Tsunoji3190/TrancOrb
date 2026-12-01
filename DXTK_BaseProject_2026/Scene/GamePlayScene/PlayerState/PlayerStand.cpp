#include "pch.h"
#include "PlayerStand.h"
#include"../Player.h"

PlayerStand::PlayerStand(Player* player) : m_player(player)

{

}

void PlayerStand::Update(float elapsedtime)
{
    auto kb = Keyboard::Get().GetState();

    // TODO:対応したキーごとに移動する方向を変え,WalkStateに変える
    if (kb.W)
    {
        m_player->SetDirection(SimpleMath::Vector3::Forward);

        // 向きを取得して移動させる
        if (m_player->GetDirection().LengthSquared() > 0.0f)
        {
            auto world = m_player->GetWorldDirection();

            // 加速の設定
            SimpleMath::Vector3 vel = {world.x * m_player->GetStatus().speed, m_player->GetVelocity().y,
                                       world.z * m_player->GetStatus().speed};

            m_player->SetVelocity(vel);
        }


        m_player->ChangePlayerState(Player::State::Walk);



    }
    if (kb.S)
    {
        m_player->SetDirection(SimpleMath::Vector3::Backward);

                // 向きを取得して移動させる
        if (m_player->GetDirection().LengthSquared() > 0.0f)
        {
            auto world = m_player->GetWorldDirection();

            //加速の設定
            SimpleMath::Vector3 vel = {world.x * m_player->GetStatus().speed, m_player->GetVelocity().y,
                                       world.z * m_player->GetStatus().speed};

            m_player->SetVelocity(vel);
        }

        m_player->ChangePlayerState(Player::State::Walk);


    }
    if (kb.A)
    {
        m_player->SetDirection(SimpleMath::Vector3::Left);

                // 向きを取得して移動させる
        if (m_player->GetDirection().LengthSquared() > 0.0f)
        {
            auto world = m_player->GetWorldDirection();

            // 加速の設定
            SimpleMath::Vector3 vel = {world.x * m_player->GetStatus().speed, m_player->GetVelocity().y,
                                       world.z * m_player->GetStatus().speed};

            m_player->SetVelocity(vel);
        }

        m_player->ChangePlayerState(Player::State::Walk);

    }

    if (kb.D)
    {
        m_player->SetDirection(SimpleMath::Vector3::Right);

                // 向きを取得して移動させる
        if (m_player->GetDirection().LengthSquared() > 0.0f)
        {
            auto world = m_player->GetWorldDirection();

            // 加速の設定
            SimpleMath::Vector3 vel = {world.x * m_player->GetStatus().speed, m_player->GetVelocity().y,
                                       world.z * m_player->GetStatus().speed};

            m_player->SetVelocity(vel);
        }

        m_player->ChangePlayerState(Player::State::Walk);

    }

    //地面についてるならスペースキーでジャンプする
    if (kb.Space && m_player->GetIsGround())
    {
        m_player->SetVelocity({0.0, m_player->GetStatus().jump, 0.0f});
        m_player->ChangePlayerState(Player::State::Jump);
        m_player->SetIsGround(false);

    }

    auto pos = m_player->GetPosition() + (m_player->GetVelocity() * elapsedtime);

    m_player->SetPosition(pos);
    m_player->GetCollider()->SetPosition(pos);
}
