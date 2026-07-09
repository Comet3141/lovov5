/******************************************************************************
 * LineMonitor.h (for SPIKE)
 * 反射光による黒/白判定 + 色判定（チェックポイント検知用）
 *****************************************************************************/
#ifndef ETTR_UNIT_LINEMONITOR_H_
#define ETTR_UNIT_LINEMONITOR_H_

#include "ColorSensor.h"

class LineMonitor {
public:
    // ※実際のColorSensor::EColor名に要確認・要合わせ
    enum Color {
        COLOR_BLACK,
        COLOR_WHITE,
        COLOR_BLUE,
        COLOR_RED,
        COLOR_YELLOW,
        COLOR_GREEN,
        COLOR_NONE
    };

    explicit LineMonitor(const spikeapi::ColorSensor& colorSensor);

    int calDiffReflection() const;
    void setThreshold(int8_t threshold);

    bool isColorDetected(Color targetColor) const;

private:
    static const int8_t INITIAL_THRESHOLD_BLACK;
    static const int8_t INITIAL_THRESHOLD_WHITE;

    const spikeapi::ColorSensor& mColorSensor;
    int8_t mThreshold;

    Color convertColor(int rawColor) const;
};

#endif  // ETTR_UNIT_LINEMONITOR_H_
