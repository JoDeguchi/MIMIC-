#include "Leaf.h"
#include "Dxlib.h"
#include "DrawUtil.h"

using namespace DrawUtil;

//	初期化
void Leaf::Init()
{
	if (inited)return;	//	一回初期化したら終了
	inited = true;

	for (int i = 0; i < LEAF_COUNT; i++) {
		//	描画したい大きさ
		leaf_imgW[i] = 120; leaf_imgH[i] = 120;
		//	読み込み
		leaf_hnd[i] = LoadGraph(file_name[i]);

		if (leaf_hnd[i] != -1) {
			int w = 0, h = 0;
			GetGraphSize(leaf_hnd[i], &w, &h);	//	実際の画像サイズ取得
			
			//	leaf_imgの数値に上書き
			if (w > 0) leaf_imgW[i] = w;
			if (h > 0) leaf_imgH[i] = h;
		}
	}

	fillCol[LEAF_GINKGO] = GetColor(242, 208, 0);		veinCol[LEAF_GINKGO] = GetColor(196, 152, 18);
	fillCol[LEAF_GREEN] = GetColor(74, 172, 62);		veinCol[LEAF_GREEN] = GetColor(34, 112, 36);
	fillCol[LEAF_MAPLE] = GetColor(214, 56, 34);		veinCol[LEAF_MAPLE] = GetColor(150, 30, 22);
	fillCol[LEAF_SAKURA] = GetColor(250, 184, 204);		veinCol[LEAF_SAKURA] = GetColor(222, 122, 152);
	fillCol[LEAF_BROWN] = GetColor(146, 98, 52);		veinCol[LEAF_BROWN] = GetColor(92, 58, 28);

}

unsigned int Leaf::FillColor(LeafType type)  { Init(); return fillCol[type]; }
unsigned int Leaf::VeinColor(LeafType type)  { Init(); return veinCol[type]; }
//	名前を返す
const char* Leaf::Name(LeafType type) { return names[type]; }


//	描画
void Leaf::Draw(LeafType type, float cx, float cy, float size,
	float angle, int alpha,bool detail) 
{
	(void)detail;
	//	透明設定
	if (alpha < 255) SetBlend(alpha);

	if (leaf_hnd[type] != -1) {
		//	描画拡大倍率計算（拡大率/元の大きさ）
		double rate = (double)(size * scale[type] / (float)leaf_imgH[type]);

		//	バイリニア方で拡大縮小・回転で色をなめらかにする
		SetDrawMode(DX_DRAWMODE_BILINEAR);
		DrawRotaGraphF(cx, cy, rate, (double)angle, leaf_hnd[type], TRUE);	//	画像描画
		SetDrawMode(DX_DRAWMODE_NEAREST);
	}

	//	透明設定を元に戻す
	if (alpha < 255) NoBlend();
}