#include "Palette.h"
#include "MouseReader.h"			//	← 自分のファイル名に合わせる
#include "Config.h"
#include "DrawUtil.h"
using namespace DrawUtil;

namespace
{
	constexpr int   SLOT_SIZE = 84;		//	枠の大きさ（正方形）
	constexpr int   SLOT_GAP = 12;		//	枠と枠のすきま
	constexpr int   SLOT_TOP = 10;		//	画面の上からの位置
	constexpr int   LABEL_H = 28;		//	名前の画像の高さ（500×167 を幅84にすると 約28）
	constexpr float ICON_SIZE = 56.0f;	//	枠の中の、葉っぱの大きさ
	constexpr float DROP_RADIUS = 50.0f;	//	プレイヤーから、この距離の中で離すと着替える

	//	名前の画像のファイル名（自分のファイル名に直す）
	const char* LABEL_FILE[LEAF_COUNT] = {
		"data/label_ginkgo.png",	//	LEAF_GINKGO
		"data/label_green.png",		//	LEAF_GREEN
		"data/label_maple.png",		//	LEAF_MAPLE
		"data/label_sakura.png",	//	LEAF_SAKURA
		"data/label_brown.png",		//	LEAF_BROWN
	};

	//	i 番目の枠の左端（5枚が、画面の真ん中に並ぶように）
	int SlotX(int i)
	{
		int total = LEAF_COUNT * SLOT_SIZE + (LEAF_COUNT - 1) * SLOT_GAP;
		return (WINDOW_W - total) / 2 + i * (SLOT_SIZE + SLOT_GAP);
	}

	//	マウスが、どの枠の上にあるか（なければ -1）
	int HitSlot(int mx, int my)
	{
		for (int i = 0; i < LEAF_COUNT; i++) {
			int x = SlotX(i);
			if (mx >= x && mx < x + SLOT_SIZE &&
				my >= SLOT_TOP && my < SLOT_TOP + SLOT_SIZE) {
				return i;
			}
		}
		return -1;
	}
}

Palette::Palette()
{
	for (int i = 0; i < LEAF_COUNT; i++) labels[i] = LoadGraph(LABEL_FILE[i]);
}

Palette::~Palette()
{
	for (int i = 0; i < LEAF_COUNT; i++)
		if (labels[i] != -1) DeleteGraph(labels[i]);
}

void Palette::Init()
{
	leafRenderer.Init();
	dragging = -1;
}

bool Palette::Update(const MouseReader& mouse, float px, float py, LeafType& outType)
{
	//	押した瞬間：枠の上なら、ドラッグ開始
	if (mouse.PressLeft()) {
		dragging = HitSlot(mouse.GetX(), mouse.GetY());		//	枠の外なら -1 になる
	}

	//	離した瞬間：ドラッグ中なら、ドロップの判定
	if (mouse.ReleaseLeft() && dragging >= 0) {
		bool dropped = false;
		float d = GetDistance((float)mouse.GetX(), (float)mouse.GetY(), px, py);
		if (d < DROP_RADIUS) {
			outType = (LeafType)dragging;
			dropped = true;
		}
		dragging = -1;				//	プレイヤーの上でなくても、ドラッグは終わり
		return dropped;
	}
	return false;
}

void Palette::Draw(const MouseReader& mouse, LeafType current, float px, float py)
{
	for (int i = 0; i < LEAF_COUNT; i++)
	{
		int x = SlotX(i);

		//	枠の背景（半透明の黒）
		SetBlend(140);
		DrawBox(x, SLOT_TOP, x + SLOT_SIZE, SLOT_TOP + SLOT_SIZE, GetColor(0, 0, 0), TRUE);
		NoBlend();

		//	今の葉っぱは黄色の枠、ドラッグ中の葉っぱは白い枠
		if (i == (int)current) {
			unsigned int yel = GetColor(255, 220, 60);
			DrawBox(x, SLOT_TOP, x + SLOT_SIZE, SLOT_TOP + SLOT_SIZE, yel, FALSE);
			DrawBox(x + 1, SLOT_TOP + 1, x + SLOT_SIZE - 1, SLOT_TOP + SLOT_SIZE - 1, yel, FALSE);
		}
		if (i == dragging) {
			DrawBox(x, SLOT_TOP, x + SLOT_SIZE, SLOT_TOP + SLOT_SIZE, GetColor(255, 255, 255), FALSE);
		}

		//	枠の中の葉っぱ（ドラッグ中は、元の場所を薄くする）
		int alpha = (i == dragging) ? 90 : 255;
		leafRenderer.Draw((LeafType)i, x + SLOT_SIZE / 2.0f, SLOT_TOP + SLOT_SIZE / 2.0f,
			ICON_SIZE, 0.0f, alpha, true);

		//	名前（画像があれば画像、なければ文字）
		int ly = SLOT_TOP + SLOT_SIZE + 2;
		if (labels[i] != -1) {
			DrawExtendGraph(x, ly, x + SLOT_SIZE, ly + LABEL_H, labels[i], TRUE);
		}
		else {
			DrawString(x + 4, ly + 6, leafRenderer.Name((LeafType)i), GetColor(255, 255, 255));
		}
	}

	//	ドラッグ中：プレイヤーのまわりに輪と、マウスについてくる葉っぱ
	if (dragging >= 0) {
		DrawCircleAA(px, py, DROP_RADIUS, 32, GetColor(255, 255, 255), FALSE, 2.0f);
		leafRenderer.Draw((LeafType)dragging, (float)mouse.GetX(), (float)mouse.GetY(),
			ICON_SIZE, 0.0f, 220, true);
	}
}