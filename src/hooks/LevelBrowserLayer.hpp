#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>

using namespace geode::prelude;

class $modify(RandomLevelBrowserLayer, LevelBrowserLayer) {
    void loadPage(GJSearchObject* object);
    std::string getSearchTitle();
};