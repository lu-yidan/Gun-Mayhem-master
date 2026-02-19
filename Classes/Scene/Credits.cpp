#include"Scene/Credits.h"
#include"Scene/StartScene.h"

Scene* Credits::createScene()
{
	return Credits::create();
}
bool Credits::init()
{
	if (!Scene::init())
	{
		return false;
	}
	auto visibleSize = Director::getInstance()->getVisibleSize();
	Vec2 origin = Director::getInstance()->getVisibleOrigin();
	//��������
	auto background = Sprite::create("staff/background.png");
	if (background == nullptr) {
		// Fallback: try alternative filename or create a colored background
		background = Sprite::create("grey_background.png");
		if (background == nullptr) {
			// Last resort: create a solid color sprite
			background = Sprite::create();
			background->setTextureRect(Rect(0, 0, visibleSize.width, visibleSize.height));
			background->setColor(Color3B(50, 50, 50));
		}
	}
	if (background != nullptr) {
		background->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
		background->setPosition(origin.x, origin.y);
		auto contentSize = background->getContentSize();
		if (contentSize.width > 0 && contentSize.height > 0) {
			background->setScale(visibleSize.width / contentSize.width, visibleSize.height / contentSize.height);
		}
		this->addChild(background);
	}

	//back��ť
	auto BackToMenuButton = ui::Button::create("staff/back.png", "staff/backon.png");
	if (BackToMenuButton == nullptr) {
		BackToMenuButton = ui::Button::create("staff/back.png", "staff/back.png");
	}
	if (BackToMenuButton != nullptr) {
		BackToMenuButton->setScale(1.0f);
		BackToMenuButton->addTouchEventListener(CC_CALLBACK_2(Credits::buttonCallBack, this));
		BackToMenuButton->setPosition(Vec2(origin.x + visibleSize.width * 2222 / 2560, origin.y + 1440 - 1292));
		this->addChild(BackToMenuButton);
	}

	return true;
}

void Credits::buttonCallBack(Ref* ref, cocos2d::ui::Widget::TouchEventType type)
{
	switch (type) {
	case Widget::TouchEventType::ENDED:
		Director::getInstance()->replaceScene(Transition::create(0.5f, StartScene::create()));
		break;
	default:
		break;
	}


}