/******************************************************************************
 * LineTracer.cpp (for SPIKE)
 * PID制御のみを担当。オドメトリはOdometryクラス（DistanceMeter経由）に分離。
 *****************************************************************************/
#include "LineTracer.h"

const float LineTracer::Kp   = 0.75f;
const float LineTracer::Ki   = 0.02f;
const float LineTracer::Kd   = 8.0f;
const int   LineTracer::bias = 0;

LineTracer::LineTracer(const LineMonitor* lineMonitor, Walker* walker)
    : mLineMonitor(lineMonitor),
      mWalker(walker),
      mIsInitialized(false),
      mOldDiff(0),
      mIntegral(0.0f) {
}

void LineTracer::run() {
    if (mIsInitialized == false) {
        mWalker->init();
        mIsInitialized = true;
    }

    int diffReflection = mLineMonitor->calDiffReflection();
    mIntegral += static_cast<float>(diffReflection);

    float turn = calcPidValue(diffReflection);
    mOldDiff = diffReflection;

    mWalker->setCommand(turn);
    mWalker->run();
}

float LineTracer::calcPidValue(int diffReflection) {
    float pTerm = Kp * diffReflection;
    float iTerm = Ki * mIntegral;
    float dTerm = Kd * (diffReflection - mOldDiff);
    return pTerm + iTerm + dTerm + bias;
}
