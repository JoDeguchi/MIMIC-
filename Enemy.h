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

	//-------------------------------------------------------
	//	巡回（カナブン用）
	float home_x = 0.0f, home_y = 0.0f;		//	巡回の中心
	bool  patrol_horizontal = true;			//	true ＝ 横、false ＝ 縦
	float patrol_range = 0.0f;				//	中心から、どこまで行くか
	float patrol_speed = 0.0f;				//	1フレームの移動量
	float move_dir = 1.0f;					//	進む向き（+1 ＝ 右か下、-1 ＝ 左か上）

	void UpdateBeetle();

	//	視界
	float view_range = 0.0f;		//	どこまで見えるか
	float view_half = 0.0f;			//	正面から、左右に何ラジアンまで見えるか
	float notice = 0.0f;			//	気づき具合（0〜1。1 で、見つかった）

	void DrawViewCone(float sx, float sy) const;	//	視界の扇形を描く

public:
	Enemy(EnemyType t, float x, float y, float ang = 0.0f);

	//	巡回の設定
	void SetPatrol(bool horizontal, float range, float speed);
	//	プレイヤーが、視界の中にいるか
	bool CanSee(float px, float py) const;
	//	毎フレーム：見えていれば notice を増やし、見えなければ減らす
	void UpdateVision(float px, float py, bool playerHidden);
	//	見つかったか
	bool IsSpotted() const { return notice >= 1.0f; }
	//	頭の上の「!」
	void DrawAlert(const Camera& camera) const;

	void Update();							//	今は足のアニメだけ

	//	描画
	void DrawGround(const Camera& camera) const;	//	地面：影、アリ、クモ
	void DrawAir(const Camera& camera) const;		//	空：カナブン

	float GetX() const { return pos_x; }
	float GetY() const { return pos_y; }
	EnemyType GetType() const { return type; }
};