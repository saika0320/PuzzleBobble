#include "const.h"
#include"float2.h"

const int STAGE_WIDTH = 8;
const int STAGE_HEIGHT = 15;

class Ball
{
public:

	void Init();
	void Update();
	void Render();
	void Exit();



	Float2 pos;       // 座標
	Float2 vel;     // 速度
	int player_color;        // 色(1～4)
	bool moving;    // 飛んでいる最中か
	float angle;	// 今の向き


	Float2 GetBallPos(int x, int y);
	void CheckConnect(int x, int y, int color);
	void CheckFloating(int x, int y, bool connected[STAGE_HEIGHT][STAGE_WIDTH]);


	// プレイヤーの移動スピード
#define PLAYER_MOV_SPEED 5.0f

//	プレイヤーの回転スピード（度）
#define PLAYER_ROT_SPEED	3.0f


#define STAGE_WIDTH 8		//横に並ぶ最大の数
#define STAGE_HEIGHT 12		//縦に並ぶ最大の数


	int ball_blue;
	int ball_red;
	int ball_green;
	int ball_yellow;

	bool game_clear;

	int bgm;
};