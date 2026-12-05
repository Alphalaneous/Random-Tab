#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace random_tab::utils {

// So I don't have to manually hold onto them, but can still access if needed
template <class T>
class AutoTaskHolder {
public:
    AutoTaskHolder() = default;

    AutoTaskHolder(CCNode* owner) {
        m_owner = owner;

        m_id = geode::utils::random::generateUUID();

        owner->setUserObject(fmt::format("{}"_spr, m_id), ObjWrapper<async::TaskHolder<T>>::create(async::TaskHolder<T>{}));
        owner->setUserObject(fmt::format("{}-ref"_spr, m_id), CCInteger::create(1));
    }

    ~AutoTaskHolder() {
        auto owner = m_owner.lock();
        if (!owner) return;

        auto refObj = static_cast<CCInteger*>(owner->getUserObject(fmt::format("{}-ref"_spr, m_id)));
        if (!refObj) return;

        refObj->setValue(refObj->getValue() - 1);

        if (refObj->getValue() == 0) {
            end();
        }
    }

    AutoTaskHolder(const AutoTaskHolder& other) {
        m_owner = other.m_owner;
        m_id = other.m_id;

        auto owner = m_owner.lock();
        if (!owner) return;

        auto refObj = static_cast<CCInteger*>(owner->getUserObject(fmt::format("{}-ref"_spr, m_id)));
        if (!refObj) return;

        refObj->setValue(refObj->getValue() + 1);
    }

    geode::Result<async::TaskHolder<T>&> getHolder() {
        auto owner = m_owner.lock();
        if (!owner) return geode::Err("Owner is dead!");

        return geode::Ok(static_cast<ObjWrapper<async::TaskHolder<T>>*>(owner->getUserObject(fmt::format("{}"_spr, m_id)))->getValue());
    }

    void end() {
        auto owner = m_owner.lock();
        if (!owner) return;

        owner->setUserObject(fmt::format("{}"_spr, m_id), nullptr);
        owner->setUserObject(fmt::format("{}-ref"_spr, m_id), nullptr);
    }

protected:
    std::string m_id;
    WeakRef<CCNode> m_owner;
};

}