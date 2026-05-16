#include "dxlib.h"
#include <string.h>
#include <cmath>

static const int KEY_STATE_BUFFER_LENGTH = 256;
static const int KEY_STATE_BUFFER_ROW = 2;
static char keyStateBuffer[KEY_STATE_BUFFER_ROW][KEY_STATE_BUFFER_LENGTH];
static char keyStateBufferTrigger[KEY_STATE_BUFFER_LENGTH];
static int currentBufferIdx = 0;

static const int STR_KEY_STATE_BUFFER_LENGTH = KEY_STATE_BUFFER_LENGTH + 1;
static const int STR_KEY_STATE_BUFFER_ROW = 2;
static char strKeyStateBuffer[STR_KEY_STATE_BUFFER_ROW][STR_KEY_STATE_BUFFER_LENGTH];

// キーマネージャの初期化
void initKeyManager()
{
	for ( int row = 0; row < KEY_STATE_BUFFER_ROW; row++)
	{
		char* curBuffer = keyStateBuffer[row];
		for ( int col = 0; col < KEY_STATE_BUFFER_LENGTH; col++ )
		{
			curBuffer[col] = 0;
		}
	}
	currentBufferIdx = 0;

	for (int row = 0; row < STR_KEY_STATE_BUFFER_ROW; row++)
	{
		char* curBuffer = strKeyStateBuffer[row];
		for (int col = 0; col < STR_KEY_STATE_BUFFER_LENGTH; col++)
		{
			curBuffer[col] = '0';
		}
		curBuffer[STR_KEY_STATE_BUFFER_LENGTH - 1] = '\0';
	}

}

// キーの状態を更新
void updateKeyState()
{
	int nextCurBufferIdx = (currentBufferIdx + 1) % KEY_STATE_BUFFER_ROW;
	char* curBuffer = keyStateBuffer[nextCurBufferIdx];
	char* prevBuffer = keyStateBuffer[currentBufferIdx];

	GetHitKeyStateAll(curBuffer);

	for ( int col = 0; col < KEY_STATE_BUFFER_LENGTH; col++ )
	{
		keyStateBufferTrigger[col] = (prevBuffer[col] == 0) && (curBuffer[col] == 1) ? 1 : 0;
	}

	currentBufferIdx = nextCurBufferIdx;
}

// キーが押されているか調べる
// 戻り値:
//		0: 押されていない
//		1: 押されている
int checkHitKey(int key)
{
	return (int)keyStateBuffer[currentBufferIdx][key];
}

// キーが押された瞬間か調べる
// 戻り値:
//		0: 押された瞬間ではない
//		1: 押さた瞬間
int pushHitKey(int key)
{
	return (int)keyStateBufferTrigger[key];
}

// 全てのキーの押下状態を文字列で取得
// 戻り値:
//		全てのキーの状態を示す文字列
const char* getStrKeyState()
{
	char* orgBuffer = keyStateBuffer[currentBufferIdx];
	char* strBuffer = strKeyStateBuffer[0];
	for (int col = 0; col < KEY_STATE_BUFFER_LENGTH; col++)
	{
		strBuffer[col] = '0' + orgBuffer[col];
	}

	return strBuffer;
}

// 全てのキーの押下瞬間状態を文字列で取得
// 戻り値:
//		全てのキーの押下瞬間状態を示す文字列
const char* getStrKeyStateTrigger()
{
	char* orgBuffer = keyStateBufferTrigger;
	char* strBuffer = strKeyStateBuffer[1];
	for (int col = 0; col < KEY_STATE_BUFFER_LENGTH; col++)
	{
		strBuffer[col] = '0' + orgBuffer[col];
	}

	return strBuffer;
}

//	度をラジアンに変換する関数
//---------------------------------------------------------------------------------
float TO_RADIAN(float degree)
{
	return degree * 3.14159265f / 180.0f;
}
//---------------------------------------------------------------------------------
//	ラジアンを度に変換する関数
//---------------------------------------------------------------------------------
float TO_DEGREE(float radian)
{
	return radian * 180.0f / 3.14159265f;
}
//---------------------------------------------------------------------------------
//	長さ 1.0f の線を rot 分回転させたときに rot に沿っている分の長さを取得する関数
//---------------------------------------------------------------------------------
float GetLength_RotSotte(float rot)
{
	//	cos（コサイン）関数です
	return cosf(rot);
}
//---------------------------------------------------------------------------------
//	長さ 1.0f の線を rot 分回転させたときに rot の向かいにある分の長さを取得する関数
//---------------------------------------------------------------------------------
float GetLength_RotMukai(float rot)
{
	//	sin（サイン）関数です
	return sinf(rot);
}
//---------------------------------------------------------------------------------
//	長さ（向かい・沿って）でできる斜め線がどの向きなのかをラジアン角で返す関数
//---------------------------------------------------------------------------------
float GetRadian_LengthMukaiSotte(float mukai, float sotte)
{
	//	アークタンジェント関数です
	return atan2f(mukai, sotte);
}