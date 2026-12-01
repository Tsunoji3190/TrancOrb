#include "pch.h"
#include"IPlayerState.h"

class Player;

class PlayerWalk:public IPlayerState
{
public:
    //コンストラクタ
    PlayerWalk(Player* player);

    void Update(float elapsedtime) override;

private:

    Player* m_player;

};

#pragma once
