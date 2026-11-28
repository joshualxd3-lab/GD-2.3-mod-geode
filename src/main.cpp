#include <Geode/Geode.hpp>
#include <Geode/ui/Notification.hpp>
#include <asp/fs/std.hpp>

#include <filesystem>
#include <system_error>

using namespace geode::prelude;
namespace fs = std::filesystem;

namespace {
    void showStatus(std::string const& message, bool success) {
        Notification::create(
            fmt::format("Neon Orbit: {}", message),
            success ? NotificationIcon::Success : NotificationIcon::Error,
            5.f
        )->show();
    }

    bool installIcons(std::size_t& copied, std::string& error) {
        auto* moreIcons = Loader::get()->getInstalledMod("hiimjustin000.more_icons");
        if (!moreIcons || !moreIcons->isLoaded()) {
            error = "More Icons is not installed or enabled";
            return false;
        }

        // Bundled directory: resources/icons/icon/<icon-name>/...
        auto sourceResult = (Mod::get()->getResourcesDir() / "icons" / "icon").toStdPath();
        if (!sourceResult) {
            error = "Could not convert the bundled icon path";
            return false;
        }

        auto destinationResult = (moreIcons->getConfigDir() / "icon").toStdPath();
        if (!destinationResult) {
            error = "Could not convert the More Icons config path";
            return false;
        }

        const fs::path source = sourceResult.unwrap();
        const fs::path destination = destinationResult.unwrap();
        std::error_code ec;

        if (!fs::exists(source, ec) || ec) {
            error = "Bundled icon files were not found";
            return false;
        }

        fs::create_directories(destination, ec);
        if (ec) {
            error = "Could not create the More Icons folder: " + ec.message();
            return false;
        }

        fs::recursive_directory_iterator it(
            source,
            fs::directory_options::skip_permission_denied,
            ec
        );
        const fs::recursive_directory_iterator end;
        if (ec) {
            error = "Could not read bundled icons: " + ec.message();
            return false;
        }

        for (; it != end; it.increment(ec)) {
            if (ec) {
                log::warn("Neon Orbit: folder scan warning: {}", ec.message());
                ec.clear();
                continue;
            }

            auto const current = it->path();
            auto const relative = current.lexically_relative(source);
            auto const target = destination / relative;

            if (it->is_directory(ec)) {
                fs::create_directories(target, ec);
            }
            else if (it->is_regular_file(ec)) {
                fs::create_directories(target.parent_path(), ec);
                if (!ec) {
                    fs::copy_file(current, target, fs::copy_options::overwrite_existing, ec);
                    if (!ec) ++copied;
                }
            }

            if (ec) {
                log::warn("Neon Orbit: skipped {}: {}", current.filename().string(), ec.message());
                ec.clear();
            }
        }

        if (copied == 0) {
            error = "No icon images were copied";
            return false;
        }
        return true;
    }
}

$on_mod(Loaded) {
    std::size_t copied = 0;
    std::string error;
    if (installIcons(copied, error)) {
        log::info("Neon Orbit installed {} icon image files", copied);
        showStatus(fmt::format("{} icon files installed. Restart the game!", copied), true);
    }
    else {
        log::warn("Neon Orbit was not installed: {}", error);
        showStatus(error, false);
    }
}
