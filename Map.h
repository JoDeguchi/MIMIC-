#pragma once
#include "DxLib.h"
#include <vector>
#include "Leaf.h"

class Camera;

//  マップ
class Map
{
private:

    // 画像のハンドル（読み込み失敗なら -1）
    int stumpImg = -1;
    int logImg = -1;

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
    // 木
    struct Tree
    {
        float x, y;         //  幹の位置
        float trunkScale;   //  幹の画像の倍率
        float spendRadius;  //  枝葉の広がり半径
        LeafType type;      //  枝葉の種類
        std::vector<LeafPiece> leaves;  //  枝葉の葉っぱ
    };
    //------------------------------------------
    //  落ち葉だまり（同じ種類の葉っぱが、円状に集まった場所）
    struct LeafPile
    {
        float x, y;                     //  中心
        float radius;                   //  広がりの半径
        LeafType type;                  //  葉っぱの種類
        std::vector<LeafPiece> leaves;  //  集まっている葉っぱたち
    };
    //------------------------------------------
    //  切り株
    struct Stump
    {
        float x, y;     //  位置
        float scale;    //  画像の倍率
    };
    //------------------------------------------
    //  倒木
    struct FallenTree
    {
        float x, y;     //  位置
        float scale;    //  画像の倍率
        bool flip;      //  左右反転するかどうか
    };
    //------------------------------------------
    //  物体それぞれが重ならないように
    struct Placed
    {
        float x, y;     //  位置
        float space;    //  場所の取り分
    };
    
    //  コンテナ配列
    std::vector<Blob>           blobs;          //  しみ
    std::vector<LeafPiece>      floorLeaves;    //  落ち葉
    std::vector<Tree>           trees;          //  木
    std::vector<LeafPile>       piles;          //  落ち葉だまり
    std::vector<Stump>          stumps;         //  切り株
    std::vector<FallenTree>     logs;           //  倒木
    std::vector<Placed>         placed;         //  置いたのを記録

    //  生成
    void CreateBlobs();         //   しみ
    void CreateFloorLeaves();   //  落ち葉
    //  木を置いて生成
    void AddTree(float x, float y, float trunkScale, float canopyR,
        int leafCount, float sizeMin, float sizeMax);
    void CreateTrees();
    //  落ち葉だまり
    void CreateLeafPiles();
    // 切り株と倒木を生成
    void CreateObjects();        

    // 空いている場所を探す
    bool TryPlace(float space, float& outX, float& outY);
  
public:
    // コンストラクタ画像の読み込み
    Map();
    // 画像の解放
    ~Map();
    // 画像のハンドルを持つので、コピーは禁止
    Map(const Map&) = delete;
    Map& operator=(const Map&) = delete;
    // マップ初期化
    void Init();
    //   描画
    void Draw(const Camera& camera) ;
    //  木の枝葉
    void DrawCanopy(const Camera& camera);
    //  マップ全体の幅と高さをゲッター関数で呼ぶ
    int GetWidth()  const;
    int GetHeight() const;

    //  当たり判定：プレイヤー(x,y,半径 r)を、障害物の外へ押し出す
    void ResolveCollision(float& x, float& y, float r) const;
    //  敵から隠れているか
    bool IsCamouflaged(float x, float y, LeafType type) const;

};