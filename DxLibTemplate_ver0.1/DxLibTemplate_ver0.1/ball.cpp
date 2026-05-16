#include "ball.h"
#include "DxLib.h"
#include <cmath>
#include "keyManager.h"

Float2 start;
float ball_r;
float ball_d;


// 0:空, 1:赤, 2:黄色, 3:青, 4:緑
int field[STAGE_HEIGHT][STAGE_WIDTH] = {
	{1, 1, 2, 2, 3, 3, 4, 4},
	{1, 1, 2, 2, 3, 3, 4, 0},
	{3, 3, 4, 4, 1, 1, 2, 2},
	{3, 4, 4, 1, 1, 2, 2, 0},
	{0, 0, 0, 0, 0, 0, 0, 0}
};

int memoX[STAGE_HEIGHT * STAGE_WIDTH];
int memoY[STAGE_HEIGHT * STAGE_WIDTH];
int eraseCount;


// 6方向の座標
int dx_even[] = { 1, -1,  0, -1, 0, -1 };
int dy_even[] = { 0,  0, -1, -1, 1,  1 };

int dx_odd[] = { 1, -1,  1,  0, 1, 0 };
int dy_odd[] = { 0,  0, -1, -1, 1, 1 };



//----------------------初期化処理----------------------
void Ball::Init()
{
	// ----- 撃ち落とす用のボール ------
	start.x = 409.0f;
	start.y = 122.0f;
	ball_r = 31;
	ball_d = ball_r * 2 + 2;


	// ----- 手持ちのボール -----
	pos.x = 650.0f;       // 発射台のセンター
	pos.y = 800.0f;       // 画面の下の方
	vel.x = 0;
	vel.y = 0;
	player_color = 1 + (GetRand(3)); // ランダムな色(1～4)
	moving = false;

	angle = -80.0f;

	ball_blue = LoadGraph("bubble/bubble_blue_burst_1.png");
	ball_red = LoadGraph("bubble/bubble_red_burst_1.png");
	ball_green = LoadGraph("bubble/bubble_green_burst_1.png");
	ball_yellow = LoadGraph("bubble/bubble_yellow_burst_1.png");

	game_clear = false;

	bgm = LoadSoundMem("PB_PLAY_BGM.wav");
	if (bgm == -1) {
		// ファイル名が間違っているか、置く場所が違うとここを通ります
		printfDx("BGMの読み込みに失敗したよ！ファイル名を確認してね\n");
	}
	else {
		PlaySoundMem(bgm, DX_PLAYTYPE_LOOP);
	}
}


//----------------------座標計算用----------------------
Float2 Ball::GetBallPos(int x, int y) 
{
	float tx = start.x + (x * ball_d);
	float ty = start.y + (y * 57.0f);
	if (y % 2 != 0) tx += ball_r;	// 半個分だけずらす

	return { tx, ty };
}

void Ball::CheckConnect(int x, int y, int color) {
	// 画面外なら何もしない
	if (x < 0 || x >= STAGE_WIDTH || y < 0 || y >= STAGE_HEIGHT) return;

	if (field[y][x] != color) return;

	// 自分をチェック済みにする
	field[y][x] = 0;
	eraseCount++;

	// 消した場所をメモっておく
	memoX[eraseCount - 1] = x;
	memoY[eraseCount - 1] = y;

	// 周り6方向に対して呼び出す
	int* dx = (y % 2 == 0) ? dx_even : dx_odd;
	int* dy = (y % 2 == 0) ? dy_even : dy_odd;

	for (int i = 0; i < 6; i++) {
		CheckConnect(x + dx[i], y + dy[i], color); // 自分を呼び出す
	}
}

void Ball::CheckFloating(int x, int y, bool connected[STAGE_HEIGHT][STAGE_WIDTH]) {
	// 画面外、ボールがない、調査済みなら帰る
	if (x < 0 || x >= STAGE_WIDTH || y < 0 || y >= STAGE_HEIGHT) return;
	if (field[y][x] == 0 || connected[y][x]) return;

	// 天井からつながっている印をつける
	connected[y][x] = true;

	// 周り6方向を芋づる式に調べる
	int* dx = (y % 2 == 0) ? dx_even : dx_odd;
	int* dy = (y % 2 == 0) ? dy_even : dy_odd;
	for (int i = 0; i < 6; i++) {
		CheckFloating(x + dx[i], y + dy[i], connected);
	}
}


//----------------------更新処理----------------------
void Ball::Update()
{
	if (game_clear) {
		if (CheckHitKey(KEY_INPUT_R)) {
			Init(); 
		}
		return;
	}

	// ----- 手持ちのボール -----
	// 角度の調節
	if (CheckHitKey(KEY_INPUT_LEFT))  angle -= 2.0f;
	if (CheckHitKey(KEY_INPUT_RIGHT)) angle += 2.0f;

	// 撃てる範囲の制限 (-170度 ～ -10度)
	if (angle < -170.0f) angle = -170.0f;
	if (angle > -10.0f)  angle = -10.0f;

	// スペースを押したら
	if (pushHitKey(KEY_INPUT_SPACE)) {
		float speed = 15.0f;				// スピード
		float rad = TO_RADIAN(angle);	// 角度

		vel.x = speed * GetLength_RotSotte(rad); // 横方向
		vel.y = speed * GetLength_RotMukai(rad); // 縦方向

		moving = true;
	}


	// 動いている状態だと 
	if (moving) {
		// 1. 移動させる
		pos.x += vel.x;
		pos.y += vel.y;

		// 2. 左右の壁で反射（壁バン）
		// ステージの左端と右端の座標に合わせて数字を調整する
		if (pos.x < 400.0f) {
			pos.x = 400.0f;
			vel.x *= -1.0f;
		}
		if (pos.x > 865.0f) {
			pos.x = 865.0f;
			vel.x *= -1.0f;
		}
		bool hitOccurred = false;


		// 天井にくっつく
		if (pos.y <= start.y) {
			int hit_y = 0;
			int hit_x = (int)((pos.x - start.x + ball_r) / ball_d);

			if (hit_x < 0) hit_x = 0;
			if (hit_x >= STAGE_WIDTH) hit_x = STAGE_WIDTH - 1;

			if (field[hit_y][hit_x] == 0) {
				field[hit_y][hit_x] = player_color;

				// 同じ色消去
				eraseCount = 0;
				CheckConnect(hit_x, hit_y, player_color);
				// もし３つ以上つながっていたら
				if (eraseCount < 3) {
					for (int i = 0; i < eraseCount; i++) {
						field[memoY[i]][memoX[i]] = player_color;
					}
				}
				hitOccurred = true;
			}
		}



		// 当たり判定
		for (int y = 0; y < STAGE_HEIGHT; y++) {
			for (int x = 0; x < STAGE_WIDTH; x++) {
				if (field[y][x] > 0) {
					// 座標を計算
					Float2 targetPos = GetBallPos(x, y);
					// 距離を計算
					float d = GetFloat2Distance(pos, targetPos);
					// 当たり判定
					if (d <= ball_d) {
						int hit_y = (int)(( (pos.y - vel.y * 0.8f) - start.y + 28.5f) / 57.0f);
						int hit_x = (int)(((pos.x - vel.x * 0.5f) - start.x + 32.0f) / 64.0f);


						if (hit_y >= 0 && hit_y < STAGE_HEIGHT && hit_x >= 0 && hit_x < STAGE_WIDTH) {
							if (field[hit_y][hit_x] == 0) {
								field[hit_y][hit_x] = player_color;

								eraseCount = 0;
								// つながってる同じ色を0にしていく
								CheckConnect(hit_x, hit_y, player_color);

								// ボールが3つ未満なら
								if (eraseCount < 3) {
									for (int i = 0; i < eraseCount; i++) {
										field[memoY[i]][memoX[i]] = player_color;
									}
								}

							}
						}

						hitOccurred = true;

						break;
					}
				}
			}
			if (hitOccurred) break;
		}
		if (hitOccurred) {
			// fieldと同じ配列の形を用意
			bool connected[STAGE_HEIGHT][STAGE_WIDTH];
			for (int j = 0; j < STAGE_HEIGHT; j++) {
				for (int i = 0; i < STAGE_WIDTH; i++) {
					connected[j][i] = false;	// これでリセット
				}
			}
			// 天井につながってるボールを調べる
			for (int x_check = 0; x_check < STAGE_WIDTH; x_check++) {
				if (field[0][x_check] > 0) {				// 天井にボールがあったら
					CheckFloating(x_check, 0, connected);	// 配列にメモする
				}
			}

			// 取り残されたボールの削除
			for (int j = 0; j < STAGE_HEIGHT; j++) {
				for (int i = 0; i < STAGE_WIDTH; i++) {
					if (field[j][i] > 0 && connected[j][i] == false) {	// ボールはあるけど天井とつながっていない
						field[j][i] = 0;
					}
				}
			}

			moving = false;
			vel.x = 0.0f;
			vel.y = 0.0f;

			pos.x = 650.0f;		//pos.x初期値
			pos.y = 800.0f;		//pos.y初期値

			// 次の色を指定
			player_color = 1 + (GetRand(3));

			// ボールが一つも残っていなかったら
			bool ball_exists = false;
			for (int j = 0; j < STAGE_HEIGHT; j++) {
				for (int i = 0; i < STAGE_WIDTH; i++) {
					if (field[j][i] > 0) {
						ball_exists = true;
						break;
					}
				}
				if (ball_exists) break;
			}
			if (ball_exists == false) {
				game_clear = true;		// クリア
				StopSoundMem(bgm);
			}
		}
		
	}


	// デバッグ
	//if (pos.y < 0) Init();

}


//----------------------描画処理----------------------
void Ball::Render()
{
	// ----- 撃ち落とす用のボール ------
	for (int y = 0; y < STAGE_HEIGHT; y++) {
		for (int x = 0; x < STAGE_WIDTH; x++) {
			if (field[y][x] > 0) {
				Float2 ballPos = GetBallPos(x, y);
				int x1 = (int)(ballPos.x - ball_r);
				int y1 = (int)(ballPos.y - ball_r);
				int x2 = (int)(ballPos.x + ball_r);
				int y2 = (int)(ballPos.y + ball_r);

				int current_gh = 0;
				if (field[y][x] == 1) current_gh = ball_red;
				else if (field[y][x] == 2) current_gh = ball_yellow;
				else if (field[y][x] == 3) current_gh = ball_blue;
				else if (field[y][x] == 4) current_gh = ball_green;

				//DrawCircle((int)ballPos.x, (int)ballPos.y, ball_r, color, TRUE);
				if (current_gh != 0) {
					DrawExtendGraph(x1, y1, x2, y2, current_gh, TRUE);
				}
			}
		}
	}


	// ----- 手持ちのボール -----
	int px1 = (int)(pos.x - 32);
	int py1 = (int)(pos.y - 32);
	int px2 = (int)(pos.x + 32);
	int py2 = (int)(pos.y + 32);

	int player_gh = 0;
	if (player_color == 1)      player_gh = ball_red;
	else if (player_color == 2) player_gh = ball_yellow;
	else if (player_color == 3) player_gh = ball_blue;
	else if (player_color == 4) player_gh = ball_green;

	//DrawCircle((int)pos.x, (int)pos.y, 32, c, TRUE);
	if(player_gh != 0) {
		DrawExtendGraph(px1, py1, px2, py2, player_gh, TRUE);
	}


	if (!moving) {
		float lineLength = 150.0f; // ガイドの長さ
		float rad = TO_RADIAN(angle);

		// 線の先端の座標を計算
		float targetX = pos.x + GetLength_RotSotte(rad) * lineLength;
		float targetY = pos.y + GetLength_RotMukai(rad) * lineLength;

		// 白い線を引く
		DrawLine((int)650.0f, (int)800.0f, (int)targetX, (int)targetY, GetColor(255, 255, 255));
	}

	if (game_clear) {
		// 文字を表示
		int textColor = GetColor(255, 255, 255); // 白
		DrawString(600, 400, "ROUND CLEAR", textColor);
		//DrawString(520, 450, "PRESS R KEY TO RESET", textColor);
	}
}

	

//-----------------------終了------------------------
void Ball::Exit()
{

}
