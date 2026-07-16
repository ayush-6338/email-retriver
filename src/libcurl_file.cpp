#include "EmailFetcher.h"
#include "ConfigManager.h"

#include <curl/curl.h>

#include <iostream>
#include <string>

namespace {

size_t writeResponse(char* data, size_t size, size_t count, void*) {
    std::cout.write(data, static_cast<std::streamsize>(size * count));
    return size * count;
}

} // namespace

bool fetchUnreadEmails() {
    ConfigManager config;
    if (!config.load()) {
        std::cerr << "Could not load config/.env.\n";
        return false;
    }

    const std::string email = config.get("Email");
    const std::string password = config.get("App_password");
    const std::string server = config.get("Server");
    const std::string port = config.get("port");

    if (email.empty() || password.empty() || server.empty()) {
        std::cerr << "Missing Email, App_password, or Server in config/.env.\n";
        return false;
    }

    const std::string url = "imaps://" + server + ":" +
                            (port.empty() ? "993" : port) + "/INBOX";

    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        std::cerr << "Unable to initialize libcurl.\n";
        return false;
    }

    CURL* curl = curl_easy_init();
    if (!curl) {
        curl_global_cleanup();
        std::cerr << "Unable to create a libcurl session.\n";
        return false;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERNAME, email.c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, password.c_str());
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "SEARCH UNSEEN");
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeResponse);

    const CURLcode result = curl_easy_perform(curl);
    if (result != CURLE_OK) {
        std::cerr << "IMAPS request failed: " << curl_easy_strerror(result) << '\n';
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return result == CURLE_OK;
}
