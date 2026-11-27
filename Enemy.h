#pragma once
#include "DxLib.h"

class Camera;

//	敵の種類
enum EnemyType {
	ENEMY_BEETLE,	//	カナブン
	ENEMY_ANT,		//	アリ
	ENEMY_SPIDER,	//	クモ
};

class Enemy
{
private:
	EnemyType type;				//	種類
	float pos_x, pos_y;			//	位置（ワールド座標）
	float angle;				//	向き（0 = 上向き）
	float anim = 0.0f;			//	足のアニメ用の時間

public:
	Enemy(EnemyType t, float x, float y, float ang = 0.0f);

	void Update();							//	今は足のアニメだけ
	void Draw(const Camera& camera) const;	//	描画

	float GetX() const { return pos_x; }
	float GetY() const { return pos_y; }
	EnemyType GetType() const { return type; }
};