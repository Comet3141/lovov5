/******************************************************************************
 * VirtualLineTracer.cpp (for SPIKE)
 *****************************************************************************/
#include "VirtualLineTracer.h"
#include <cmath>

// 制御パラメータ：実機で要チューニング
const float VirtualLineTracer::V    = 60.0f;   // 基準速度（Walkerのpwmスケールに合わせて調整）
const float VirtualLineTracer::KL   = 2.0f;
const float VirtualLineTracer::KLD  = 0.3f;
const float VirtualLineTracer::KT   = 1.5f;
const float VirtualLineTracer::KTD  = 0.2f;
const float VirtualLineTracer::DT   = 0.01f;   // 10ms

VirtualLineTracer::VirtualLineTracer(const Odometry* odometry, Walker* walker)
    : mOdometry(odometry),
      mWalker(walker),
      mPath(0),
      mCurrentSegment(0),
      mPrevL(0.0f),
      mPrevThetaErr(0.0f) {
}

void VirtualLineTracer::setPath(const Path* path) {
    mPath = path;
    mCurrentSegment = 0;
    mPrevL = 0.0f;
    mPrevThetaErr = 0.0f;
}

float VirtualLineTracer::normalizeAngle(float a) const {
    while (a > static_cast<float>(M_PI))  a -= 2.0f * static_cast<float>(M_PI);
    while (a < -static_cast<float>(M_PI)) a += 2.0f * static_cast<float>(M_PI);
    return a;
}

bool VirtualLineTracer::isSegmentFinished(float projLen, float segLen) const {
    return projLen >= segLen;
}

bool VirtualLineTracer::run() {
    if (mPath == 0 || mCurrentSegment >= mPath->count - 1) {
        mWalker->setCommand(0);
        return true;  // 経路完走
    }

    Waypoint p1 = mPath->points[mCurrentSegment];
    Waypoint p2 = mPath->points[mCurrentSegment + 1];

    float x = mOdometry->getX();
    float y = mOdometry->getY();
    float theta = mOdometry->getTheta();

    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;
    float segLen = sqrtf(dx * dx + dy * dy);
    float ux = dx / segLen;
    float uy = dy / segLen;

    float px = x - p1.x;
    float py = y - p1.y;

    // 横偏差L：進行方向左が正
    float L = -px * uy + py * ux;
    // 区間に沿った進行量（区間完了判定用）
    float projLen = px * ux + py * uy;

    float pathTheta = atan2f(dy, dx);
    float thetaErr = normalizeAngle(theta - pathTheta);

    float lDot = (L - mPrevL) / DT;
    float thetaDot = (thetaErr - mPrevThetaErr) / DT;
    mPrevL = L;
    mPrevThetaErr = thetaErr;

    float dV = KL * L + KLD * lDot + KT * thetaErr + KTD * thetaDot;

    // Walker::setCommand()は「turn」量を1つ受け取る設計なので、
    // 左右速度差ではなくturn値として渡す（符号は実機で要確認）
    mWalker->setCommand(dV);

    if (isSegmentFinished(projLen, segLen)) {
        mCurrentSegment++;
    }

    return false;  // まだ走行中
}
