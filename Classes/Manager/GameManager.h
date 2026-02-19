/****************************************************************************
* 
* 
****************************************************************************/

#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "cocos2d.h"
USING_NS_CC;

// 设为 0 可临时隐藏 hat/face
#define SHOW_HAT  0
#define SHOW_FACE 0

class GameManager
{
public:
	static GameManager* getInstance();

	// Head 位置微调偏移量，修改此值可调整 head 的显示位置
	static Vec2 HeadPositionOffset;
	// Body 位置微调偏移量，修改此值可调整身体的整体位置
	static Vec2 BodyPositionOffset;
	// Hand 位置微调偏移量
	static Vec2 HandPositionOffset;
	// Feet 位置微调偏移量
	static Vec2 FeetPositionOffset;

	static float Random(int min, int max);

	static std::map<std::string, EventKeyboard::KeyCode> getKeyMap(int name);

	static GameManager* _instance;

	static std::map<std::string, EventKeyboard::KeyCode> map1;
	static std::map<std::string, EventKeyboard::KeyCode> map2;

	static std::map<std::string, const char*> Bodys;
	static std::map<std::string, const char*> Faces;
	static std::map<std::string, const char*> Heads;
	static std::map<std::string, const char*> Hands;
	static std::map<std::string, const char*> Feet;

	static std::map<std::string, const char*> Hats;
	static std::map<std::string, const char*> Costumes;
	
	static int BackChoise;
	static std::vector<std::string> BackChoises;

};

#endif

