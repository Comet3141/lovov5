/******************************************************************************
 * Odometry.cpp (for SPIKE)
 *****************************************************************************/
#include "Odometry.h"
#include <cmath>

const float Odometry::WHEEL_TREAD_MM = 112.5f;  // sample_pr_odのLineTracerから流用。要実測確認

Odometry::Odometry(const DistanceMeter* distanceMeter)
    : mDistanceMeter(distanceMeter),
      mPrevLeftDistance(0.0f),
      mPrevRightDistance(0.0f),
      mX(0.0f),
      mY(0.0f),
      mTheta(0.0f) {
}

void Odometry::update() {
    float currentLeft  = mDistanceMeter->getLeftDistance();
    float currentRight = mDistanceMeter->getRightDistance();

    float deltaLeft  = currentLeft  - mPrevLeftDistance;
    float deltaRight = currentRight - mPrevRightDistance;

    mPrevLeftDistance  = currentLeft;
    mPrevRightDistance = currentRight;

    float deltaD     = (deltaRight + deltaLeft) / 2.0f;
    float deltaTheta = (deltaRight - deltaLeft) / WHEEL_TREAD_MM;

    float midTheta = mTheta + deltaTheta / 2.0f;
    mX     += deltaD * cosf(midTheta);
    mY     += deltaD * sinf(midTheta);
    mTheta += deltaTheta;
}

void Odometry::resetPose(float x, float y, float thetaRad) {
    mX = x;
    mY = y;
    mTheta = thetaRad;

    mPrevLeftDistance  = mDistanceMeter->getLeftDistance();
    mPrevRightDistance = mDistanceMeter->getRightDistance();
}

float Odometry::getX() const     { return mX; }
float Odometry::getY() const     { return mY; }
float Odometry::getTheta() const { return mTheta; }
