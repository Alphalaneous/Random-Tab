#pragma once

namespace random_tab {

enum class Difficulty : int {
    Auto = 7,
    Easy = 1,
    Normal = 2,
    Hard = 3,
    Harder = 4,
    Insane = 5,
    Demon = 6
};

enum class Version : int {
    None = -1,
    v1p0 = 0,
    v1p1 = 1,
    v1p2 = 2,
    v1p3 = 3,
    v1p4 = 4,
    v1p5 = 5,
    v1p6 = 6,
    v1p7 = 7,
    v1p8 = 8,
    v1p9 = 9,
    v2p0 = 10,
    v2p1 = 11,
    v2p2 = 12,
    Random = -2
};

static constexpr unsigned int MaxLevel = 200000000;

//these aren't 100% accurate, feel free to pr accurate values
static const std::unordered_map<Version, std::pair<int, int>> VersionData = {
    {Version::v1p0,  {128,      3785     }},
    {Version::v1p1,  {3786,     13519    }},
    {Version::v1p2,  {13520,    66513    }},
    {Version::v1p3,  {66514,    122780   }},
    {Version::v1p4,  {122781,   184402   }},
    {Version::v1p5,  {184403,   422703   }},
    {Version::v1p6,  {422704,   835700   }},
    {Version::v1p7,  {835701,   1628620  }},
    {Version::v1p8,  {1628621,  2804784  }},
    {Version::v1p9,  {2804785,  11040708 }},
    {Version::v2p0, {11040709, 28360553 }},
    {Version::v2p1, {28360554, 97454811 }},
    {Version::v2p2, {97454812, MaxLevel}}
};

}

template <>
struct matjson::Serialize<random_tab::Difficulty> {
    static geode::Result<random_tab::Difficulty> fromJson(const matjson::Value& value) {
        if (value.isNumber()) {
            GEODE_UNWRAP_INTO(int raw, value.asInt());
            return geode::Ok(static_cast<random_tab::Difficulty>(raw));
        }
        return geode::Err("Expected integer for Difficulty enum");
    }

    static matjson::Value toJson(const random_tab::Difficulty& difficulty) {
        return matjson::Value(static_cast<int>(difficulty));
    }
};

template <>
struct matjson::Serialize<random_tab::Version> {
    static geode::Result<random_tab::Version> fromJson(const matjson::Value& value) {
        if (value.isNumber()) {
            GEODE_UNWRAP_INTO(int raw, value.asInt());
            return geode::Ok(static_cast<random_tab::Version>(raw));
        }
        return geode::Err("Expected integer for Version enum");
    }

    static matjson::Value toJson(const random_tab::Version& version) {
        return matjson::Value(static_cast<int>(version));
    }
};