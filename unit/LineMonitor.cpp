/******************************************************************************
 * LineMonitor.cpp (for SPIKE)
 *****************************************************************************/
#include "LineMonitor.h"

const int8_t LineMonitor::INITIAL_THRESHOLD_BLACK = 0;
const int8_t LineMonitor::INITIAL_THRESHOLD_WHITE = 100;

LineMonitor::LineMonitor(const spikeapi::ColorSensor& colorSensor)
    : mColorSensor(colorSensor),
      mThreshold((INITIAL_THRESHOLD_BLACK + INITIAL_THRESHOLD_WHITE) / 2) {
}

int LineMonitor::calDiffReflection() const {
    int diff = mColorSensor.getReflection() - static_cast<int>(mThreshold);
    return diff;
}

void LineMonitor::setThreshold(int8_t threshold) {
    mThreshold = threshold;
}

bool LineMonitor::isColorDetected(Color targetColor) const {
    // ★TODO: 実際のAPI名に置き換え。ColorSensor.hを見て要修正。
    int raw = mColorSensor.getColor();  // 仮：整数enum想定
    Color detected = convertColor(raw);
    return detected == targetColor;
}

LineMonitor::Color LineMonitor::convertColor(int rawColor) const {
    // ★TODO: spikeapi::ColorSensor::EColorの実際の値に合わせてマッピングすること
    switch (rawColor) {
        case 0: return COLOR_BLACK;
        case 1: return COLOR_WHITE;
        case 2: return COLOR_BLUE;
        case 3: return COLOR_RED;
        case 4: return COLOR_YELLOW;
        case 5: return COLOR_GREEN;
        default: return COLOR_NONE;
    }
}
