#include "Player.h"
#include "Camera.h"
#include "DrawUtil.h"
#include <cmath>
#include <algorithm>
using namespace DrawUtil;

namespace
{
	constexpr float MOVE_SPEED = 3.5f;	//	移動スピード
	constexpr float BODY_SIZE = 60.0f;  //  体の大きさ
	constexpr float MAP_GAP = 20.0f;	//	マップ移動可能余白
	constexpr float WALK_RATE = 14.0f / 60.0f;	//	歩く速さ（秒速）
	// 当たり判定の半径
	constexpr float HIT_RADIUS = 14.0f;
}

Player::~Player()
{
	if (hideIcon != -1) DeleteGraph(hideIcon);
}

//	初期化
void Player::Init(float startX, float startY)
{
	pos_x = startX;
	pos_y = startY;
	angle = 0.0f;
	leaf = LEAF_GREEN;
	leaf_obj.Init();
	walk_anim = 0.0f;

	if (hideIcon == -1) 
		hideIcon = LoadGraph("data/hide_aikon.png");	
	hidden = false;

}

//	プレイヤーの状態更新　
void Player::Update(const Map& map)
{
	//	マップの幅取得
	int mapW = map.GetWidth();
	int mapH = map.GetHeight();

	//	着替えのふくらみを、時間で戻す（止まっているときも動かすため、先頭に置く）
	if (pop_timer > 0.0f) {
		pop_timer -= 0.06f;
		if (pop_timer < 0.0f) pop_timer = 0.0f;
	}

	//	入力用
	float ix = 0.0f, iy = 0.0f;	

	if (CheckHitKey(KEY_INPUT_A)) ix -= 1.0f;
	if (CheckHitKey(KEY_INPUT_D)) ix += 1.0f;
	if (CheckHitKey(KEY_INPUT_W)) iy -= 1.0f;
	if (CheckHitKey(KEY_INPUT_S)) iy += 1.0f;

	//	動かないときは関数を抜ける（アニメ停止）
	if (ix == 0 && iy == 0) return;

	//	斜め移動正規化（速くなるのを防ぐ）
	float len = sqrtf(ix * ix + iy * iy);
	if (len > 0.0f)
	{
		ix /= len;
		iy /= len;
		// 向きを変える
		angle = atan2f(ix, -iy);
	}

	//	移動
	pos_x = pos_x + ix * MOVE_SPEED;
	pos_y = pos_y + iy * MOVE_SPEED;
	// マップの外に出ない（余白含む）
	pos_x = std::clamp(pos_x, 20.0f, static_cast<float>(mapW-MAP_GAP));
	pos_y = std::clamp(pos_y, 20.0f, static_cast<float>(mapH-MAP_GAP));
	
	//	足の歩くアニメ
	walk_anim += WALK_RATE;


	map.ResolveCollision(pos_x, pos_y, HIT_RADIUS);
}

void Player::Draw(const Camera& camera) 
{
	//  画面座標に変換
	float sx = pos_x - camera.GetX();
	float sy = pos_y - camera.GetY();
	//	着替え直後のふくらみ大きさ
	float pop = 1.0f + 0.25f * sinf(pop_timer * PI);
	float size= BODY_SIZE * pop;

	//	足の描画（体を軸として）
	// あし（3本ずつ左右に） 
	Transform f = MakeXf(sx, sy, angle);
	unsigned int legCol = GetColor(46, 86, 40);

	for (int k = 0; k < 3; k++) {
		//	足の前中後
		float ly = (-0.18f + 0.18f * k) * size; 
		//	足の揺れずらしながら
		float shake_leg = sinf(walk_anim + k * 2.1f) * 0.07f *size;
		//	回転行列もつけて線の描画
		LineL(f, -0.12f * size, ly,-0.42f * size, ly + shake_leg + (k - 1) * 0.04f * size, legCol, 2.0f);
		LineL(f, 0.12f * size, ly, 0.42f * size, ly - shake_leg + (k - 1) * 0.04f * size, legCol, 2.0f);
	}

	//	体を描画
	leaf_obj.Draw(leaf, sx, sy, size, angle, 255, true);

	// あたま・め 
	FillEllipse(f, 0, -0.45f * size, 0.08f * size, 0.075f * size, leaf_obj.VeinColor(leaf));
	FillEllipse(f, -0.035f * size, -0.47f * size, 1.6f, 1.6f, GetColor(15, 15, 15));
	FillEllipse(f, 0.035f * size, -0.47f * size, 1.6f, 1.6f, GetColor(15, 15, 15));

	//	隠れているときは、右上にアイコン
	if (hidden && hideIcon != -1) {
		float ix = sx + 0.55f * size;
		float iy = sy - 0.60f * size;
		SetDrawMode(DX_DRAWMODE_BILINEAR);
		DrawRotaGraphF(ix, iy, 36.0 / 348.0, 0.0, hideIcon, TRUE);	//	36px の大きさで
		SetDrawMode(DX_DRAWMODE_NEAREST);
	}

}
