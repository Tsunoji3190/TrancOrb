#pragma once
#include "IPlayerState.h"

class Player;

class PlayerJump : public IPlayerState
{
public:
    // コンストラクタ
    PlayerJump(Player* player);

    void Update(float elapsedtime) override;

private:
    Player* m_player;
};
