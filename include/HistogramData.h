// HistogramData.h

#ifndef HISTOGRAMDATA_H
#define HISTOGRAMDATA_H

struct HistogramData {
    double exposureLog; // Log10(Exposure in microseconds)
    std::vector<int> histogram; // Pixel counts for brightness 0-255
};

#endif // HISTOGRAMDATA_H