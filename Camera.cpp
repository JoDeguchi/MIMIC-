#include "Camera.h"
#include "Config.h"
#include <cmath>
#include <algorithm>
using namespace std; 

namespace
{
    // カメラ移動速さ
    constexpr float CAMERA_SPEED = 8.0f;   
}

//  カメラ移動
void Camera::Update(float targetX, float targetY, int mapW, int mapH)
{
    //  カメラ移動（ターゲットの中心に視点を合わせる）
    camera_pos.x = targetX - WINDOW_W / 2.0f;
    camera_pos.y = targetY - WINDOW_H / 2.0f;

    // マップの外が映らないようにclampで範囲制限
    //  画面座標で引かないと全部いってしまう
    camera_pos.x = clamp(camera_pos.x, 0.0f, static_cast<float>(mapW-WINDOW_W));
    camera_pos.y = clamp(camera_pos.y, 0.0f, static_cast<float>(mapH-WINDOW_H));
}