#pragma once

#include <string>
#include <unordered_map>

class ConfigManager {
public:
    // Loads config/.env, then tries ../config/.env for executables run from build/.
    bool load();

    // Values in .env take precedence; environment variables are the fallback.
    std::string get(const std::string& key) const;

private:
    bool loadFile(const std::string& path);

    std::unordered_map<std::string, std::string> values_;
};
