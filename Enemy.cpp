#include "Enemy.h"
#include "Camera.h"
#include "DrawUtil.h"
#include <cmath>
using namespace DrawUtil;

namespace
{
	constexpr float ANIM_RATE = 0.30f;	//	足の動く速さ
	constexpr float BEETLE_SIZE = 64.0f;	//	カナブンの大きさ
	constexpr float ANT_SIZE = 44.0f;	//	アリの大きさ
	constexpr float SPIDER_SIZE = 72.0f;	//	クモの大きさ

	//------------------------------------------------------------
	//	カナブン：つやのある緑の、丸い体
	//------------------------------------------------------------
	void DrawBeetle(const Transform& f, float size, float anim)
	{
		unsigned int legCol = GetColor(25, 35, 20);		//	足と触角
		unsigned int outCol = GetColor(30, 70, 35);		//	体のふち
		unsigned int bodyCol = GetColor(72, 140, 62);		//	体
		unsigned int hiCol = GetColor(150, 205, 120);		//	つや（ハイライト）
		unsigned int neckCol = GetColor(50, 110, 50);		//	前胸（首のところ）
		unsigned int headCol = GetColor(25, 45, 25);		//	頭

		//	足（3本ずつ左右に）
		for (int k = 0; k < 3; k++) {
			float ly = (-0.12f + 0.17f * k) * size;
			float ph = sinf(anim + k * 2.1f) * 0.06f * size;
			LineL(f, -0.15f * size, ly, -0.42f * size, ly + ph + (k - 1) * 0.05f * size, legCol, 2.0f);
			LineL(f, 0.15f * size, ly, 0.42f * size, ly - ph + (k - 1) * 0.05f * size, legCol, 2.0f);
		}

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
}

void Enemy::Update()
{
	anim += ANIM_RATE;		//	今は足を動かすだけ（移動は次のステップ）
}

void Enemy::Draw(const Camera& camera) const
{
	//	画面座標に変換
	float sx = pos_x - camera.GetX();
	float sy = pos_y - camera.GetY();

	//	画面の外なら描かない
	if (!OnScreen(sx, sy, 80.0f)) return;

	//	体の中心と向きから、座標変換を作る
	Transform f = MakeXf(sx, sy, angle);

	//	種類ごとに、描き分ける
	switch (type) {
	case ENEMY_BEETLE: DrawBeetle(f, BEETLE_SIZE, anim); break;
	case ENEMY_ANT:    DrawAnt(f, ANT_SIZE, anim);       break;
	case ENEMY_SPIDER: DrawSpider(f, SPIDER_SIZE, anim); break;
	}
}