#include "Player2.h"
#include "Skill/SpeedUp.h"
#include "platform/CCFileUtils.h"

Player2* Player2::createWithTag(int name, MapBase* map)
{
    auto player = new Player2();
    if (player && player->initWithTag(name, map)) {
        player->autorelease();
        return player;
    }
    CC_SAFE_DELETE(player);
    return nullptr;
}

bool Player2::initWithTag(int name, MapBase* map)
{
    if (!PlayerBase::initWithTag(name, map)) {
        return false;
    }

    status->acceleration = 1500*1.5;
    status->gravitation = -2757;
    status->resistance = 800;

    status->x_maxSpeed = 448*1.5;
    status->y_maxSpeed = 1275;
    status->recoil_speed = 100;

    return true;
}

void Player2::initBody()
{
    auto manager = UserManager::getInstance();

    std::string player_name;
    std::string face_name;
    std::string hat_name;

    player_name = manager->player_skin[this->getTag()];
    face_name = manager->player_face[this->getTag()];
    hat_name = manager->player_hat[this->getTag()];

    // 选择贴图根目录：player1 用 body_trump，player2 用 body_xi
    auto fileUtils = FileUtils::getInstance();
    auto oldSearchPaths = fileUtils->getSearchPaths();
    auto newSearchPaths = oldSearchPaths;
    if (this->getTag() == 1)
    {
        newSearchPaths.insert(newSearchPaths.begin(), "body_trump");
    }
    else if (this->getTag() == 2)
    {
        newSearchPaths.insert(newSearchPaths.begin(), "body_xi");
    }
    fileUtils->setSearchPaths(newSearchPaths);

    //ͷ�������ñ��
    body = Body::CreateWithName(GameManager::Bodys[player_name]);
    organs.push_back(body);
    head = Head::CreateWithName(GameManager::Heads[player_name]);
    organs.push_back(head);

#if SHOW_HAT
    hat = Hat::CreateWithName(GameManager::Hats[hat_name]);
    organs.push_back(hat);
#else
    hat = nullptr;
#endif

    //��֫����
#if SHOW_FACE
    face = Face::CreateWithName(GameManager::Faces[face_name]);
    organs.push_back(face);
#else
    face = nullptr;
#endif
    hand1 = Hand::CreateWithName(GameManager::Hands[player_name]);
    organs.push_back(hand1);
    hand2 = Hand::CreateWithName(GameManager::Hands[player_name]);
    organs.push_back(hand2);
    feet1 = Foot::CreateWithName(GameManager::Feet[player_name]);
    organs.push_back(feet1);
    feet2 = Foot::CreateWithName(GameManager::Feet[player_name]);
    organs.push_back(feet2);

    // 在搜索路径还原之前创建 gun，这样 gun 可以从对应目录加载
    // initGun 是初始武器的模板，gun 是当前使用的武器（初始时是 initGun 的克隆）
    initGun = Gun_Glock::create();
    gun = initGun->clone();

    head->setPosition(Vec2(65 / 2.2 - 8, 130 / 2.2 - 2) + GameManager::HeadPositionOffset);
    this->addChild(head, 1);

    hand1->initPosition = Vec2(-31 / 2.2, -55 / 2.2) + GameManager::HandPositionOffset;
    hand1->setPosition(hand1->initPosition);
    this->addChild(hand1, 4);

#if SHOW_HAT
    hat->setPosition(Vec2(0, 0));
    head->addChild(hat, 3);
#endif

#if SHOW_FACE
    face->setPosition(Vec2(0, 0));
    head->addChild(face, 2);
#endif

    hand2->initPosition = Vec2(109 / 2.2, -29 / 2.2) + GameManager::HandPositionOffset;
    hand2->setPosition(hand2->initPosition);
    this->addChild(hand2, -1);

    feet1->setPosition(Vec2(-67 / 2.2, -199 / 2.2) + GameManager::FeetPositionOffset);
    this->addChild(feet1, 3);

    feet2->setPosition(Vec2(33 / 2.2, -169 / 2.2) + GameManager::FeetPositionOffset);
    this->addChild(feet2, -1);

    body->setPosition(Vec2(0, 0) + GameManager::BodyPositionOffset);
    this->addChild(body, 0);

    // 还原搜索路径，避免影响其他资源加载（在 gun 创建之后还原）
    fileUtils->setSearchPaths(oldSearchPaths);

    hand1->GetGun(gun,true);
    hand2->GetGun(gun, false);
    gun->player = this;

    playerName = Label::createWithTTF(manager->player_name[getTag()], "fonts/gill-sans-mt-condensed/Gill Sans MT Condensed Bold.ttf", 36);
    if (playerName == nullptr) {
        // Fallback to arial if the font file is not found
        playerName = Label::createWithTTF(manager->player_name[getTag()], "fonts/arial.ttf", 36);
    }
    if (playerName != nullptr) {
        playerName->setAnchorPoint(Vec2(0.5, 0.5));
        playerName->setPosition(0, 140);
        this->addChild(playerName, 1);
    }

    PlayerBase::initBody();
}
