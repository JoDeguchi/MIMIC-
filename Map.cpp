#include "Map.h"
#include "Config.h"
#include "Camera.h"
#include "DrawUtil.h"

using namespace DrawUtil;

namespace
{
    //  マップ全体の大きさ(ワールド座標)
    constexpr int MAP_W = 2600;
    constexpr int MAP_H = 1700;
    //  地面のしみの数
    constexpr int BLOB_COUNT = 180;

    //  落ち葉の数は400に
    constexpr int LEAF_NUM = 400;
}

//  マップ全体の幅高さを渡す
int Map::GetWidth()  const { return MAP_W; }
int Map::GetHeight() const { return MAP_H; }


// 地面のしみを生成
void Map::CreateBlobs()
{
    blobs.clear();  //  まとめて初期化

    for (int i = 0; i < BLOB_COUNT; i++)
    {
        Blob blob_obj; //  しみオブジェクト

        // マップ内にランダム配置
        blob_obj.x = GetRandomF(0, MAP_W);
        blob_obj.y = GetRandomF(0, MAP_H);
        // しみの大きさ
        blob_obj.radius = GetRandomF(30, 90);

        // しみの色をランダムにする
        if (GetRand(1) == 0)
        {
            blob_obj.col = GetColor(18, 34, 18);
        }
        else 
        {
            blob_obj.col = GetColor(52, 80, 40);
        }
    
        blobs.push_back(blob_obj);
    }
}

//  落ち葉生成
void Map::CreateFloorLeaves()
{
    floorLeaves.clear();   //   まとめて初期化

    int leaf_count = LEAF_NUM;  //  数

    for (int i = 0; i < leaf_count; i++) {
        LeafPiece lp;

        //  マップ全体に
        lp.x = GetRandomF(0, MAP_W);
        lp.y = GetRandomF(0, MAP_H);
        // 大きさと向き
        lp.size = GetRandomF(20.0f, 30.0f);
        lp.angle = GetRandomF(0, PI2);
        //  種類
        lp.type = (LeafType)GetRand(LEAF_COUNT - 1);

        floorLeaves.push_back(lp);
    }
}

void Map::Init()
{
    CreateBlobs();          //   地面のしみの呼び出し
    leafRenderer.Init();    //   葉っぱ　一度だけ初期化
    CreateFloorLeaves();    //   落ち葉の呼び出し
}

//  マップの描画
void Map::Draw(const Camera& camera)
{
    //  カメラ座標取得
    const int camX = camera.GetX();
    const int camY = camera.GetY();
    //-------------------------------------------
    //  地面描画
    unsigned int gro_color = GetColor(34, 56, 30);
    DrawFillBox(0, 0, MAP_W, MAP_H , gro_color);
    //------------------------------------------
    //  しみの描画
    SetBlend(70);   //  透明に

    for (size_t i = 0; i < blobs.size(); i++)
    {
        //  画面座標＝ワールド座標ーカメラ座標   に変換
        float screen_x = blobs[i].x - camX;
        float screen_y = blobs[i].y - camY;
        //  画面内に収める
        OnScreen(screen_x, screen_y, blobs[i].radius);
        // しみを描画
        DrawCircleAA(screen_x, screen_y,blobs[i].radius, 32, blobs[i].col, TRUE);
    }
    NoBlend();
    //--------------------------------------------
    //  落ち葉の描画
    for (size_t i = 0; i < floorLeaves.size(); i++)
    {
        float sx = floorLeaves[i].x - camX;
        float sy = floorLeaves[i].y - camY;

        OnScreen(sx, sy, 40.0f);

        leafRenderer.Draw(floorLeaves[i].type, sx, sy,
            floorLeaves[i].size,floorLeaves[i].angle, 255,false);
    }


}