#include "LevelBrowserLayer.hpp"
#include "../RandomBrowserLayer.hpp"

void RandomLevelBrowserLayer::loadPage(GJSearchObject* object) {
    auto randomBrowser = typeinfo_cast<random_tab::RandomBrowserLayer*>(this);
    if (randomBrowser) {
        setSearchObject(object);
        randomBrowser->loadPage_();
        return;
    }
    LevelBrowserLayer::loadPage(object);
}

std::string RandomLevelBrowserLayer::getSearchTitle() {
    auto randomBrowser = typeinfo_cast<random_tab::RandomBrowserLayer*>(this);
    if (randomBrowser) {
        return "Random Levels";
    };
    return LevelBrowserLayer::getSearchTitle();
}