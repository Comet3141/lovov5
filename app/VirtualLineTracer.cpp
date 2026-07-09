#include "VirtualLineTracer.h"
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

const float VirtualLineTracer::V    = 60.0f;
const float VirtualLineTracer::KL   = 2.0f;
const float VirtualLineTracer::KLD  = 0.3f;
const float VirtualLineTracer::KT   = 1.5f;
const float VirtualLineTracer::KTD  = 0.2f;
const float VirtualLineTracer::DT   = 0.01f;
const float VirtualLineTracer::WAYPOINT_REACHED_TOL_MM = 30.0f;  // ★6.1節: 到達判定の距離閾値

VirtualLineTracer::VirtualLineTracer(const Odometry* odometry, Walker* walker)
    : mOdometry(odometry), mWalker(walker), mPath(0), mCurrentSegment(0),
      mPrevL(0.0f), mPrevThetaErr(0.0f) {}

void VirtualLineTracer::setPath(const Path* path) {
    mPath = path; mCurrentSegment = 0; mPrevL = 0.0f; mPrevThetaErr = 0.0f;
}

float VirtualLineTracer::normalizeAngle(float a) const {
    while (a > static_cast<float>(M_PI))  a -= 2.0f * static_cast<float>(M_PI);
    while (a < -static_cast<float>(M_PI)) a += 2.0f * static_cast<float>(M_PI);
    return a;
}

bool VirtualLineTracer::isSegmentFinished(float robotX, float robotY, float p2x, float p2y) const {
    float dx = p2x - robotX, dy = p2y - robotY;
    return sqrtf(dx*dx + dy*dy) < WAYPOINT_REACHED_TOL_MM;
}

bool VirtualLineTracer::run() {
    if (mPath == 0 || mCurrentSegment >= mPath->count - 1) {
        mWalker->setCommand(0);
        return true;
    }
    Waypoint p1 = mPath->points[mCurrentSegment];
    Waypoint p2 = mPath->points[mCurrentSegment + 1];

    float x = mOdometry->getX(), y = mOdometry->getY(), theta = mOdometry->getTheta();
    float dx = p2.x - p1.x, dy = p2.y - p1.y;
    float segLen = sqrtf(dx*dx + dy*dy);
    float ux = dx/segLen, uy = dy/segLen;

    float px = x - p1.x, py = y - p1.y;
    float L = -px*uy + py*ux;
    float projLen = px*ux + py*uy;

    float pathTheta = atan2f(dy, dx);
    float thetaErr = normalizeAngle(theta - pathTheta);

    float lDot = (L - mPrevL) / DT;
    float thetaDot = (thetaErr - mPrevThetaErr) / DT;
    mPrevL = L; mPrevThetaErr = thetaErr;

    float dV = KL*L + KLD*lDot + KT*thetaErr + KTD*thetaDot;
    mWalker->setCommand(dV);

    if (isSegmentFinished(x, y, p2.x, p2.y)) { mCurrentSegment++; }
    return false;
}