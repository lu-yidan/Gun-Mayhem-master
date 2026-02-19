#include "GameScene.h"
#include "PlayerSetup.h"
#include "Layer/PlayerStateMenu.h"
#include "Map/MapTest.h"
#include "Map/MapSpace.h"
#include "Map/MapSunset.h"
#include "Map/MapSeele.h"
#include"Scene/AfterGame.h"

Scene* GameScene::CreateGame(int Level)
{
    auto scene = new GameScene();
    if (scene && scene->initGame(Level)) {
        scene->autorelease();
        return scene;
    }
    CC_SAFE_DELETE(scene);
    return NULL;
}

bool GameScene::initGame(int Level)
{
    initKeyboardListener();

    auto playerStateMenu = PlayerStateMenu::create();

    //���������������һЩģʽ
    switch (Level)
    {
    case(0):
        game = MapTest::createGame();
        break;
    case(1):
        game = MapSpace::createGame();
        break;
    case(2):
        game = MapSunset::createGame();
        break;
    case(3):
        game = MapSeele::createGame();
        break;
    default:
        // irismood (4) and highmoon (5) don't exist, fallback to default
        game = MapTest::createGame();
        break;
    }

    if (game == nullptr) {
        return false;
    }

    game->bindPlayerStateMenu(playerStateMenu);
    this->addChild(game);
    this->addChild(playerStateMenu);

    return true;
}

void GameScene::initKeyboardListener()
{
    EventListenerKeyboard* listenerkeyPad = EventListenerKeyboard::create();
    listenerkeyPad->onKeyReleased = CC_CALLBACK_2(GameScene::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listenerkeyPad, this);
}

void GameScene::onKeyReleased(EventKeyboard::KeyCode keycode, Event* event)
{
    if (keycode == EventKeyboard::KeyCode::KEY_ESCAPE) {
        EscapeEvent();
    }
}

void GameScene::EscapeEvent()
{
    game->Record();
    Director::getInstance()->replaceScene(Transition::create(0.5f, AfterGame::create()));
}
