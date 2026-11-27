#pragma once
#include "DxLib.h"
#include <cmath>
#include "Config.h"
// 描画まわりの小さな共通関数（Leaf / Map で共用） 
namespace DrawUtil
{
	const float PI =  3.14159265f;	//	180度
	const float PI2 = 6.28318531f;	//	360度

	//----------------------------------------------------------------------
	//	inlineをつけることで関数を呼び出す処理を省略できる”可能性”がある
	//----------------------------------------------------------------------
	
	//	範囲内にランダム範囲指定 　a～bの間　小数で
	inline float GetRandomF(float a, float b)
	{
		return a + (b - a) * (float)GetRand(10000) / 10000.0f;
	}

	//	2点間の距離を求める（三平方の定理）
	inline float GetDistance(float x1, float y1, float x2, float y2)
	{
		float dx = x2 - x1;
		float dy = y2 - y1; 

		return sqrtf(dx * dx + dy * dy);
	}

	//	透明処理
	inline void SetBlend(int a) { SetDrawBlendMode(DX_BLENDMODE_ALPHA, a); }
	//	透明を終了させる
	inline void NoBlend() { SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0); }

	//	画面内にのみ描画
	inline bool OnScreen(float sx,float sy,float obj_r)
	{
		if (sx < -obj_r || sx > WINDOW_W + obj_r || 
			sy<-obj_r || sy>WINDOW_H + obj_r)
		{
			return false;
		}
		return true;
	}


	// 葉っぱや虫などの回転用
	struct Transform {
		float cx, cy ;  //	物の中心座標
		float c, s;		//	cos sinの代わり
		//	中心を基準として２次元の回転行列の公式でもとめる
		//	X=xcosθ-ysinθ		X=xcosθ+ysinθ
		void Point(float x, float y, float& ox, float& oy) const {
			ox = cx + x * c - y * s;
			oy = cy + x * s + y * c;
		}
	};

	//	Transformの値代入
	inline Transform MakeXf(float cx, float cy, float ang)
	{
		Transform f; 
		f.cx = cx;			f.cy = cy; 
		f.c = cosf(ang);	f.s = sinf(ang); 
		return f;
	}

	//	線
	//	構造体データを参照してコピーする手間を省く
	inline void LineL(const Transform& f, float x1, float y1,
		float x2, float y2, unsigned int col, float thick)
	{
		float a, b, c, d;
		f.Point(x1, y1, a, b);
		f.Point(x2, y2, c, d);
		DrawLineAA(a, b, c, d, col, thick);
	}

	//	塗りつぶしの楕円
	//	中心lx,ly　楕円半径 rx,ry 
	inline void FillEllipse(const Transform& f, float lx, float ly,
		float rx, float ry, unsigned int col)
	{
		const int N = 18;	//	18個の三角形でわけて楕円を作る

		//	lxlyを中心座標として回転・移動
		float ox, oy, ax[N], ay[N];
		f.Point(lx, ly, ox, oy);

		for (int i = 0; i < N; i++) {
			float t = PI2 * i / N;	//	２π(360)を18で割る　20度ずつ
			f.Point(lx + rx * cosf(t), 
				ly + ry * sinf(t), ax[i], ay[i]);
		}
		//	三角形の描画
		for (int i = 0; i < N; i++) {
			int j = (i + 1) % N;	//	あまりをもとめてちょっとずつ三角形描画
			DrawTriangleAA(ox, oy, ax[i], ay[i], ax[j], ay[j], col, TRUE);
		}
	}

	//  円と円のあたり判定（プレイヤーを押し戻す）
	inline void PushOutCircle(float& px, float& py, float pr,
		float cx, float cy, float cr)
	{
		//  ２つの距離を求める（あとで関数化する）
		float dx = px - cx;
		float dy = py - cy;
		float d = sqrtf(dx * dx + dy * dy);
		//  判定最小
		float minDist = pr + cr;
		//  めり込んでいない
		if (d >= minDist) return;
		//  ぴったり重なったときdが0で割ってしまうのでバグ防止
		if (d < 0.0001f) {
			py = cy - minDist;
			return;
		}
		//  中心から、プレイヤーへの向き × minDist の位置に戻す
		px = cx + dx / d * minDist;
		py = cy + dy / d * minDist;
	}

	// 線分と円（プレイヤー）のあたり判定（押し戻し）
	inline void PushOutSegment(float& px, float& py, float pr,
		float ax, float ay, float bx, float by, float thick)
	{
		//  傾きがあるのでベクトル方向で示す
		float abx = bx - ax;
		float aby = by - ay;

		//  プレイヤーに一番近い線分上の位置を探す
		float t = ((px - ax) * abx + (py - ay) * aby) / (abx * abx + aby * aby);
		//  0から1に収める
		if (t < 0.0f) t = 0.0f;
		if (t > 1.0f) t = 1.0f;

		//  線分の上で、いちばん近い点をもとめる
		float cx = ax + abx * t;
		float cy = ay + aby * t;

		//  その点を、円の中心とみなして押し出す
		PushOutCircle(px, py, pr, cx, cy, thick);
	}

	//	角度 cur を、目標 target へ、近いほうに回す
	inline float TurnToward(float cur, float target, float rate)
	{
		float diff = target - cur;
		while (diff > PI) diff -= PI2;		//	-180度〜+180度に収める（近いほうに回る）
		while (diff < -PI) diff += PI2;
		return cur + diff * rate;
	}
}