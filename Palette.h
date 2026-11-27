#pragma once
#include "DxLib.h"
#include "Leaf.h"

class MouseReader;

//	画面上部の葉っぱパレット（5種類）
class Palette
{
private:
	Leaf leafRenderer;				//	葉っぱの描画用（Player や Map とは別に持つ）
	int labels[LEAF_COUNT];			//	名前の画像（読み込めなければ -1）
	int dragging = -1;				//	ドラッグ中の葉っぱ（-1 ＝ していない）

public:
	Palette();
	~Palette();
	Palette(const Palette&) = delete;
	Palette& operator=(const Palette&) = delete;

	void Init();					//	葉っぱ画像の初期化（1回だけ）

	//	ドロップされたら true を返して、葉っぱの種類を outType に入れる
	//	px, py ＝ プレイヤーの「画面座標」
	bool Update(const MouseReader& mouse, float px, float py, LeafType& outType);

	//	current ＝ プレイヤーの今の葉っぱ（黄色の枠で強調する）
	void Draw(const MouseReader& mouse, LeafType current, float px, float py);
};