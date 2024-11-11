#include "ChannelConfig.h"
#include <iostream>

// Для удобства использования
using json = nlohmann::json;

bool ChannelConfig::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open JSON config file: " << filePath << std::endl;
        return false;
    }

    json j;
    try {
        file >> j;
    } catch (json::parse_error& e) {
        std::cerr << "JSON parse error at byte " << e.byte << ": " << e.what() << std::endl;
        return false;
    }

    if (!j.contains("channels") || !j["channels"].is_array()) {
        std::cerr << "JSON does not contain 'channels' array." << std::endl;
        return false;
    }

    for (const auto& item : j["channels"]) {
        if (!item.contains("channel_number") || !item.contains("wavelength") || !item.contains("exposure_us")) {
            std::cerr << "Incomplete channel information found in JSON." << std::endl;
            continue;
        }

        Channel channel;
        channel.channel_number = item["channel_number"].get<int>();
        channel.wavelength = item["wavelength"].get<double>();
        channel.exposure_us = item["exposure_us"].get<int>();

        channels.emplace_back(channel);
    }

    std::cout << "Loaded " << channels.size() << " channels from config." << std::endl;
    return true;
}

std::vector<Channel> ChannelConfig::getChannelsSortedByWavelength() const {
    std::vector<Channel> sortedChannels = channels;
    std::sort(sortedChannels.begin(), sortedChannels.end(), [](const Channel& a, const Channel& b) {
        return a.wavelength < b.wavelength;
    });
    return sortedChannels;
}

int ChannelConfig::getNumberOfChannels() const {
    return static_cast<int>(channels.size());
}
