/******************************************************************************
 * PoseCorrector.cpp (for SPIKE)
 *****************************************************************************/
#include "PoseCorrector.h"
#include <cmath>

PoseCorrector::PoseCorrector(Odometry* odometry)
    : mOdometry(odometry) {
}

float PoseCorrector::normalizeAngle(float a) const {
    while (a > static_cast<float>(M_PI))  a -= 2.0f * static_cast<float>(M_PI);
    while (a < -static_cast<float>(M_PI)) a += 2.0f * static_cast<float>(M_PI);
    return a;
}

void PoseCorrector::applyCorrection(const LandmarkFix& fix, float alpha) {
    if (!fix.valid) {
        return;
    }

    float newX     = (1.0f - alpha) * mOdometry->getX()     + alpha * fix.worldX;
    float newY     = (1.0f - alpha) * mOdometry->getY()     + alpha * fix.worldY;
    float newTheta = normalizeAngle(
        (1.0f - alpha) * mOdometry->getTheta() + alpha * fix.worldTheta);

    mOdometry->resetPose(newX, newY, newTheta);
}
