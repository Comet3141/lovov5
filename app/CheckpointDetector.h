/******************************************************************************
 * CheckpointDetector.h (for SPIKE)
 * 青チェックポイント（3箇所、周回ごとに繰り返し）の検知
 *****************************************************************************/
#ifndef ETTR_APP_CHECKPOINTDETECTOR_H_
#define ETTR_APP_CHECKPOINTDETECTOR_H_

#include "LineMonitor.h"

enum CheckpointEvent {
    CP_NONE = 0,
    CP_BEFORE_DELIVERY,     // ①LAP線/ボトル手前
    CP_BEFORE_QR,           // ②QRコード手前
    CP_BEFORE_BOTTLE_AREA   // ③ボトル設置エリア手前（再キャリブレーション地点）
};

class CheckpointDetector {
public:
    explicit CheckpointDetector(const LineMonitor* lineMonitor);

    // 10ms周期タスクの毎回呼ぶ。立ち上がりエッジで該当イベントを1回だけ返す
    CheckpointEvent update();

private:
    const LineMonitor* mLineMonitor;
    bool mWasBlue;
    int  mDebounceCount;
    int  mCycleIndex;  // 0,1,2 を周回ごとに繰り返す

    static const int DEBOUNCE_THRESHOLD;
};

#endif  // ETTR_APP_CHECKPOINTDETECTOR_H_
