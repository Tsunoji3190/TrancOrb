#pragma once

#include "pch.h"
#include"PlayerStateBase.h"

class Player;

class PlayerWalk : public PlayerStateBase
{
public:
    //コンストラクタ
    PlayerWalk(Player* player);

    void Update(float elapsedtime) override;

private:

    Player* m_player;

};

