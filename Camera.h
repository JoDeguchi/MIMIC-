#pragma once
#include "DxLib.h"

/// <summary>
/// カメラクラス
/// </summary>
class Camera
{
private:
    //  カメラ座標
    VECTOR camera_pos = VGet(200.0f, 1300.0f, 0);

public:

    // WASDで移動し、マップ範囲内まで
    void Update(float tartgetX,float targetY,int mapW,int mapH);

    //  カメラ座標をゲッターで
    int GetX() const { return static_cast<int>(camera_pos.x); }
    int GetY() const { return static_cast<int>(camera_pos.y); }
};