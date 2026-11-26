#pragma once
#include <string>

//	葉っぱの種類
enum LeafType {

	LEAF_GINKGO,	//	いちょう
	LEAF_GREEN,		//	緑の葉
	LEAF_MAPLE,		//	もみじ
	LEAF_SAKURA,	//	桜
	LEAF_BROWN,		//	枯葉

	LEAF_COUNT		//	５種類をまとめて管理
};

//	葉
class Leaf
{
private:
	//	初期化１回したか
	bool inited = false;
	//	画像ハンドル（５種類まとめて）
	int leaf_hnd[LEAF_COUNT];
	//	画像の幅、高さ
	int leaf_imgW[LEAF_COUNT];  int leaf_imgH[LEAF_COUNT];
	//	それぞれのファイル名
	const char* file_name[LEAF_COUNT] =
	{
		"data/ityou.png",
		"data/leaf.png",
		"data/momiji.png",
		"data/sakura.png",
		"data/kareha.png"
	};
	//	それぞれの画像スケール
	float scale[LEAF_COUNT] = { 1.0f,1.0f,1.0f,1.0f,1.0f };

	unsigned int fillCol[LEAF_COUNT];	//	塗りつぶし色
	unsigned int veinCol[LEAF_COUNT];	//	ふちや葉脈の色

	const char* names[LEAF_COUNT] = 
	{ "イチョウ", "緑の葉", "もみじ", "桜", "枯れ葉" };


public:

	void Init();
	void Draw(LeafType type, float cx, float cy, float size,
		float angle, int alpha, bool detail = false) ;

	unsigned int FillColor(LeafType type) ;
	unsigned int VeinColor(LeafType type) ;
	const char* Name(LeafType type) ;


};