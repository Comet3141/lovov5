/******************************************************************************
 * DistanceMeter.h (for SPIKE)
 * 左右のモーターエンコーダから回転数および移動距離を計算・管理するクラス
 *****************************************************************************/

#ifndef ETTR_UNIT_DISTANCEMETER_H_
#define ETTR_UNIT_DISTANCEMETER_H_

#include "Motor.h"

class DistanceMeter {
public:
    DistanceMeter(spikeapi::Motor& leftWheel, spikeapi::Motor& rightWheel);

    void init();
    void update();

    int getLeftCount() const;
    int getRightCount() const;
    float getLeftDistance() const;
    float getRightDistance() const;
    float getAverageDistance() const;

private:
    spikeapi::Motor& mLeftWheel;
    spikeapi::Motor& mRightWheel;

    int mPrevLeftCount;
    int mPrevRightCount;

    float mLeftDistance;
    float mRightDistance;

    static const float WHEEL_RADIUS;
};

#endif  // ETTR_UNIT_DISTANCEMETER_H_
