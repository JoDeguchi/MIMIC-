#include "DxLib.h"
#include "Leaf.h"
#include "Map.h"

class Camera;
class Map;

class Player
{
private:
	float pos_x = 0.0f, pos_y = 0.0f;       //  位置（ワールド座標）
	float angle = 0.0f;						//  向き（0 = 上向き）
	LeafType leaf = LEAF_GREEN;				//  今の葉っぱ（最初は緑）
	Leaf leaf_obj;							//	葉のインスタンス

	float walk_anim = 0;					//	足の歩くアニメ
	float pop_timer = 0.0f;					//	着替え直後のふくらみ用

	bool hidden = false;					//	隠れているか
	int hideIcon = -1;						//	隠れているときの目印の画像


public:

	Player() = default;
	~Player();
	Player(const Player&) = delete;				//	画像のハンドルを持つので、コピー禁止
	Player& operator=(const Player&) = delete;

	void Init(float startX, float startY);	//	開始地点も
	void Update(const Map& map);
	void Draw(const Camera& camera) ;

	float GetX() const { return pos_x; }
	float GetY() const { return pos_y; }

	//	プレイヤーに今の葉っぱを渡す
	void SetLeaf(LeafType type) {
		if (type == leaf) return;		//	同じ葉っぱなら、何もしない
		leaf = type;
		pop_timer = 1.0f;				//	ふくらみ開始
	}
	LeafType GetLeaf() const { return leaf; }
	//	隠れているか
	void SetHidden(bool h) { hidden = h; }
	bool IsHidden() const { return hidden; }
};