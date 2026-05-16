#include "Main.h"
#include "Game.h"
#include "Title.h"

extern int title_bg;		//	タイトル背景画像
extern int title_ti;		//	タイトル


void TitleInit()
{
}

void TitleUpdate()
{
	//	スペースキーを押したら
	if (PushHitKey(KEY_INPUT_SPACE)) {
		//	次に行きたいシーン
		scene_next = SCENE_STAGE;
	}

}

void TitleRender()
{
	//	背景画像の描画
	DrawExtendGraph(0, 0, SCREEN_W, SCREEN_H, title_bg, TRUE);
	//	背景画像の描画
	DrawExtendGraph(
		(SCREEN_W - 390) / 2,
		(SCREEN_H - 292) / 2,
		(SCREEN_W - 390) / 2 + 390,
		(SCREEN_H - 292) / 2 + 292,
		title_ti,
		TRUE
	);
}

void TitleExit()
{
}
