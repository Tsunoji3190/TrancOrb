#pragma once

//プレイヤーの行動基底クラス
class IPlayerState
{
public:

    //デストラクタ
    virtual ~IPlayerState() = default;

    //仮想更新関数
    virtual void Update(float elapsedtime) = 0;

};

