#include "stage.h"
#include "backGround.h"
#include "ball.h"

Ball ball;

void stageInit()
{
	backGroundInit();
	ball.Init();

}
void stageUpdate()
{
	ball.Update();


}
void stageRender()
{
	backGroundRender();
	ball.Render();

}
void stageExit() 
{
	backGroundExit();
	ball.Exit();

}