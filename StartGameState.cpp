#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void StartGameState::Init()
{
	map.Init();						//	マップの初期化
	player.Init(200.0f, 1500.0f);	//	プレイヤーの開始地点

	//	敵（今は確認用に、スタート地点の近くに置く）
	enemies.clear();
	enemies.push_back(Enemy(ENEMY_BEETLE, 450.0f, 1450.0f));
	enemies.push_back(Enemy(ENEMY_ANT, 600.0f, 1550.0f));
	enemies.push_back(Enemy(ENEMY_SPIDER, 350.0f, 1300.0f));

	palette.Init();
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

	//	プレイヤーの画面座標（ワールド座標 − カメラ座標）
	float psx = player.GetX() - camera.GetX();
	float psy = player.GetY() - camera.GetY();

	//	ドロップされたら、着替える
	LeafType newLeaf;
	if (palette.Update(mouse, psx, psy, newLeaf)) {
		player.SetLeaf(newLeaf);
	}


	//	敵の更新
	for (size_t i = 0; i < enemies.size(); i++) {
		enemies[i].Update();
	}
	//	カメラ移動（プレイヤー追随）
	camera.Update(player.GetX(), player.GetY(), map.GetWidth(), map.GetHeight());
	
}

void StartGameState::Draw()
{
	map.Draw(camera);		//	マップの描画
	//	敵（プレイヤーの下、枝葉の下）
	for (size_t i = 0; i < enemies.size(); i++) {
		enemies[i].Draw(camera);
	}
	player.Draw(camera);    //  プレイヤー
	map.DrawCanopy(camera);	//	マップ（木の描画）

	//	パレットは、いちばん手前
	float psx = player.GetX() - camera.GetX();
	float psy = player.GetY() - camera.GetY();
	palette.Draw(mouse, player.GetLeaf(), psx, psy);
	
}
