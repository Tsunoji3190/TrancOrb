#pragma once

#include "pch.h"
#include "IPlayerState.h"
#include "../Player.h"

class Player;

class PlayerStateBase : public IPlayerState
{
protected:
    explicit PlayerStateBase(Player* player) : m_player(player)
    {
    }

    // 入力から移動方向を作る(ワールド方向・正規化済み)
    SimpleMath::Vector3 SetMoveDirection() const
    {
        auto kb = Keyboard::Get().GetState();
        SimpleMath::Vector3 dir = SimpleMath::Vector3::Zero;

        //対応したキーの移動方向を出す
        if (kb.W)
            dir += SimpleMath::Vector3::Forward;
        if (kb.S)
            dir += SimpleMath::Vector3::Backward;
        if (kb.A)
            dir += SimpleMath::Vector3::Left;
        if (kb.D)
            dir += SimpleMath::Vector3::Right;
        if (dir.LengthSquared() > 0.0f)
            dir.Normalize();

        //プレイヤーの向きと入力から移動方向を示す
        return SimpleMath::Vector3::Transform
        (
            dir,
            SimpleMath::Matrix::CreateRotationY(m_player->GetFacingAngleRad().y)
        );
    }

    // 水平速度だけ更新(Yは触らない)
    void ApplyHorizontalVelocity(const SimpleMath::Vector3& dir)
    {
        //分かりやすくするため短く宣言
        float s = m_player->GetStatus().speed;
        auto v = m_player->GetVelocity();

        //速度の設定
        m_player->SetVelocity({dir.x * s, v.y, dir.z * s});
    }

    // 位置更新+コライダー同期
    void PosUpdate(float elapsedtime)
    {
        auto pos = m_player->GetPosition() + m_player->GetVelocity() * elapsedtime;
        m_player->SetPosition(pos);
        m_player->GetCollider()->SetPosition(pos);
    }

    Player* m_player;
};