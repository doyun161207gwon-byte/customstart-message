#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Label.hpp>
#include <string>

using namespace geode::prelude;

static geode::Label* dialogueLabel = nullptr;
static std::string dialogueText = "Good Luck!";
static size_t dialogueIndex = 0;
static bool dialogueShown = false;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (dialogueShown) return true;
        dialogueShown = true;
        this->scheduleOnce(
            schedule_selector(MyMenuLayer::showCustomBox),
            0.5f
        );
        return true;
    }

    void showCustomBox(float dt) {
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto panel = CCLayerColor::create(
            ccc4(0, 0, 0, 255), 650, 150
        );

        panel->setPosition({
            (winSize.width - 650) / 2,
            65
        });
        panel->setTag(9090);

        auto top = CCLayerColor::create(ccc4(255,255,255,255), 650, 4);
        top->setPosition({0,146});
        panel->addChild(top);

        auto bottom = CCLayerColor::create(ccc4(255,255,255,255), 650, 4);
        panel->addChild(bottom);

        auto left = CCLayerColor::create(ccc4(255,255,255,255), 4, 150);
        panel->addChild(left);

        auto right = CCLayerColor::create(ccc4(255,255,255,255), 4, 150);
        right->setPosition({646,0});
        panel->addChild(right);

        dialogueLabel = geode::Label::create("", "bigFont.fnt");
        if (dialogueLabel) {
            dialogueLabel->setAnchorPoint({0, 0.5f});
            dialogueLabel->setPosition({40, 95});
            panel->addChild(dialogueLabel);
        }

        auto buttonBg = CCLayerColor::create(ccc4(0, 0, 0, 255), 80, 36);

        auto buttonTop = CCLayerColor::create(ccc4(255,255,255,255), 80, 2);
        buttonTop->setPosition({0,34});
        buttonBg->addChild(buttonTop);

        auto buttonBottom = CCLayerColor::create(ccc4(255,255,255,255), 80, 2);
        buttonBg->addChild(buttonBottom);

        auto buttonLeft = CCLayerColor::create(ccc4(255,255,255,255), 2, 36);
        buttonBg->addChild(buttonLeft);

        auto buttonRight = CCLayerColor::create(ccc4(255,255,255,255), 2, 36);
        buttonRight->setPosition({78,0});
        buttonBg->addChild(buttonRight);

        auto okLabel = CCLabelTTF::create("OK", "Arial", 20);
        okLabel->setPosition({40,18});
        buttonBg->addChild(okLabel);

        auto okButton = CCMenuItemSprite::create(
            buttonBg,
            buttonBg,
            this,
            menu_selector(MyMenuLayer::closeCustomBox)
        );

        auto menu = CCMenu::create(okButton, nullptr);
        menu->setPosition({0, 0});
        okButton->setPosition({590, 30});
        panel->addChild(menu);

        this->addChild(panel, 999);

        dialogueIndex = 0;
        this->schedule(
            schedule_selector(MyMenuLayer::typeNextCharacter),
            0.06f
        );
    }

    void typeNextCharacter(float dt) {
        if (!dialogueLabel) {
            this->unschedule(
                schedule_selector(MyMenuLayer::typeNextCharacter)
            );
            return;
        }

        if (dialogueIndex < dialogueText.size()) {
            dialogueIndex++;
            dialogueLabel->setString(
                dialogueText.substr(0, dialogueIndex).c_str()
            );
        } else {
            this->unschedule(
                schedule_selector(MyMenuLayer::typeNextCharacter)
            );
        }
    }

    void closeCustomBox(CCObject*) {
        this->unschedule(
            schedule_selector(MyMenuLayer::typeNextCharacter)
        );
        dialogueLabel = nullptr;
        this->removeChildByTag(9090, true);
    }
};

