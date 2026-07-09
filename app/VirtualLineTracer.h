/******************************************************************************
 * VirtualLineTracer.h (for SPIKE)
 * ウェイポイント追従による仮想ライントレース制御則
 *****************************************************************************/
#ifndef ETTR_APP_VIRTUALLINETRACER_H_
#define ETTR_APP_VIRTUALLINETRACER_H_

#include "Odometry.h"
#include "Waypoint.h"
#include "Walker.h"

class VirtualLineTracer {
public:
    VirtualLineTracer(const Odometry* odometry, Walker* walker);

    // 経路をセットして仮想トレースを開始する
    void setPath(const Path* path);

    // 10ms周期で呼ぶ。経路を完走したらtrueを返す
    bool run();

private:
    const Odometry* mOdometry;
    Walker* mWalker;

    const Path* mPath;
    int mCurrentSegment;

    float mPrevL;
    float mPrevThetaErr;

    static const float V;     // 基準速度
    static const float KL;
    static const float KLD;
    static const float KT;
    static const float KTD;
    static const float DT;    // 制御周期[s]

    float normalizeAngle(float a) const;
    bool isSegmentFinished(float projLen, float segLen) const;
};

#endif  // ETTR_APP_VIRTUALLINETRACER_H_
