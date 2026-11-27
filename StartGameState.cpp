#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void StartGameState::Init()
{
	map.Init();						//	マップの初期化
	player.Init(200.0f, 1500.0f);	//	プレイヤーの開始地点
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
	//	カメラ移動（プレイヤー追随）
	camera.Update(player.GetX(), player.GetY(), map.GetWidth(), map.GetHeight());
	
}

void StartGameState::Draw()
{
	map.Draw(camera);		//	マップの描画
	player.Draw(camera);    //  プレイヤー
	map.DrawCanopy(camera);	//	マップ（木の描画）
	
}
