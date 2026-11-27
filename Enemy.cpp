#include "Enemy.h"
#include "Camera.h"
#include "DrawUtil.h"
#include <cmath>
using namespace DrawUtil;

namespace
{
	constexpr float ANIM_RATE = 0.30f;		//	足の動く速さ
	constexpr float BEETLE_SIZE = 64.0f;	//	カナブンの大きさ
	constexpr float ANT_SIZE = 44.0f;		//	アリの大きさ
	constexpr float SPIDER_SIZE = 72.0f;	//	クモの大きさ

	constexpr float BEETLE_TURN_RATE = 0.12f;	//	カナブンの向きの変わりやすさ
	constexpr float FLY_HEIGHT = 16.0f;		//	体を、影から何px上にずらすか
	constexpr float FLY_SCALE = 1.08f;		//	飛んでいるので、少し大きく

	constexpr float NOTICE_UP = 0.04f;		//	見えているとき、1フレームに増える量
	constexpr float NOTICE_DOWN = 0.02f;	//	見えないとき、1フレームに減る量

	//------------------------------------------------------------
	//	カナブン：つやのある緑の、丸い体
	//------------------------------------------------------------
	void DrawBeetle(const Transform& f, float size, float anim)
	{
		unsigned int legCol = GetColor(25, 35, 20);		//	足と触角
		unsigned int outCol = GetColor(30, 70, 35);		//	体のふち
		unsigned int bodyCol = GetColor(72, 140, 62);	//	体
		unsigned int hiCol = GetColor(150, 205, 120);	//	つや（ハイライト）
		unsigned int neckCol = GetColor(50, 110, 50);	//	前胸（首のところ）
		unsigned int headCol = GetColor(25, 45, 25);	//	頭

		//	足（3本ずつ左右に）
		for (int k = 0; k < 3; k++) {
			float ly = (-0.12f + 0.17f * k) * size;	//	前中後
			float ph = sinf(anim + k * 2.1f) * 0.06f * size;	//	ずらして揺らす
			LineL(f, -0.15f * size, ly, -0.42f * size, ly + ph + (k - 1) * 0.05f * size, legCol, 2.0f);
			LineL(f, 0.15f * size, ly, 0.42f * size, ly - ph + (k - 1) * 0.05f * size, legCol, 2.0f);
		}

		//	羽
		unsigned int wingCol = GetColor(230, 235, 240);
		float flap = 0.55f + 0.45f * fabsf(sinf(anim * 2.5f));	//	0.55〜1.0 をくり返す
		float wing_rx = 0.30f * size * flap;					//	羽の横半径
		float wing_cx = 0.14f * size + wing_rx;					//	体に近い側のはしを、固定する
		SetBlend(110);											//	半透明
		FillEllipse(f, -wing_cx, -0.02f * size, wing_rx, 0.10f * size, wingCol);
		FillEllipse(f, wing_cx, -0.02f * size, wing_rx, 0.10f * size, wingCol);
		NoBlend();

		//	体：ふちの色の楕円を先に描いて、その上に、ひとまわり小さい楕円
		FillEllipse(f, 0.0f, 0.08f * size, 0.25f * size, 0.36f * size, outCol);
		FillEllipse(f, 0.0f, 0.08f * size, 0.22f * size, 0.33f * size, bodyCol);
		//	つや
		FillEllipse(f, -0.08f * size, 0.0f, 0.05f * size, 0.12f * size, hiCol);
		//	羽のあわせ目
		LineL(f, 0.0f, -0.12f * size, 0.0f, 0.40f * size, outCol, 1.5f);

		//	前胸と頭
		FillEllipse(f, 0.0f, -0.26f * size, 0.17f * size, 0.10f * size, neckCol);
		FillEllipse(f, 0.0f, -0.38f * size, 0.09f * size, 0.07f * size, headCol);

		//	触角
		LineL(f, -0.04f * size, -0.43f * size, -0.12f * size, -0.55f * size, legCol, 1.5f);
		LineL(f, 0.04f * size, -0.43f * size, 0.12f * size, -0.55f * size, legCol, 1.5f);
	}

	//	カナブンの影（地面に落ちる、うすい黒）
	void DrawBeetleShadow(const Transform& f, float size)
	{
		SetBlend(80);
		FillEllipse(f, 0.0f, 0.08f * size, 0.24f * size, 0.34f * size, GetColor(0, 0, 0));
		NoBlend();
	}

	//------------------------------------------------------------
	//	アリ：頭・胸・おしりの3つに分かれた体と、曲がった足
	//------------------------------------------------------------
	void DrawAnt(const Transform& f, float size, float anim)
	{
		unsigned int legCol = GetColor(60, 25, 15);
		unsigned int bodyCol = GetColor(150, 55, 30);		//	暗い地面で見えるように赤茶色
		unsigned int eyeCol = GetColor(15, 15, 15);

		//	足（ひざで曲がる：付け根 → ひざ → 足先）
		for (int k = 0; k < 3; k++) {
			float ly = (-0.08f + 0.08f * k) * size;
			float ph = sinf(anim * 1.3f + k * 2.1f) * 0.07f * size;

			for (int sd = 0; sd < 2; sd++) {
				float s = (sd == 0) ? -1.0f : 1.0f;		//	左(-1) 右(+1)
				float p = (sd == 0) ? ph : -ph;			//	左右で逆に動かす

				float kneeX = s * 0.24f * size;
				float kneeY = ly - 0.08f * size + p * 0.5f;
				float footX = s * 0.36f * size;
				float footY = ly + (k - 1) * 0.10f * size + p;

				LineL(f, s * 0.05f * size, ly, kneeX, kneeY, legCol, 1.5f);
				LineL(f, kneeX, kneeY, footX, footY, legCol, 1.5f);
			}
		}

		//	体：おしり、胸、頭
		FillEllipse(f, 0.0f, 0.27f * size, 0.15f * size, 0.20f * size, bodyCol);
		FillEllipse(f, 0.0f, 0.00f * size, 0.09f * size, 0.14f * size, bodyCol);
		FillEllipse(f, 0.0f, -0.22f * size, 0.10f * size, 0.085f * size, bodyCol);

		//	目
		FillEllipse(f, -0.045f * size, -0.25f * size, 1.4f, 1.4f, eyeCol);
		FillEllipse(f, 0.045f * size, -0.25f * size, 1.4f, 1.4f, eyeCol);

		//	触角
		LineL(f, -0.04f * size, -0.28f * size, -0.12f * size, -0.40f * size, legCol, 1.2f);
		LineL(f, 0.04f * size, -0.28f * size, 0.12f * size, -0.40f * size, legCol, 1.2f);
	}

	//------------------------------------------------------------
	//	クモ：8本の長い足と、模様のあるおしり
	//------------------------------------------------------------
	void DrawSpider(const Transform& f, float size, float anim)
	{
		unsigned int legCol = GetColor(35, 25, 40);
		unsigned int bodyCol = GetColor(85, 60, 95);		//	頭胸部
		unsigned int darkCol = GetColor(60, 40, 70);		//	おしり
		unsigned int markCol = GetColor(210, 180, 70);		//	おしりの模様
		unsigned int eyeCol = GetColor(220, 40, 40);		//	赤い目

		//	足（左右4本ずつ：付け根 → ひざ → 足先）
		for (int k = 0; k < 4; k++) {
			float ly = (-0.14f + 0.09f * k) * size;			//	付け根（前 → 後ろ）
			float ph = sinf(anim + k * 1.6f) * 0.06f * size;
			float spread = (k - 1.5f) * 0.10f * size;		//	前の足は前へ、後ろの足は後ろへ開く

			for (int sd = 0; sd < 2; sd++) {
				float s = (sd == 0) ? -1.0f : 1.0f;
				float p = (sd == 0) ? ph : -ph;

				float kneeX = s * 0.36f * size;
				float kneeY = ly + spread * 0.5f - 0.16f * size + p * 0.5f;
				float footX = s * 0.55f * size;
				float footY = ly + spread + 0.06f * size + p;

				LineL(f, s * 0.07f * size, ly, kneeX, kneeY, legCol, 2.5f);
				LineL(f, kneeX, kneeY, footX, footY, legCol, 2.0f);
			}
		}

		//	体：おしり（模様つき）と頭胸部
		FillEllipse(f, 0.0f, 0.26f * size, 0.20f * size, 0.27f * size, darkCol);
		FillEllipse(f, 0.0f, 0.28f * size, 0.07f * size, 0.12f * size, markCol);
		FillEllipse(f, 0.0f, -0.06f * size, 0.13f * size, 0.16f * size, bodyCol);

		//	目（赤い点を4つ）
		FillEllipse(f, -0.04f * size, -0.17f * size, 1.6f, 1.6f, eyeCol);
		FillEllipse(f, 0.04f * size, -0.17f * size, 1.6f, 1.6f, eyeCol);
		FillEllipse(f, -0.07f * size, -0.12f * size, 1.4f, 1.4f, eyeCol);
		FillEllipse(f, 0.07f * size, -0.12f * size, 1.4f, 1.4f, eyeCol);
	}
}

//	コンストラクタ（初期化の順番は、Enemy.h の変数の宣言順にそろえる）
Enemy::Enemy(EnemyType t, float x, float y, float ang)
	: type(t), pos_x(x), pos_y(y), angle(ang)
{
	const float DEG = 3.14159265f / 180.0f;		//	度 → ラジアン

	switch (type) 
	{
	case ENEMY_BEETLE:		//	遠くまで、広く見える
		view_range = 240.0f;
		view_half = 35.0f * DEG;		
		break;

	case ENEMY_ANT:			//	近くだけ、広めに見える
		view_range = 130.0f;
		view_half = 50.0f * DEG;
		break;

	case ENEMY_SPIDER:		//	中くらい、せまめ
		view_range = 170.0f;
		view_half = 40.0f * DEG;
		break;
	}
}
//	巡回
void Enemy::SetPatrol(bool horizontal, float range, float speed)
{
	home_x = pos_x;				//	今の位置が、巡回の中心
	home_y = pos_y;
	patrol_horizontal = horizontal;
	patrol_range = range;
	patrol_speed = speed;
	move_dir = 1.0f;

	//	最初から、進む向きを向いておく
	float vx = horizontal ? move_dir : 0.0f;
	float vy = horizontal ? 0.0f : move_dir;
	angle = atan2f(vx, -vy);
}
//	プレイヤーを発見できるか
bool Enemy::CanSee(float px, float py) const
{
	float dx = px - pos_x;
	float dy = py - pos_y;
	float d = sqrtf(dx * dx + dy * dy);

	if (d > view_range) return false;		//	遠い
	if (d < 1.0f) return true;				//	ほぼ重なっている（0 で割るのを防ぐ）

	//	敵の正面の向き
	float fx = sinf(angle);
	float fy = -cosf(angle);

	//	正面と、プレイヤーの向きの内積（＝ なす角の cos）
	float dot = (fx * dx + fy * dy) / d;

	return dot >= cosf(view_half);			//	角度の差が、view_half 以内か
}

void Enemy::UpdateVision(float px, float py, bool playerHidden)
{
	//	隠れていれば、見えない
	bool seen = !playerHidden && CanSee(px, py);

	notice += seen ? NOTICE_UP : -NOTICE_DOWN;

	//	0〜1 に収める
	if (notice < 0.0f) notice = 0.0f;
	if (notice > 1.0f) notice = 1.0f;
}

void Enemy::Update()
{
	anim += ANIM_RATE;		//	足を動かすだけ

	switch (type) {
	case ENEMY_BEETLE: UpdateBeetle(); break;
	default: break;		//	アリとクモは、次のステップ
	}
}
//	カナブンの巡回
void Enemy::UpdateBeetle()
{
	//	巡回していなければ（SetPatrol を呼んでいなければ）、動かない
	if (patrol_speed <= 0.0f) return;

	if (patrol_horizontal) {
		pos_x += move_dir * patrol_speed;
		//	端まで行ったら、はしに戻して、向きを逆にする
		if (pos_x > home_x + patrol_range) { pos_x = home_x + patrol_range; move_dir = -1.0f; }
		if (pos_x < home_x - patrol_range) { pos_x = home_x - patrol_range; move_dir = 1.0f; }
	}
	else {
		pos_y += move_dir * patrol_speed;
		if (pos_y > home_y + patrol_range) { pos_y = home_y + patrol_range; move_dir = -1.0f; }
		if (pos_y < home_y - patrol_range) { pos_y = home_y - patrol_range; move_dir = 1.0f; }
	}

	//	進む向きを向く（折り返したあとは、新しい向きへ、ゆっくり回る）
	float vx = patrol_horizontal ? move_dir : 0.0f;
	float vy = patrol_horizontal ? 0.0f : move_dir;
	angle = TurnToward(angle, atan2f(vx, -vy), BEETLE_TURN_RATE);
}

//	地面の虫の描画
void Enemy::DrawGround(const Camera& camera) const
{
	float sx = pos_x - camera.GetX();
	float sy = pos_y - camera.GetY();
	if (!OnScreen(sx, sy, 80.0f)) return;

	Transform f = MakeXf(sx, sy, angle);

	switch (type) {
	case ENEMY_BEETLE: DrawBeetleShadow(f, BEETLE_SIZE); break;	//	体ではなく、影だけ
	case ENEMY_ANT:    DrawAnt(f, ANT_SIZE, anim);       break;
	case ENEMY_SPIDER: DrawSpider(f, SPIDER_SIZE, anim); break;
	}
}

//	空の虫の描画（カナブンだけ）
void Enemy::DrawAir(const Camera& camera) const
{
	if (type != ENEMY_BEETLE) return;

	float sx = pos_x - camera.GetX();
	float sy = pos_y - camera.GetY();
	if (!OnScreen(sx, sy, 80.0f)) return;

	DrawViewCone(sx, sy);

	//	影より、FLY_HEIGHT だけ上にずらして描く（高く飛んでいるように見える）
	Transform f = MakeXf(sx, sy , angle);
	DrawBeetle(f, BEETLE_SIZE * FLY_SCALE, anim);
}

//	視界の描画
void Enemy::DrawViewCone(float sx, float sy) const
{
	//	色：黄色（0） → 赤（1）
	int r = 255;
	int g = 230 - (int)(170.0f * notice);
	int b = 80 - (int)(40.0f * notice);
	unsigned int col = GetColor(r, g, b);

	//	うすく塗る（気づくほど、少し濃く）
	SetBlend(45 + (int)(60.0f * notice));

	//	扇形を、細い三角形に分けて描く（中心 ＋ 弧の隣り合う2点）
	const int N = 16;
	float step = (view_half * 2.0f) / N;
	float a0 = angle - view_half;			//	弧の、はじまりの角度

	for (int i = 0; i < N; i++) {
		float aa = a0 + step * i;			//	この三角形の、左はし
		float bb = aa + step;				//	右はし

		int x1 = (int)lroundf(sx + sinf(aa) * view_range);
		int y1 = (int)lroundf(sy - cosf(aa) * view_range);
		int x2 = (int)lroundf(sx + sinf(bb) * view_range);
		int y2 = (int)lroundf(sy - cosf(bb) * view_range);

		DrawTriangle((int)lroundf(sx), (int)lroundf(sy), x1, y1, x2, y2, col, TRUE);
	}
	NoBlend();
}
//	発見したときの！の描画
void Enemy::DrawAlert(const Camera& camera) const
{
	if (!IsSpotted()) return;

	float sx = pos_x - camera.GetX();
	float sy = pos_y - camera.GetY();
	if (!OnScreen(sx, sy, 80.0f)) return;

	//	ぴょこぴょこ跳ねる
	float bounce = fabsf(sinf(anim * 1.5f)) * 5.0f;
	float mx = sx;
	float my = sy - 62.0f - bounce;

	unsigned int red = GetColor(230, 40, 40);

	DrawCircleAA(mx, my, 16.0f, 24, GetColor(255, 255, 255), TRUE);		//	白い丸
	DrawCircleAA(mx, my, 16.0f, 24, red, FALSE, 2.0f);					//	赤いふち
	DrawBox((int)mx - 2, (int)my - 10, (int)mx + 3, (int)my + 3, red, TRUE);	//	「!」の棒
	DrawCircleAA(mx, my + 8.0f, 2.8f, 12, red, TRUE);						//	「!」の点
}