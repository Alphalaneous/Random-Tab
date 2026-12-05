#pragma once

#include <Geode/Geode.hpp>
#include "AutoTaskHolder.hpp"

using namespace geode::prelude;

namespace random_tab::utils {

CCArray* levelsFromData(ZStringView data);
AutoTaskHolder<web::WebResponse> searchFor(const std::vector<int>& ids, SearchType type, CCNode* owner, geode::Function<void(geode::Result<CCArray*> levels)> onLoad);

}