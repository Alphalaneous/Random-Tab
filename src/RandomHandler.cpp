#include "RandomHandler.hpp"
#include "Constants.hpp"
#include <asp/iter.hpp>

namespace random_tab {

RandomHandler::RandomHandler() {
    parseRatedLevels();
    loadFilters();
}

RandomHandler* RandomHandler::get() {
    static RandomHandler handler;
    return &handler;
}

void RandomHandler::parseRatedLevels() {
    unsigned long fileSize = 0;
    unsigned char* buffer = CCFileUtils::get()->getFileData("LevelStats.dat", "rb", &fileSize);    

    if (!buffer || fileSize == 0) return;
    auto data = std::string(reinterpret_cast<char*>(buffer), fileSize);

    bool isID = true;
    int id = 0;

    for (auto s : asp::iter::split(data, ",")) {
        if (isID) {
            auto trimmed = geode::utils::string::trim(std::string(s), " \n\t");
            id = geode::utils::numFromString<int>(trimmed).unwrapOr(0);
        }
        else {
            auto trimmed = geode::utils::string::trim(std::string(s), " \n\t");
            int difficulty = geode::utils::numFromString<int>(trimmed).unwrapOr(0);
            int internalDifficulty = 0;

            static std::unordered_map<int, Difficulty> internalDifficultyMap = {
                {1, Difficulty::Auto}, {2, Difficulty::Easy}, {3, Difficulty::Normal}, {4, Difficulty::Hard}, {5, Difficulty::Hard}, 
                {6, Difficulty::Harder}, {7, Difficulty::Harder}, {8, Difficulty::Insane}, {9, Difficulty::Insane}, {10, Difficulty::Demon}
            };

            m_ratedLevels[RandomHandler::versionForId(id)][internalDifficultyMap[difficulty]].push_back(id);
        }

        isID = !isID;
    }
}

void RandomHandler::loadFilters() {
    m_ratedOnly = Mod::get()->getSavedValue<bool>("rated-filter");
    m_filteredVersions = Mod::get()->getSavedValue<std::unordered_set<Version>>("version-filter");
    m_filteredDifficulties = Mod::get()->getSavedValue<std::unordered_set<Difficulty>>("difficulty-filter");
}

void RandomHandler::saveFilters() {
    Mod::get()->setSavedValue("rated-filter", m_ratedOnly);
    Mod::get()->setSavedValue("version-filter", m_filteredVersions);
    Mod::get()->setSavedValue("difficulty-filter", m_filteredDifficulties);
}

void RandomHandler::resetFilters() {
    m_ratedOnly = false;
    m_filteredVersions.clear();
    m_filteredDifficulties.clear();
}

void RandomHandler::setRatedOnly(bool ratedOnly) {
    m_ratedOnly = ratedOnly;
}

bool RandomHandler::isRatedOnly() {
    return m_ratedOnly;
}

std::unordered_set<Version>& RandomHandler::getFilteredVersions() {
    return m_filteredVersions;
}

std::unordered_set<Difficulty>& RandomHandler::getFilteredDifficulties() {
    return m_filteredDifficulties;
}

Version RandomHandler::versionForId(int id) {
    for (const auto& [k, v] : VersionData) {
        if (id >= v.first && id <= v.second) {
            return k;
        }
    }
    return Version::None;
}

int RandomHandler::getRandomFromFilters(Version versionOverride) {
    if (isRatedOnly()) {
        std::vector<int> validLevels;

        auto insertLevels = [&] (Version version) {
            for (const auto& [difficulty, levels] : m_ratedLevels[version]) {
                if (!getFilteredDifficulties().empty() && !getFilteredDifficulties().contains(difficulty)) {
                    continue;
                }
                validLevels.insert(validLevels.end(), levels.begin(), levels.end());
            }
        };

        if (versionOverride != Version::None) {
            insertLevels(versionOverride);
        }
        else {
            for (const auto& [version, _] : m_ratedLevels) {
                if (!getFilteredVersions().empty() && !getFilteredVersions().contains(version)) {
                    continue;
                }
                insertLevels(version);
            }
        }

        if (validLevels.empty()) {
            return 0;
        }

        return validLevels[geode::utils::random::generate(0, validLevels.size() - 1)];
    }

    std::vector<std::pair<int, int>> ranges;

    if (versionOverride != Version::None) {
        ranges.push_back(VersionData.at(versionOverride));
    }
    else {
        for (Version version : getFilteredVersions()) {
            ranges.push_back(VersionData.at(version));
        }
    }

    if (getFilteredVersions().empty()) {
        return geode::utils::random::generate(128, MaxLevel);
    }

    int randomRange = getFilteredVersions().size() == 1 ? 0 : geode::utils::random::generate(0, ranges.size() - 1);
    auto& range = ranges[randomRange];
    return geode::utils::random::generate(range.first, range.second);
}

std::vector<int> RandomHandler::getRandomIDsList(int amount) {
    Version versionOverride = Version::None;

    if (getFilteredVersions().contains(Version::Random)) {
        versionOverride = static_cast<Version>(geode::utils::random::generate(0, VersionData.size() - 1));
    }

    std::vector<int> ids{};

    for (int n = 0; n < amount; n++) {
        ids.push_back(getRandomFromFilters(versionOverride));
    }

    return ids;
}

}