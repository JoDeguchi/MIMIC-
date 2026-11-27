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

    //  木の本数大きさ別
    constexpr int BIG_TREE_COUNT = 24;      // 大きな木の数
    constexpr int SMALL_TREE_COUNT = 14;    // 小さな木の数

    // 切り株の数
    constexpr int STUMP_COUNT = 10;
    // 倒木の数
    constexpr int LOG_COUNT = 6;
    // 物が占めるおおよその半径（倍率1.0のとき）
    constexpr float STUMP_RADIUS = 50.0f;
    constexpr float LOG_RADIUS = 80.0f;   // 倒木は細長いので、長さの半分
    constexpr float GAP = 25.0f;          // 余白

    //  ---- 当たり判定 ----
    constexpr float TRUNK_HIT = 0.8f;      // 幹の画像の半径(50)のうち、実際に当たる割合
    constexpr float LOG_HALF_LEN = 62.0f;  // 倒木の線分の、半分の長さ（倍率1.0のとき）
    constexpr float LOG_THICK = 20.0f;     // 倒木の太さの半分（倍率1.0のとき）
    constexpr float LOG_TILT = 25.0f * 3.14159265f / 180.0f;  // 倒木画像の傾き（縦から25度）

    //  落ち葉だまり
    constexpr int   PILE_COUNT = 20;            //  数（5種類 × 4つ）
    constexpr float PILE_RADIUS_MIN = 55.0f;    //  半径の最小
    constexpr float PILE_RADIUS_MAX = 80.0f;    //  半径の最大
    constexpr float PILE_HIDE_RATE = 0.9f;      //  円のどこまでで隠れるか（外の葉っぱは、はみ出すので）
    constexpr float TREE_HIDE_RATE = 0.75f;     //  枝葉の円のどこまでで隠れるか
}

//  マップ全体の幅高さを渡す
int Map::GetWidth()  const { return MAP_W; }
int Map::GetHeight() const { return MAP_H; }

Map::Map()
{
    stumpImg = LoadGraph("data/kirikabu.png");
    logImg = LoadGraph("data/maruta.png");
}

Map::~Map()
{
    if (stumpImg != -1) DeleteGraph(stumpImg);
    if (logImg != -1) DeleteGraph(logImg);
}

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

//  木を一本作る準備
//  幹の位置と幹の大きさと広がり半径と葉の数と木の大きさ
void Map::AddTree(float x, float y, float trunkScale, float spendRadius,
    int leafCount, float sizeMin, float sizeMax)
{
    Tree tree;
    tree.x = x; tree.y = y;
    tree.trunkScale = trunkScale;
    tree.spendRadius = spendRadius;
    tree.type = (LeafType)GetRand(LEAF_COUNT - 1);

    //  枝葉の準備
    for (int i = 0; i < leafCount; i++) {
        //  向き360度
        float ang = GetRandomF(0.0f, PI2);
        //  中心からの距離（均等にするために平方根）
        float center_dist = spendRadius * 0.88f * 
            sqrt(GetRandomF(0.0f, 1.0f));

        LeafPiece lp;
        lp.x = x + cosf(ang) * center_dist;       //  木の位置 ＋ ずれ
        lp.y = y + sinf(ang) * center_dist;
        lp.size = GetRandomF(sizeMin, sizeMax);
        lp.angle = GetRandomF(0, PI2);
        lp.type = tree.type;
        tree.leaves.push_back(lp);
    }
    trees.push_back(tree);
}
//  木の生成
void Map::CreateTrees()
{
    trees.clear();
    placed.clear();

    float x = 0; float y = 0;

    //  大きな木
    for (int i = 0; i < BIG_TREE_COUNT; i++) {

        if (!TryPlace(62.0f, x, y)) continue;
        AddTree(x, y, 0.50f, 100.0f, 52, 46.0f, 58.0f);
    }
    //  小さな木
    for (int i = 0; i < SMALL_TREE_COUNT; i++) {
        if (!TryPlace(55.0f, x, y)) continue;
        AddTree(x, y, 0.20f, 50.0f, 14, 30.0f, 38.0f);
    }
}
//  落ち葉だまり生成
void Map::CreateLeafPiles()
{
    piles.clear();
    float x = 0, y = 0;

    for (int i = 0; i < PILE_COUNT; i++)
    {
        float radius = GetRandomF(PILE_RADIUS_MIN, PILE_RADIUS_MAX);

        //  ほかの物（木・切り株・倒木・ほかの落ち葉だまり）と、重ならない場所を探す
        if (!TryPlace(radius + 10.0f, x, y)) continue;

        LeafPile pile;
        pile.x = x;  pile.y = y;
        pile.radius = radius;
        //  i を種類の数で割ったあまり → 5種類が、同じ数ずつ出る
        pile.type = (LeafType)(i % LEAF_COUNT);

        //  葉っぱの数 ＝ 面積に比例（半径が大きいほど多い）
        int leafCount = (int)(radius * radius / 150.0f);

        for (int j = 0; j < leafCount; j++)
        {
            float ang = GetRandomF(0.0f, PI2);
            float dist = radius * sqrtf(GetRandomF(0.0f, 1.0f));   //  円の中に均等に

            LeafPiece lp;
            lp.x = x + cosf(ang) * dist;
            lp.y = y + sinf(ang) * dist;
            lp.size = GetRandomF(22.0f, 30.0f);
            lp.angle = GetRandomF(0.0f, PI2);
            lp.type = pile.type;
            pile.leaves.push_back(lp);
        }
        piles.push_back(pile);
    }
}

//  物体生成（切り株、倒木）
void Map::CreateObjects()
{
    stumps.clear();
    logs.clear();
    placed.clear();

    float x = 0, y = 0;

    //  切り株
    for (int i = 0; i < STUMP_COUNT; i++) {
        //  大きさ
        float scale = 0.80f;
        // 場所の取り分 ＝ 画像の半径 × 倍率 ＋ 余白
        if (!TryPlace(STUMP_RADIUS * scale + GAP, x, y)) continue;

        Stump s;
        s.x = x; s.y = y; s.scale = scale;
        stumps.push_back(s);

    }

    // 倒木
    for (int i = 0; i < LOG_COUNT; i++)
    {
        float scale = 1.0f;
        if (!TryPlace(LOG_RADIUS * scale + GAP, x, y)) continue;

        FallenTree l;
        l.x = x; l.y = y; l.scale = scale;
        l.flip = (GetRand(1) == 0);     // 半分は、左右反転する
        logs.push_back(l);
    }
}

void Map::Init()
{
    SRand(1234);            //  毎回同じ配置にする
    placed.clear();
    CreateBlobs();          //  地面のしみの呼び出し
    leafRenderer.Init();    //  葉っぱ　一度だけ初期化
    CreateFloorLeaves();    //  落ち葉の呼び出し
    CreateTrees();          //  木の呼び出し
    CreateObjects();        //  物体生成呼び出し
    CreateLeafPiles();      //  落ち葉だまり呼び出し
    SRand(GetNowCount());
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
    //--------------------------------------------
    //  落ち葉だまり
    for (size_t i = 0; i < piles.size(); i++)
    {
        const LeafPile& pile = piles[i];
        float sx = pile.x - camX;
        float sy = pile.y - camY;
        if (!OnScreen(sx, sy, pile.radius + 40.0f)) continue;

        //  下に、暗い円を敷く（こんもりした場所に見える）
        SetBlend(90);
        DrawCircleAA(sx, sy, pile.radius, 32, GetColor(15, 25, 10), TRUE);
        NoBlend();

        //  葉っぱ
        for (size_t j = 0; j < pile.leaves.size(); j++)
        {
            const LeafPiece& lp = pile.leaves[j];
            leafRenderer.Draw(lp.type, lp.x - camX, lp.y - camY,
                lp.size, lp.angle, 255, false);
        }
    }
    //----------------------------------------------
    // 切り株
    // 縮小した画像を、なめらか
    SetDrawMode(DX_DRAWMODE_BILINEAR);
    if (stumpImg != -1) {
        for (size_t i = 0; i < stumps.size(); i++) {
         
            //  画面座標＝ワールド座標ーカメラ座標
            float sx = stumps[i].x - camX;
            float sy = stumps[i].y - camY;

            if (!OnScreen(sx, sy, 60.0f * stumps[i].scale)) continue;

            DrawRotaGraphF(sx, sy, stumps[i].scale,
                0.0, stumpImg, TRUE);
        }
    }
    //--------------------------------------------------
    // 倒木
    if (logImg != -1) {
        for (size_t i = 0; i < logs.size(); i++) {
         
            float sx = logs[i].x - camX;
            float sy = logs[i].y - camY;
            if (!OnScreen(sx, sy, 90.0f * logs[i].scale)) continue;

            DrawRotaGraphF(sx, sy, logs[i].scale, 
                0.0, logImg, TRUE, logs[i].flip ? TRUE : FALSE);
        }
    }
    SetDrawMode(DX_DRAWMODE_NEAREST);       // 元に戻す
}

//  木の枝葉の描画
void Map::DrawCanopy(const Camera& camera) 
{
    //  カメラ座標取得
    const int camX = camera.GetX();
    const int camY = camera.GetY();

    for (size_t i = 0; i < trees.size(); i++)
    {
        //  画面座標に変換
        float sx = trees[i].x - camX;
        float sy=  trees[i].y - camY;

        //  木の幹の描画
        if (stumpImg != -1 &&
            OnScreen(sx, sy, 60.0f * trees[i].trunkScale))
        {
            SetDrawMode(DX_DRAWMODE_BILINEAR);
            DrawRotaGraphF(sx, sy, trees[i].trunkScale,
                0.0, stumpImg, TRUE);
            SetDrawMode(DX_DRAWMODE_NEAREST);
        }

        //  枝葉の半径で描画させるように
        if (!OnScreen(sx, sy, trees[i].spendRadius+60.0f))continue;
        //  枝葉の複数の葉っぱ
        for (size_t j = 0; j < trees[i].leaves.size(); j++)
        {
            const LeafPiece& lp = trees[i].leaves[j];
            leafRenderer.Draw(trees[i].type, lp.x - camX, lp.y - camY, 
                lp.size, lp.angle, 200, false);
        }
    }
}


//  置き場所を探す
//  ランダムでする用のspace最小値。
bool Map::TryPlace(float arg_space, float& outX, float& outY)
{
    //  最大８０回試行
    for (int i = 0; i < 80; i++) {
        //  マップ上に
        float x = GetRandomF(arg_space, MAP_W - arg_space);
        float y = GetRandomF(arg_space, MAP_H - arg_space);

        //  距離感（近すぎないか）2つの距離の合計より小さいときはだめと判断
        bool ok = true;
        for (size_t j = 0; j < placed.size(); j++) {
            if (GetDistance(x, y, placed[j].x, placed[j].y)
                < arg_space + placed[j].space) {

                ok = false;
                break;
            }
        }

        if (!ok) continue;  //  だめなら位置を選びなおす
        //  置けたら記録
        Placed p;
        //  置き換え
        p.x = x;  p.y = y;  p.space = arg_space;
        placed.push_back(p);

        outX = x;
        outY = y;

        return true;
    }
    return false;
}

//  当たり判定押し戻し
void Map::ResolveCollision(float& px, float& py, float pr) const
{
    //  木の幹
    for (size_t i = 0; i < trees.size(); i++) {
        const Tree& t = trees[i];
        PushOutCircle(px, py, pr, t.x, t.y, STUMP_RADIUS * t.trunkScale * TRUNK_HIT);
    }
    //  切り株
    for (size_t i = 0; i < stumps.size(); i++) {
        const Stump& s = stumps[i];
        PushOutCircle(px, py, pr, s.x, s.y, STUMP_RADIUS * s.scale * TRUNK_HIT);
    }
    //  倒木
    for (size_t i = 0; i < logs.size(); i++) {
        const FallenTree& l = logs[i];

        //  線分の向き（画像が縦から傾いている。反転なら逆向きに傾く）
        float dirX = sinf(LOG_TILT) * (l.flip ? -1.0f : 1.0f);
        float dirY = -cosf(LOG_TILT);
        float half = LOG_HALF_LEN * l.scale;

        PushOutSegment(px, py, pr,
            l.x - dirX * half, l.y - dirY * half,     //  a：片はし
            l.x + dirX * half, l.y + dirY * half,     //  b：もう片はし
            LOG_THICK * l.scale);
    }
}
//  隠れているかの判定
bool Map::IsCamouflaged(float x, float y, LeafType type) const
{
    //  同じ種類の、落ち葉だまりの中
    for (size_t i = 0; i < piles.size(); i++) {
        const LeafPile& p = piles[i];
        if (p.type != type) continue;
        if (GetDistance(x, y, p.x, p.y) < p.radius * PILE_HIDE_RATE) return true;
    }
    //  同じ種類の葉っぱの、木の下
    for (size_t i = 0; i < trees.size(); i++) {
        const Tree& t = trees[i];
        if (t.type != type) continue;
        if (GetDistance(x, y, t.x, t.y) < t.spendRadius * TREE_HIDE_RATE) return true;
    }
    return false;
}
