#include "Main.h"
#include "Game.h"
#include "Hit.h"
#include "GameOver.h"



//-------------------
// 変数
//-------------------
extern int stage_bg; //背景
extern int stage_line; //背景
const int BUBBLE_R = 17; //ボブルの半径
extern int stage_floor;
extern int bubble_0;//	0 = 赤
extern int bubble_1;//	1 = 緑
extern int bubble_2;//	2 = 青
extern int bubble_3;//	3 = 黄

extern int launch_mg;//玉出るとこ

//	ボブル画像
int bubble_img[4];

int count = 0;

int STAGE_Y = 86;//ステージH

//ボブル変数
float x = SCREEN_W / 2;
float y = SCREEN_H - 90;

float x_sp = 0;//スピード
float y_sp = 0;

float speed = 8.0f;

// 落ちるボブル用の変数（これだけ！）
float drop_x[50], drop_y[50];
int drop_color[50];
int drop_num = 0; // いま落ちている個数//	飛んでるか
bool shot = false;

int position = 0;
int shot_color = 0;

int shot_count = 0;//	撃った回数

// 行 列//ボブルの２次元配列
int bubble[12][8] =
{
	//	0 = 赤
	//	1 = 緑
	//	2 = 青
	//	3 = 黄
	{0,0,3,3,2,2,1,1},
	{0,0,3,3,2,2,1,-1},
	{2,2,1,1,0,0,3,3},
	{2,1,1,0,0,3,3,-1},

	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1},
	{-1,-1,-1,-1,-1,-1,-1,-1}
};

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void StageInit()
{
	bubble_img[0] = bubble_0;
	bubble_img[1] = bubble_1;
	bubble_img[2] = bubble_2;
	bubble_img[3] = bubble_3;

}
//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void StageUpdate()
{

	//	マウスをクリックしたら
	if (PushMouseInput() && shot == false) {
		//	マウス座標を取得（画面上のどこか）
		int mouse_x = GetMouseX();	//	０～８００
		int mouse_y = GetMouseY();	//	０～６００

		float dis_x = mouse_x - x;
		float dis_y = mouse_y - y;

		x_sp = dis_x / 30;
		y_sp = dis_y / 30;
		shot = true;//	発射
		shot_count++;//何回打ったか
	}

	//	飛んでる時だけ処理
	if (shot == true)
	{
		//	反射
		if (x <= (SCREEN_W - 340) / 2 + 16 ||
			x >= (SCREEN_W - 340) / 2 + 340 - 16)
		{
			x_sp = -x_sp;
		}

		//	移動
		x += x_sp;
		y += y_sp;

		//AI借りました
		if (y <= STAGE_Y + BUBBLE_R)
		{
			shot = false; // 弾を止める

			// 飛んできたX座標から、天井の何番目のマス（0〜7）に一番近いかを計算する
			int target_x = (x - (SCREEN_W - 282) / 2) / (BUBBLE_R * 2 + 4);

			// 0〜7の範囲に収める（画面外へのはみ出し防止）
			if (target_x < 0) target_x = 0;
			if (target_x > 7) target_x = 7;

			// 天井の空いている場所に、今の弾の色を塗る（0段目）
			if (bubble[0][target_x] == -1) {
				bubble[0][target_x] = shot_color;
			}

			//	7発ごとに天井を下げる仕様（天井に直接くっついた時もチェック）
			if (shot_count >= 7)
			{
				STAGE_Y += 34;
				shot_count = 0;
			}

			//	次の色をセットして発射位置へ戻す
			shot_color = GetRand(3);
			x = SCREEN_W / 2;
			y = SCREEN_H - 80;
			x_sp = 0; y_sp = 0;
			return; // このフレームの処理を終了
		}

		//	当たり判定
		for (int by = 0; by < 12; by++)
		{
			for (int bx = 0; bx < 8; bx++)
			{

				//	7発ごとに天井を下げる
				if (shot_count >= 7)
				{
					STAGE_Y += 34;

					shot_count = 0;
				}

				//	空なら飛ばす
				if (bubble[by][bx] == -1)
				{
					continue;
				}

				//	奇数段ズラし
				int position = 0;
				if (by % 2 == 1)
				{
					position = BUBBLE_R;
				}

				//	固定ボブル座標
				int bubble_x = (SCREEN_W - 282) / 2 + position + bx * (BUBBLE_R * 2 + 4);
				int bubble_y = STAGE_Y + by * 34;
				int dx[2][6] = {
				{ -1, 1,  0, 0, -1, -1 }, // 偶数段(0, 2, 4...)のまわり6方向
				{ -1, 1,  0, 0,  1,  1 }  // 奇数段(1, 3, 5...)のまわり6方向
				};
				int dy[6] = { 0, 0, -1, 1, -1,  1 }; // 上下の移動マス目

				//	円同士の当たり判定
				if (CheckCircleHit(x, y, BUBBLE_R, bubble_x, bubble_y, BUBBLE_R))
				{
					//	停止
					x_sp = 0;
					y_sp = 0;
					shot = false;

					// 当たった場所の1つ下にくっつける
					int target_y = by + 1;
					int target_x = bx;

					if (target_y < 12) {
						// 【順番①】まず今の弾の色を塗る
						bubble[target_y][target_x] = shot_color;

						// 【順番②】繋がっている同じ色を「芋づる式」に探して消す
						int check_y[100], check_x[100];
						bool visited[12][8] = { false };

						int find_count = 0;
						int read_index = 0;

						// 自分の場所をメモに登録
						check_y[find_count] = target_y;
						check_x[find_count] = target_x;
						visited[target_y][target_x] = true;
						find_count++;

						// メモが尽きるまでループ
						while (read_index < find_count) {
							int cy = check_y[read_index];
							int cx = check_x[read_index];
							read_index++;

							// ここで上で作った dy と dx を使って6方向をチェックします！
							int row_type = cy % 2;
							for (int i = 0; i < 6; i++) {
								int ny = cy + dy[i];
								int nx = cx + dx[row_type][i];

								if (ny >= 0 && ny < 12 && nx >= 0 && nx < 8) {
									if (!visited[ny][nx] && bubble[ny][nx] == shot_color) {
										visited[ny][nx] = true;
										check_y[find_count] = ny;
										check_x[find_count] = nx;
										find_count++;
									}
								}
							}
						}

						// 【3】もし合計3つ以上なら消す！
						if (find_count >= 3) {

							// --- 手順①：まず、繋がっていた「同じ色のボブル」をその場で消す ---
							for (int i = 0; i < find_count; i++) {
								bubble[check_y[i]][check_x[i]] = -1;
							}

							// --- 手順②：天井（0段目）から繋がっている「安全なボブル」をすべて調べる ---
							bool safe[12][8] = { false }; // 安全ならtrueにするフラグ
							int safe_y[1000], safe_x[1000];
							int safe_count = 0;
							int safe_read = 0;

							// まず、一番上の天井（0段目）に残っているボブルを「安全の出発点」として登録
							for (int bx = 0; bx < 8; bx++) {
								if (bubble[0][bx] != -1) {
									safe_y[safe_count] = 0;
									safe_x[safe_count] = bx;
									safe[0][bx] = true;
									safe_count++;
								}
							}

							// 天井から繋がっている隣のボブルを、芋づる式にすべて「安全」に認定していく
							while (safe_read < safe_count) {
								int cy = safe_y[safe_read];
								int cx = safe_x[safe_read];
								safe_read++;

								int row_type = cy % 2;
								for (int i = 0; i < 6; i++) {
									int ny = cy + dy[i];
									int nx = cx + dx[row_type][i];

									// 画面内、かつボブルが存在していて、まだ安全認定されていないなら
									if (ny >= 0 && ny < 12 && nx >= 0 && nx < 8) {
										if (bubble[ny][nx] != -1 && !safe[ny][nx]) {
											safe[ny][nx] = true; // このボブルは固定されていて安全！
											safe_y[safe_count] = ny;
											safe_x[safe_count] = nx;
											safe_count++;
										}
									}
								}
							}

							// --- 手順③：安全認定されなかった（＝宙に浮いた）ボブルだけを、本来の色で落とす！ ---
							for (int by = 0; by < 12; by++) {
								for (int bx = 0; bx < 8; bx++) {

									// ボブルが存在するのに、天井からの安全ルートがない場合 ＝ 宙に浮いている！
									if (bubble[by][bx] != -1 && !safe[by][bx]) {

										// 落ちるリストに登録して下へ落とす
										if (drop_num < 50) {
											int offset = (by % 2 == 1) ? BUBBLE_R : 0;
											drop_x[drop_num] = (SCREEN_W - 282) / 2 + offset + bx * (BUBBLE_R * 2 + 4);
											drop_y[drop_num] = STAGE_Y + by * 34;
											drop_color[drop_num] = bubble[by][bx]; // そのボブル本来の色
											drop_num++;
										}

										// ステージの固定配置からは消去する
										bubble[by][bx] = -1;
									}
								}
							}
						}

					}

					//	ゲームオーバー判定
					if (bubble_y >= SCREEN_H - 110)
					{
						//scene_next = SCENE_OVER;
					}
					//	次の色
					shot_color = GetRand(3);

					//	発射位置へ戻す
					x = SCREEN_W / 2;
					y = SCREEN_H - 80;

					//	更新終了
					return;

				}
			}
		}
	}
	// --- 落ちる計算（登録されたやつ全員のY座標をただ増やすだけ！） ---
	for (int i = 0; i < drop_num; i++) {
		drop_y[i] += 6.0f; // 下に落ちるスピード

		// 画面の下にはみ出したらリストから消す
		if (drop_y[i] > SCREEN_H + 50) {
			drop_x[i] = drop_x[drop_num - 1];
			drop_y[i] = drop_y[drop_num - 1];
			drop_color[i] = drop_color[drop_num - 1];
			drop_num--;
			i--;
		}
	}}

//---------------------------------------------------------------------------------
//	描画処理
//---------------------------------------------------------------------------------
void StageRender()
{
	//背景
	DrawExtendGraph(0, 0, SCREEN_W, SCREEN_H, stage_bg, TRUE);
	DrawExtendGraph(-10, SCREEN_H - 15, SCREEN_W, SCREEN_H + 10, stage_floor, TRUE);
	DrawExtendGraph((SCREEN_W - 340) / 2,		// 左
		SCREEN_H - 120,							// 上
		(SCREEN_W - 340) / 2 + 340,// 右
		SCREEN_H - 110,					// 下
		stage_line,
		TRUE
	);

	//DrawExtendGraph(SCREEN_W / 2 , SCREEN_H -140, SCREEN_W / 2 +40, SCREEN_H-10, launch_mg, TRUE);
	
	//	色配列
	int color[4] =
	{
		GetColor(255, 0, 0),			//	0 = 赤
		GetColor(0, 255, 0),			//	1 = 緑
		GetColor(0, 0, 255),			//	2 = 青
		GetColor(255, 255, 0)			//	3 = 黄
	};	


	//打つボブル
	DrawRotaGraph(x,y,1.7f,0.0f,bubble_img[shot_color],TRUE);
	for (int y = 0; y < 12; y++)
	{
		for (int x = 0; x < 8; x++)
		{
			//	空なら飛ばす
			if (bubble[y][x] == -1)
			{
				continue;
			}

			//	奇数段だけ少し右へzurasう
			int position = 0;
			if (y % 2 == 1)
			{
				position = BUBBLE_R;
			}

			DrawRotaGraph((SCREEN_W - 282) / 2+ position+ x * (BUBBLE_R * 2 + 4),STAGE_Y + y * 34,1.7f,0.0f,bubble_img[bubble[y][x]],TRUE
			);
		}
	}

	// --- 落ちているボブルをまとめて描画 ---
	for (int i = 0; i < drop_num; i++) {
		//DrawCircle(drop_x[i], drop_y[i], BUBBLE_R, color[drop_color[i]], TRUE);
		DrawRotaGraph(drop_x[i],drop_y[i],1.7f,0.0f,bubble_img[drop_color[i]],TRUE);
	}


	//ゲームクリア

	//ゲームオーバー

}

//---------------------------------------------------------------------------------
//	終了処理
//---------------------------------------------------------------------------------
void StageExit()
{
}
