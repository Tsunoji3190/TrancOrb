#pragma once
#include "pch.h"
#include <algorithm>

namespace Itsuki
{
    //フェードクラス
	class Fade
    {
    public:

        enum class State
        {
            Clear,      //何もない状態へと戻す
            Covered,    //覆い隠している状態
            FadeIn,     //徐々に明るくなる
            FadeOut,    //徐々に暗くなる
            BlackOut,   //突然暗くなる
        };

        void Initialize(ID3D11Device* device, ID3D11DeviceContext* context, const RECT& screensize,
                        DirectX::XMVECTORF32 color = DirectX::Colors::Black)
        {
            m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);

            m_rect = screensize;
            m_color = color;

            // 1x1の白テクスチャ
            UINT white = 0xFFFFFFFF;
            D3D11_SUBRESOURCE_DATA init{&white, sizeof(UINT), 0};
            CD3D11_TEXTURE2D_DESC desc(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, 1, 1, D3D11_BIND_SHADER_RESOURCE);
            Microsoft::WRL::ComPtr<ID3D11Texture2D> tex;
            DX::ThrowIfFailed(device->CreateTexture2D(&desc, &init, tex.GetAddressOf()));
            DX::ThrowIfFailed(device->CreateShaderResourceView(tex.Get(), nullptr, m_texture.ReleaseAndGetAddressOf()));
        }

        void Update(float elapsedtime)
        {
            switch (m_state)
            {
                case State::FadeIn:
                    FadeInBehavior(elapsedtime);
                    break;

                case State::FadeOut:
                    FadeOutBehavior(elapsedtime);
                    break;

                case State::BlackOut:
                    break;

                case State::Clear:
                    break;

                case State::Covered:
                    break;
            }
        }

        void Render()
        {
            if (m_t < 0.0f)
                return;

            // SpriteBatchの標準ブレンドはプリ乗算アルファなので、RGBにもαを掛ける
            DirectX::SimpleMath::Color c = m_color;
            c = DirectX::SimpleMath::Color(c.x * m_t, c.y * m_t, c.z * m_t, m_t);

            m_spriteBatch->Begin();
            m_spriteBatch->Draw(m_texture.Get(), m_rect, c);
            m_spriteBatch->End();
        }

        //ステートの設定
        void SetState(State state, float duration = 0.5f, std::function<void()> sceneChanged = nullptr)
        {
            //どの状態か
            m_state = state;

            //どれだけの長さでするか
            m_duration = duration;

            m_sceneChanged = sceneChanged;
        }

    private:

        //フェードインの行動
        void FadeInBehavior(float elapsedtime)
        {
            m_elapsed += elapsedtime;
            const float rate = std::clamp(m_elapsed / m_duration, 0.0f, 1.0f);

            // 徐々に消していく
            m_t = 1.0f - rate;
            if (rate >= 1.0f)
            {
                // 初期化しておく
                m_elapsed = 0;
                m_state = State::Clear;

            }
        }

        // フェードアウトの行動
        void FadeOutBehavior(float elapsedtime)
        {
            m_elapsed += elapsedtime;
            const float rate = std::clamp(m_elapsed / m_duration, 0.0f, 1.0f);

            m_t = rate;
            if (rate >= 1.0f)
            {
                //初期化しておく
                m_elapsed = 0;

                m_state = State::Covered;

                //シーンチェンジがあるなら呼び出す
                if (m_sceneChanged)
                    m_sceneChanged();
            }
        }

        //ブラックアウトの行動
        void BlackOutBehavior()
        {

        }

        //
        State GetState() const
        {
            return m_state;
        }


    private:


        //スプライトバッヂ
        std::unique_ptr<DirectX::SpriteBatch> m_spriteBatch;
        //画像
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_texture;

        //大きさ
        RECT m_rect{};

        //色
         DirectX::SimpleMath::Color m_color = {0, 0, 0, 1.0f};

        //画像の明るさ
        float m_t = 0.0f; 

        //時間の保持
        float m_elapsed;

        //現在の状態を占めす
        State m_state;

        //間隔を示す
        float m_duration;

        //シーンの移動を行う関数を入れる
        std::function<void()> m_sceneChanged; 
    };

}