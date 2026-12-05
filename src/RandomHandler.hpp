#pragma once

#include <Geode/Geode.hpp>
#include "Constants.hpp"

using namespace geode::prelude;

namespace random_tab {

class RandomHandler {
public:
    RandomHandler();

    static RandomHandler* get();
    static Version versionForId(int id);

    void parseRatedLevels();

    void loadFilters();
    void saveFilters();
    void resetFilters();

    void setRatedOnly(bool ratedOnly);
    bool isRatedOnly();

    int getRandomFromFilters(Version versionOverride);
    std::vector<int> getRandomIDsList(int amount);

    std::unordered_set<Version>& getFilteredVersions();
    std::unordered_set<Difficulty>& getFilteredDifficulties();

protected:

    bool m_ratedOnly = false;
    std::unordered_set<Version> m_filteredVersions;
    std::unordered_set<Difficulty> m_filteredDifficulties;

    std::unordered_map<Version, std::unordered_map<Difficulty, std::vector<int>>> m_ratedLevels;
};

}
