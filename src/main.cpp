#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

static GJGameLevel* getLocalLevel(GJGameLevel* original) { //locally saved for better progress access
    auto* manager = GameLevelManager::get();
    const auto levelID = original->m_levelID.value();
    GJGameLevel* localLevel = nullptr;

    if (original->m_dailyID.value() > 0)
        localLevel = manager->getSavedDailyLevel(levelID);
    else if (original->m_gauntletLevel)
        localLevel = manager->getSavedGauntletLevel(levelID);
    else
        localLevel = manager->getSavedLevel(levelID);

    return localLevel? localLevel: original;
}

class $modify(ModifiedLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);
        if (level->isPlatformer()) return;
        level = getLocalLevel(level);

        const auto percentageLabel = this->m_mainLayer->getChildByID("percentage-label");
        if (!percentageLabel) return;
        auto pracPercentLabel = geode::Label::create("bigFont.fnt");

        pracPercentLabel->setID("practice-percentage-label"_spr);
        pracPercentLabel->setScale(this->m_compactView? 0.3f: 0.45f);
        pracPercentLabel->setAnchorPoint({0.0f, 0.5f});
        pracPercentLabel->setVisible(level->m_normalPercent > 0 && level->m_normalPercent < 100 && level->m_practicePercent != 100);
        pracPercentLabel->setColor({67, 154, 255});
        pracPercentLabel->setOpacity(200);

        auto percent = fmt::to_string(level->m_practicePercent);
        percent.push_back('%');
        pracPercentLabel->setText(std::move(percent));

        pracPercentLabel->setPosition({
            percentageLabel->getPositionX() + (this->m_compactView? -3.0f: 7.0f) + (percentageLabel->getContentWidth() / 2),
            percentageLabel->getPositionY()
        });

        this->m_mainLayer->addChild(pracPercentLabel);
    }
};