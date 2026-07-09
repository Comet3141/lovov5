/******************************************************************************
 * LineTracer.h (for SPIKE)
 * PID制御によるライントレース（オドメトリ計算はOdometryクラスへ分離済み）
 *****************************************************************************/
#ifndef ETTR_APP_LINETRACER_H_
#define ETTR_APP_LINETRACER_H_

#include "LineMonitor.h"
#include "Walker.h"

class LineTracer {
public:
    LineTracer(const LineMonitor* lineMonitor, Walker* walker);
    void run();

private:
    const LineMonitor* mLineMonitor;
    Walker* mWalker;
    bool mIsInitialized;

    static const float Kp;
    static const float Ki;
    static const float Kd;
    static const int   bias;

    int   mOldDiff;
    float mIntegral;

    float calcPidValue(int diffReflection);
};

#endif  // ETTR_APP_LINETRACER_H_
