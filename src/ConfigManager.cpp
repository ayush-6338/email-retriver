#include "ConfigManager.h"

#include <cstdlib>
#include <fstream>

namespace {

std::string trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";

    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

} // namespace

bool ConfigManager::load() {
    values_.clear();
    return loadFile("config/.env") || loadFile("../config/.env");
}

std::string ConfigManager::get(const std::string& key) const {
    const auto value = values_.find(key);
    if (value != values_.end()) return value->second;

    const char* environmentValue = std::getenv(key.c_str());
    return environmentValue ? environmentValue : "";
}

bool ConfigManager::loadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        const auto comment = line.find('#');
        if (comment != std::string::npos) line.resize(comment);

        auto separator = line.find('=');
        if (separator == std::string::npos) separator = line.find(':');
        if (separator == std::string::npos) continue;

        const std::string key = trim(line.substr(0, separator));
        std::string value = trim(line.substr(separator + 1));
        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }
        if (!key.empty()) values_[key] = value;
    }

    return true;
}
