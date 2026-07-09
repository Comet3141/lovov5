/******************************************************************************
 * Waypoint.h (for SPIKE)
 * 仮想ライントレース用の経路点定義
 *****************************************************************************/
#ifndef ETTR_APP_WAYPOINT_H_
#define ETTR_APP_WAYPOINT_H_

struct Waypoint {
    float x;      // 世界座標 X [mm]
    float y;      // 世界座標 Y [mm]
};

// ゲート間などをつなぐ経路（直線区間の連続）
struct Path {
    const Waypoint* points;
    int             count;
};

#endif  // ETTR_APP_WAYPOINT_H_
