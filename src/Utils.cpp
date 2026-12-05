#include <Geode/Geode.hpp>
#include "Utils.hpp"

using namespace geode::prelude;

namespace random_tab::utils {

CCArray* levelsFromData(ZStringView data) {
    auto glm = GameLevelManager::get();

    auto sections = geode::utils::string::split(data, "#");
    if (sections.size() > 4) {
        auto& levels = sections[0];
        auto& users = sections[1];
        auto& songs = sections[2];
        auto& pageInfo = sections[3];
        
        if (!songs.empty()) {
            MusicDownloadManager::sharedState()->createSongsInfo(songs, "");
        }
        glm->storeUserNames(users);

        auto result = glm->createAndGetLevels(levels);
        glm->saveFetchedLevels(result);
        
        return result;
    }

    return nullptr;
}

AutoTaskHolder<web::WebResponse> searchFor(const std::vector<int>& ids, SearchType type, CCNode* owner, geode::Function<void(geode::Result<CCArray*> levels)> onLoad) {
    auto req = web::WebRequest();

    StringBuffer<> idStr{};
    bool addSeparator = false;

    for (auto id : ids) {
        if (addSeparator) idStr.append(",");
        idStr.append("{}", id);
        addSeparator = true;
    }

    req.bodyString(fmt::format("str={}&type={}&secret=Wmfd2893gb7", idStr.str(), static_cast<int>(type)));
    req.userAgent("");
    req.header("Content-Type", "application/x-www-form-urlencoded");

    auto taskHolder = AutoTaskHolder<web::WebResponse>{owner};
    auto& holder = taskHolder.getHolder().unwrap();

    holder.spawn(
        req.post("http://www.boomlings.com/database/getGJLevels21.php"),
        [onLoad = std::move(onLoad), taskHolder] (web::WebResponse value) mutable {
            if (!value.ok()) {
                onLoad(geode::Err<std::string>("Value is not ok"));
                taskHolder.end();
                return;
            }

            auto strRes = value.string();
            if (!strRes) {
                onLoad(geode::Err<std::string>("Value not a string"));
                taskHolder.end();
                return;
            }

            auto levelsFromData = random_tab::utils::levelsFromData(strRes.unwrap());
            if (!levelsFromData) {
                onLoad(geode::Err<std::string>("Couldn't parse levels"));
                taskHolder.end();
                return;
            }

            onLoad(geode::Ok(levelsFromData));
            taskHolder.end();
        }
    );

    return taskHolder;
}

}