#include "OrganBase.h"
#include "platform/CCFileUtils.h"
#include <algorithm>
#include <cctype>

bool OrganBase::initWithName(const char* name)
{
    if (!Sprite::init()) {
        return false;
    }
    this->name = name;
    
    // 尝试从 body_gameart 目录加载 PNG 文件
    std::string fileName = name;
    std::string bodyGameartFile;
    
    // 根据文件名判断类型，映射到 body_gameart 目录下的通用文件名
    // 将文件名转换为小写以便比较
    std::string lowerFileName = fileName;
    std::transform(lowerFileName.begin(), lowerFileName.end(), lowerFileName.begin(), ::tolower);
    
    if (lowerFileName.find("body") != std::string::npos) {
        bodyGameartFile = "body.png";
    }
    else if (lowerFileName.find("head") != std::string::npos) {
        bodyGameartFile = "head.png";
    }
    else if (lowerFileName.find("hand") != std::string::npos) {
        bodyGameartFile = "hand.png";
    }
    else if (lowerFileName.find("feet") != std::string::npos || lowerFileName.find("foot") != std::string::npos) {
        bodyGameartFile = "feet.png";
    }
    else if (lowerFileName == "normal.png" || lowerFileName == "cross.png" || 
             lowerFileName == "smile.png" || lowerFileName == "dot.png" || 
             lowerFileName == "glass.png" || lowerFileName.find("face") != std::string::npos) {
        bodyGameartFile = "face.png";
    }
    
    // 如果找到了对应的 body_gameart 文件，尝试直接加载
    if (!bodyGameartFile.empty()) {
        organ = Sprite::create(bodyGameartFile);
        if (organ != nullptr) {
            // 根据部位类型设置目标尺寸（从 plist 文件中获取的标准尺寸）
            Size targetSize;
            if (lowerFileName.find("body") != std::string::npos) {
                // targetSize = Size(97, 149);  // body 的标准尺寸
                targetSize = Size(55.5, 58.5);  // body 的标准尺寸
            }
            else if (lowerFileName.find("head") != std::string::npos) {
                // targetSize = Size(84, 82);   // head 的标准尺寸
                targetSize = Size(120, 120);   // head 的标准尺寸
            }
            else if (lowerFileName.find("hand") != std::string::npos) {
                targetSize = Size(28, 28);   // hand 的标准尺寸
            }
            else if (lowerFileName.find("feet") != std::string::npos || lowerFileName.find("foot") != std::string::npos) {
                // targetSize = Size(54, 33);   // feet 的标准尺寸
                targetSize = Size(22.5, 17);   // feet 的标准尺寸
            }
            else if (lowerFileName == "normal.png") {
                targetSize = Size(58, 25);   // normal face 的标准尺寸
            }
            else if (lowerFileName == "cross.png") {
                targetSize = Size(38, 45);   // cross face 的标准尺寸
            }
            else if (lowerFileName == "smile.png") {
                targetSize = Size(42, 59);   // smile face 的标准尺寸
            }
            else if (lowerFileName == "dot.png" || lowerFileName == "glass.png") {
                // 对于其他 face 类型，使用一个合理的默认尺寸
                targetSize = Size(50, 50);
            }
            
            // 如果设置了目标尺寸，计算并应用缩放
            if (targetSize.width > 0 && targetSize.height > 0) {
                Size actualSize = organ->getContentSize();
                if (actualSize.width > 0 && actualSize.height > 0) {
                    float scaleX = targetSize.width / actualSize.width;
                    float scaleY = targetSize.height / actualSize.height;
                    organ->setScale(scaleX, scaleY);
                }
            }
            
            this->addChild(organ, 0);
            return true;
        }
    }
    
    // 如果 body_gameart 加载失败，回退到原来的方式（从 SpriteFrameCache 加载）
    organ = Sprite::createWithSpriteFrameName(name);
    if (organ != nullptr) {
        this->addChild(organ, 0);
        return true;
    }
    
    return false;
}


void OrganBase::setFlippedX(bool flippedX)
{
    organ->setFlippedX(flippedX);
    if (_flippedX != flippedX)
    {
        _flippedX = flippedX;
        this->setPositionX(-this->getPositionX());
        flipX();
    }
}

void OrganBase::MoveDelay(bool up, bool floor)
{
    Sequence* seq;
    int tag;
    if (!floor) {
        if (up) {
            auto moveback = MoveTo::create(0, Vec2(0, 0));
            auto move = MoveBy::create(0.1, Vec2(0, -15));
            seq = Sequence::create(moveback, move, nullptr);
            tag = 1;
        }
        else {
            auto move1 = MoveTo::create(0.1, Vec2(0, 0));
            auto move2 = MoveBy::create(0.06, Vec2(0, 10));
            seq = Sequence::create(move1, move2, nullptr);
            tag = 2;
        }
    }
    else {
        auto moveback = MoveTo::create(0.00, Vec2(0, 0));
        seq = Sequence::create(moveback, nullptr);
        tag = 3;
    }
    organ->stopActionByTag(lastDelayTag);
    seq->setTag(tag);
    organ->runAction(seq);
    organ->setTag(tag);

    lastDelayTag = tag;
}
