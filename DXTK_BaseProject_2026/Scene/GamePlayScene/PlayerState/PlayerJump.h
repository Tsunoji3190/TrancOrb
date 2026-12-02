#pragma once
#include "PlayerStateBase.h"

class Player;

class PlayerJump : public PlayerStateBase
{
public:
    // コンストラクタ
    PlayerJump(Player* player);

    void Update(float elapsedtime) override;

private:
    Player* m_player;
};
