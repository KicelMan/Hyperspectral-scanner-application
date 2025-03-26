#include "ChannelConfig.h"
#include <iostream>
#include <spdlog/spdlog.h>
#include <qdir.h>
// Для удобства использования
using json = nlohmann::json;

bool ChannelConfig::loadFromFile(const std::string& filePath) {


    QDir dir;
   
    if (!dir.exists(QString::fromStdString(filePath))) {
        if (!dir.mkpath(QString::fromStdString(filePath))) {
            spdlog::error("Failed to create a folder for saving images.");
            // QMessageBox::critical(this, "Error", "Failed to create a folder for saving images.");
            return false;
        }
    }



            channels={};
std::string cfgPath  = filePath + "/channel_config.json";

    std::ifstream file(cfgPath);
    if (!file.is_open()) {
        spdlog::error("Failed to open JSON config file: {}", cfgPath);
        return false;
    }

    json j;
    try {
        file >> j;
    } catch (json::parse_error& e) {
        spdlog::error("JSON parse error at byte {}: {}", e.byte, e.what());
        return false;
    }

    if (!j.contains("channels") || !j["channels"].is_array()) {
        spdlog::error("JSON does not contain 'channels' array.");
        return false;
    }

    for (const auto& item : j["channels"]) {
        if (!item.contains("channel_number") || !item.contains("wavelength") || !item.contains("exposure_us") || !item.contains("enable")) {
            spdlog::error("Incomplete channel information found in JSON.");
            continue;
        }

        Channel channel;
        channel.channel_number = item["channel_number"].get<int>();
        channel.wavelength = item["wavelength"].get<double>();
        channel.exposure_us = item["exposure_us"].get<int>();
        channel.enable = item["enable"].get<bool>();

        channels.emplace_back(channel);
    }

    spdlog::info("Loaded {} channels from config.", channels.size());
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


    bool ChannelConfig::loadChannelToFile(int channel_number_checkbox,bool enabled ,const std::string& filePath){
    std::ifstream file(filePath);
    if (!file.is_open()) {
        spdlog::error("Failed to open JSON config file: {}", filePath);
        return false;
    }

    json j;
    try {
        file >> j;
    } catch (json::parse_error& e) {
        spdlog::error("JSON parse error at byte {}: {}", e.byte, e.what());
        return false;
    }

    if (!j.contains("channels") || !j["channels"].is_array()) {
        spdlog::error("JSON does not contain 'channels' array.");
        return false;
    }

    for (auto& item : j["channels"]) {
        if (item["channel_number"].get<int>() == channel_number_checkbox) {
            item["enable"] = enabled;
            break;}
    }

    std::ofstream fileOut(filePath);
    fileOut << std::setw(4) << j << std::endl;

    spdlog::info("Updated enable value for channel {} in config.", channel_number_checkbox);
}


