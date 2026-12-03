#pragma once

#include <Geode/binding/GJLevelList.hpp>
#include <Geode/loader/Mod.hpp>

class Helper {
public:
    static Helper* get();

    GJLevelList* m_list = nullptr;
    int m_page = 0;
    int m_downloadLock = 0;
};

template <geode::utils::string::ConstexprString S>
geode::Mod* getLoadedMod() {
    static geode::Mod* mod = geode::Loader::get()->getInstalledMod(S.data());
    return mod && mod->isLoaded() ? mod : nullptr;
}

/// Gets the value of a setting once and caches it, and listens for updates.
/// Good for if you need to check settings a lot repeatedly.
/// @tparam S The id of the setting.
/// @tparam M The id of the mod with the setting.
/// @tparam T The type of the setting.
/// @param defaultVal The value if the mod isn't loaded.
template <geode::utils::string::ConstexprString M, geode::utils::string::ConstexprString S, typename T>
T const& getLoadedSettingFast(T defaultVal) {
    static T fallback = std::move(defaultVal);
    static geode::Mod* mod = geode::Loader::get()->getLoadedMod(M.data());
    if (!mod || !mod->isLoaded()) return fallback;
    static T value = (
        geode::listenForSettingChanges<T>(S.data(), [](T val) {
            value = std::move(val);
        }, mod),
        mod->getSettingValue<T>(S.data())
    );
    return value;
}