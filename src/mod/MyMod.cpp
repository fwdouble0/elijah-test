#include "mod/MyMod.h"

#include <filesystem>

#include <pl/Mod.hpp>

namespace elijah {

ElijahNativeCore &ElijahNativeCore::instance() {
    static ElijahNativeCore instance;
    return instance;
}

ElijahNativeCore::ElijahNativeCore()
    : mSelf(*ll::mod::NativeMod::current()) {}

bool ElijahNativeCore::load() {
    auto &self = getSelf();
    self.getLogger().debug("Loading...");

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error(
            "Failed to create data directory {}: {}",
            self.getDataDir().string(),
            ec.message()
        );
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error(
            "Failed to create config directory {}: {}",
            self.getConfigDir().string(),
            ec.message()
        );
        return false;
    }

    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load typed config");
        return false;
    }

    mConfig = mConfigFile->value();

    self.getLogger().info(
        "ELIJAH Native Core loaded from {}",
        self.getModDir().string()
    );

    return true;
}

bool ElijahNativeCore::enable() {
    auto &self = getSelf();
    self.getLogger().debug("Enabling...");

    if (!mConfig.enabled) {
        self.getLogger().info(
            "ELIJAH Native Core is disabled by config"
        );
        return true;
    }

    self.getLogger().info("Config message: {}", mConfig.message);
    return true;
}

bool ElijahNativeCore::disable() {
    getSelf().getLogger().debug("Disabling...");
    return true;
}

bool ElijahNativeCore::unload() {
    getSelf().getLogger().debug("Unloading...");
    mConfigFile.reset();
    return true;
}

} // namespace elijah
