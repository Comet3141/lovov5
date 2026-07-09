/******************************************************************************
 * Odometry.h (for SPIKE)
 * DistanceMeter(+ジャイロ)から自己位置(x,y,θ)を推定する
 *****************************************************************************/
#ifndef ETTR_APP_ODOMETRY_H_
#define ETTR_APP_ODOMETRY_H_

#include "DistanceMeter.h"

class Odometry {
public:
    explicit Odometry(const DistanceMeter* distanceMeter);

    // 10ms周期タスクの毎回呼ぶ（常時更新）
    void update();

    // 既知座標へリセット（青チェックポイント通過時などに使用）
    void resetPose(float x, float y, float thetaRad);

    float getX() const;
    float getY() const;
    float getTheta() const;  // ラジアン

private:
    const DistanceMeter* mDistanceMeter;

    float mPrevLeftDistance;
    float mPrevRightDistance;

    float mX;
    float mY;
    float mTheta;

    static const float WHEEL_TREAD_MM;  // 左右車輪の間隔[mm]（要実測）
};

#endif  // ETTR_APP_ODOMETRY_H_
