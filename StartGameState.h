#pragma once
#include "GameState.h"
#include "KeyReader.h"
#include <vector>
#include "Map.h"
#include "MouseReader.h"
#include "Graph.h"
#include "Camera.h"
#include "Player.h"

class StartGameState :public GameState
{
private:

    KeyReader key;
    MouseReader mouse;
    Camera camera;
    Map map;
    Player player;
    //  描画する画像をまとめて
    std::vector<GraphDraw> graphs; 
	

public:

    StartGameState(GameManager* mgr)
        :GameState(mgr){}


    void Init() override;
    void Input()override;
    void Update() override;
    void Draw() override;

};

