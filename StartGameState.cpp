#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void StartGameState::Init()
{
	map.Init();						//	マップの初期化
	player.Init(200.0f, 1500.0f);	//	プレイヤーの開始地点

	palette.Init();

	//	敵（確認用）
	enemies.clear();

	Enemy beetle1(ENEMY_BEETLE, 500.0f, 1420.0f);
	beetle1.SetPatrol(true, 250.0f, 2.2f);		//	横に ±250 を、巡回
	enemies.push_back(beetle1);

	Enemy beetle2(ENEMY_BEETLE, 900.0f, 1300.0f);
	beetle2.SetPatrol(false, 200.0f, 1.8f);		//	縦に ±200 を、巡回
	enemies.push_back(beetle2);

	enemies.push_back(Enemy(ENEMY_ANT, 600.0f, 1550.0f));
	enemies.push_back(Enemy(ENEMY_SPIDER, 350.0f, 1300.0f));
}


void StartGameState::Input()
{
	key.Read();		//	キーの読み込み
	mouse.Read();	//	マウス読み込み
}

void StartGameState::Update()
{
	//	プレイヤー更新
	player.Update(map);

	//	敵の更新
	for (size_t i = 0; i < enemies.size(); i++) {
		enemies[i].Update();
	}
	//	プレイヤーの画面座標（ワールド座標 − カメラ座標）
	float psx = player.GetX() - camera.GetX();
	float psy = player.GetY() - camera.GetY();

	//	ドロップされたら、着替える
	LeafType newLeaf;
	if (palette.Update(mouse, psx, psy, newLeaf)) {
		player.SetLeaf(newLeaf);
	}

	//	隠れているか（プレイヤーの位置と、今の葉っぱの種類で判定）
	bool hidden = map.IsCamouflaged(player.GetX(), player.GetY(), player.GetLeaf());
	player.SetHidden(hidden);

	//	敵の視界（隠れているかを、先に決めてから）
	for (size_t i = 0; i < enemies.size(); i++) {
		enemies[i].UpdateVision(player.GetX(), player.GetY(), player.IsHidden());
	}
	//	カメラ移動（プレイヤー追随）
	camera.Update(player.GetX(), player.GetY(), map.GetWidth(), map.GetHeight());
	
}

void StartGameState::Draw()
{
	map.Draw(camera);		//	マップの描画
	
	//	地面の敵（カナブンは影だけ）
	for (size_t i = 0; i < enemies.size(); i++) 
		enemies[i].DrawGround(camera);

	player.Draw(camera);    //  プレイヤー
	map.DrawCanopy(camera);	//	マップ（木の描画）

	//	空の敵
	for (size_t i = 0; i < enemies.size(); i++) enemies[i].DrawAir(camera);

	//	「!」の描画
	for (size_t i = 0; i < enemies.size(); i++) enemies[i].DrawAlert(camera);


	//	パレットは、いちばん手前
	float psx = player.GetX() - camera.GetX();
	float psy = player.GetY() - camera.GetY();
	palette.Draw(mouse, player.GetLeaf(), psx, psy);
	
}
