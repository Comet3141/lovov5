/******************************************************************************
 * CheckpointDetector.cpp (for SPIKE)
 *****************************************************************************/
#include "CheckpointDetector.h"

const int CheckpointDetector::DEBOUNCE_THRESHOLD = 3;  // 要実機調整

CheckpointDetector::CheckpointDetector(const LineMonitor* lineMonitor)
    : mLineMonitor(lineMonitor),
      mWasBlue(false),
      mDebounceCount(0),
      mCycleIndex(0) {
}

CheckpointEvent CheckpointDetector::update() {
    // ※ isColorDetected()の第2引数は実際のColorSensor::EColor名に要合わせ
    bool isBlueNow = mLineMonitor->isColorDetected(LineMonitor::COLOR_BLUE);

    mDebounceCount = isBlueNow ? (mDebounceCount + 1) : 0;
    bool confirmed = (mDebounceCount >= DEBOUNCE_THRESHOLD);

    bool risingEdge = confirmed && !mWasBlue;
    mWasBlue = confirmed;

    if (!risingEdge) {
        return CP_NONE;
    }

    CheckpointEvent event;
    switch (mCycleIndex) {
        case 0:  event = CP_BEFORE_DELIVERY;    break;
        case 1:  event = CP_BEFORE_QR;          break;
        case 2:  event = CP_BEFORE_BOTTLE_AREA; break;
        default: event = CP_NONE;               break;
    }
    mCycleIndex = (mCycleIndex + 1) % 3;

    return event;
}
