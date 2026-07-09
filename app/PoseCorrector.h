/******************************************************************************
 * PoseCorrector.h (for SPIKE)
 * Vision側の検出結果でOdometryの(x,y,θ)を補正する
 *****************************************************************************/
#ifndef ETTR_APP_POSECORRECTOR_H_
#define ETTR_APP_POSECORRECTOR_H_

#include "Odometry.h"

struct LandmarkFix {
    bool  valid;
    float worldX;
    float worldY;
    float worldTheta;
};

class PoseCorrector {
public:
    explicit PoseCorrector(Odometry* odometry);

    // Vision側から得た補正値を適用する（alphaで緩やかに寄せる）
    void applyCorrection(const LandmarkFix& fix, float alpha = 0.7f);

private:
    Odometry* mOdometry;

    float normalizeAngle(float a) const;
};

#endif  // ETTR_APP_POSECORRECTOR_H_
