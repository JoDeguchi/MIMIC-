#pragma once
#include "DxLib.h"
#include <vector>
#include "Leaf.h"

class Camera;

//  マップ
class Map
{
private:
    //------------------------------------------
    // 地面のしみのデータ
    struct Blob
    {
        float x, y;          // 位置
        float radius;        // 半径
        unsigned int col;    // 色
    };
    //------------------------------------------
    //  落ち葉
    struct LeafPiece
    {
        float x, y;
        float size;
        float angle;
        LeafType type;
    };
    Leaf leafRenderer;
    //-----------------------------------------
    //  コンテナ配列
    std::vector<Blob> blobs;            //  しみ
    std::vector<LeafPiece> floorLeaves; //  落ち葉

    //  生成
    void CreateBlobs();         //   しみ
    void CreateFloorLeaves();   //  落ち葉
  

public:
    // マップ初期化
    void Init();
    //   描画
    void Draw(const Camera& camera) ;

    //  マップ全体の幅と高さをゲッター関数で呼ぶ
    int GetWidth()  const;
    int GetHeight() const;

};