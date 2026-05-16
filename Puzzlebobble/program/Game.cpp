#include "Main.h"
#include "Game.h"
#include "Title.h"
#include "Stage.h"
#include "GameOver.h"


//画像
int title_bg;//タイトル背景
int stage_bg;//ステージ背景
int title_ti;//タイトル
int stage_floor;//ステージの床
int stage_line;//ボーだー
int launch_mg;
int bubble_0;
int bubble_1;
int bubble_2;
int bubble_3;

int scene_num;	//どこのシーンにいるのかを見る用の変数
int scene_next;	//次のシーン番号を入れる用の変数

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void GameInit()
{
	scene_num = SCENE_TITLE;
	scene_next = SCENE_TITLE;

	//画像
	title_bg = LoadGraph("data/stateback.png"); //タイトル背景画像
	stage_bg = LoadGraph("data/stage_bg.png");	//ステージ背景画像
	title_ti = LoadGraph("data/title.png");	//ステージ背景画像
	stage_floor = LoadGraph("data/scaffold_1.png");
	stage_line = LoadGraph("data/line.png");	//ステージ背景画像
	launch_mg = LoadGraph("data/launch.png");

	bubble_0 = LoadGraph("data/bubble_red.png");
	bubble_1 = LoadGraph("data/bubble_green.png");
	bubble_2 = LoadGraph("data/bubble_blue.png");
	bubble_3 = LoadGraph("data/bubble_yellow.png");

	TitleInit();

}
//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void GameUpdate()
{
	//	今のシーン番号と次に行きたいシーン番号が違っていたら
//	シーンが切り替わるタイミング
	if (scene_num != scene_next) {
		//	今のシーン番号を新しく設定しなおして
		scene_num = scene_next;
		//	シーン番号に合わせた初期化処理を呼ぶ
		switch (scene_num) {
		case SCENE_TITLE:
			TitleInit();
			break;

		case SCENE_STAGE:
			StageInit();
			break;
		case SCENE_OVER:
			OverInit();
			break;

		}
	}

	//	今のシーン番号に合わせた更新処理を呼ぶ
	switch (scene_num) {	//	scene_num の値が
	case SCENE_TITLE:		//	SCENE_TITLE（ 0 ）の時は
		TitleUpdate();		//	この処理をします
		break;				//	break; は if 文でいうところのカッコ閉じ

	case SCENE_STAGE:
		StageUpdate();
		break;
	case SCENE_OVER:
		OverUpdate();
		break;

	}

}
//---------------------------------------------------------------------------------
//	描画処理
//---------------------------------------------------------------------------------
void GameRender()
{
	//	今のシーン番号に合わせた描画処理を呼ぶ
	switch (scene_num) {
	case SCENE_TITLE:
		TitleRender();
		break;
	case SCENE_STAGE:
		StageRender();
		break;
	}

}

//---------------------------------------------------------------------------------
//	終了処理
//---------------------------------------------------------------------------------
void GameExit()
{
}
