#pragma once
#include "GameState.h"
#include "KeyReader.h"
#include <vector>
#include "Map.h"
#include "MouseReader.h"
#include "Graph.h"
#include "Camera.h"
#include "Player.h"
#include "Enemy.h"
#include "Palette.h"

class StartGameState :public GameState
{
private:

    KeyReader key;
    MouseReader mouse;
    Camera camera;
    Map map;
    Player player;
    Palette palette;

    //  描画する画像をまとめて
    std::vector<GraphDraw> graphs; 
    std::vector<Enemy> enemies;
	

public:

    StartGameState(GameManager* mgr)
        :GameState(mgr){}


    void Init() override;
    void Input()override;
    void Update() override;
    void Draw() override;

};

