#include "BackGround.h"
#include "DxLib.h"
#include "const.h"


int background_image;
int ground_image;
int line_image;
int launch_image;

void backGroundInit()
{
	background_image = LoadGraph("background.png");
	ground_image = LoadGraph("ground.png");
	line_image = LoadGraph("line.png");
	launch_image = LoadGraph("launch/launch_pad_1.png");
}
void backGroundUpdate()
{

}
void backGroundRender()
{
	DrawExtendGraph(0, 0, 1276, 888, background_image, TRUE);
	DrawLine(375, 90, 375, 888, GetColor(0, 255, 0));
	DrawLine(895, 90, 895, 888, GetColor(0, 255, 0));
	DrawLine(375, 90, 895, 90, GetColor(0, 255, 0));

	DrawExtendGraph(0, 888, 1276, 908, ground_image, TRUE);
	DrawExtendGraph(375, 650, 895, 660, line_image, TRUE);
	DrawExtendGraph(538, 730, 738, 888, launch_image, TRUE);

	//DrawGraph(10.0f, 10.0f, background_image, TRUE);
	//DrawBoxAA(0.0f, 10.0f, 100.0f, 100.0f, GetColor(255, 255, 255),TRUE);
}
void backGroundExit()
{
	DeleteGraph(background_image);

}
