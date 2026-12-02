#pragma once
#include "pch.h"
#include"PlayerStateBase.h"

class Player;

class PlayerStand : public PlayerStateBase
{
public:
    //コンストラクタ
    PlayerStand(Player* player);

    void Update(float elapsedtime) override;

    //対応しているキーごとに向きを変える関数
    SimpleMath::Vector3 ReadMoveInput()
    {
        auto kb = Keyboard::Get().GetState();
        SimpleMath::Vector3 dir = SimpleMath::Vector3::Zero;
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
        return dir;
    }

private:

    Player* m_player;
};

