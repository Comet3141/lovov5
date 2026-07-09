/******************************************************************************
 * DistanceMeter.cpp (for SPIKE)
 * 左右のモーターエンコーダから回転数および移動距離を計算・管理するクラス
 *****************************************************************************/

#include "DistanceMeter.h"
#include <cmath>

const float DistanceMeter::WHEEL_RADIUS = 28.0f;

DistanceMeter::DistanceMeter(spikeapi::Motor& leftWheel, spikeapi::Motor& rightWheel)
    : mLeftWheel(leftWheel),
      mRightWheel(rightWheel),
      mPrevLeftCount(0),
      mPrevRightCount(0),
      mLeftDistance(0.0f),
      mRightDistance(0.0f) {
}

void DistanceMeter::init() {
    mPrevLeftCount = mLeftWheel.getCount();
    mPrevRightCount = mRightWheel.getCount();
    mLeftDistance = 0.0f;
    mRightDistance = 0.0f;
}

void DistanceMeter::update() {
    int currentLeftCount = mLeftWheel.getCount();
    int currentRightCount = mRightWheel.getCount();

    int deltaLeft = currentLeftCount - mPrevLeftCount;
    int deltaRight = currentRightCount - mPrevRightCount;

    mPrevLeftCount = currentLeftCount;
    mPrevRightCount = currentRightCount;

    float degreeToMm = (2.0f * M_PI * WHEEL_RADIUS) / 360.0f;

    mLeftDistance += static_cast<float>(deltaLeft) * degreeToMm;
    mRightDistance += static_cast<float>(deltaRight) * degreeToMm;
}

int DistanceMeter::getLeftCount() const {
    return mPrevLeftCount;
}

int DistanceMeter::getRightCount() const {
    return mPrevRightCount;
}

float DistanceMeter::getLeftDistance() const {
    return mLeftDistance;
}

float DistanceMeter::getRightDistance() const {
    return mRightDistance;
}

float DistanceMeter::getAverageDistance() const {
    return (mLeftDistance + mRightDistance) / 2.0f;
}
