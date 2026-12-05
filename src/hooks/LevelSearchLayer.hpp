#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>

using namespace geode::prelude;

class $modify(RandomTabLevelSearchLayer, LevelSearchLayer) {
	bool init(int type);
};