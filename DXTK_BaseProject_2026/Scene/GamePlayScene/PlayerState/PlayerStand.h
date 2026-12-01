#pragma once
#include "pch.h"
#include"IPlayerState.h"

class Player;

class PlayerStand:public IPlayerState
{
public:
    //コンストラクタ
    PlayerStand(Player* player);

    void Update(float elapsedtime) override;

private:

    Player* m_player;
};

