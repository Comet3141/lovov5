#ifndef ETTR_APP_VIRTUALLINETRACER_H_
#define ETTR_APP_VIRTUALLINETRACER_H_
#include "Odometry.h"
#include "Waypoint.h"
#include "Walker.h"

class VirtualLineTracer {
public:
    VirtualLineTracer(const Odometry* odometry, Walker* walker);
    void setPath(const Path* path);
    bool run();
private:
    const Odometry* mOdometry;
    Walker* mWalker;
    const Path* mPath;
    int mCurrentSegment;
    float mPrevL, mPrevThetaErr;
    static const float V, KL, KLD, KT, KTD, DT;
    static const float WAYPOINT_REACHED_TOL_MM;
    float normalizeAngle(float a) const;
    bool isSegmentFinished(float robotX, float robotY, float p2x, float p2y) const;  // ★6.1節: 距離ベースに修正済み
};
#endif