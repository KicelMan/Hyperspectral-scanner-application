#ifndef CHANNELCONFIG_H
#define CHANNELCONFIG_H

#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include "nlohmann/json.hpp" // Подключаем nlohmann/json

struct Channel {
    int channel_number;
    double wavelength;
    int exposure_us;
};

class ChannelConfig {
public:
    ChannelConfig() = default;
    bool loadFromFile(const std::string& filePath);
    std::vector<Channel> getChannelsSortedByWavelength() const;
    int getNumberOfChannels() const;

private:
    std::vector<Channel> channels;
};

#endif // CHANNELCONFIG_H
