/******************************************************************************
 * MissionSequencer.h (for SPIKE)
 *
 * ★★★ テストビルド版 ★★★
 * 目的：青チェックポイント検知ロジック(CheckpointDetector)が実機で
 *       正しく発火し、走行体を停止できるかを確認するための最小構成。
 * 本番用の状態遷移（デリバリー/QR読取/仮想トレース）はまだ組み込んでいない。
 *****************************************************************************/
#ifndef ETTR_APP_MISSIONSEQUENCER_H_
#define ETTR_APP_MISSIONSEQUENCER_H_

#include "LineTracer.h"
#include "CheckpointDetector.h"
#include "Odometry.h"
#include "Starter.h"
#include "Walker.h"

class MissionSequencer {
public:
    MissionSequencer(LineTracer* lineTracer,
                      CheckpointDetector* checkpointDetector,
                      Odometry* odometry,
                      Walker* walker,
                      const Starter* starter);

    void run();  // 10ms周期タスクの毎回呼ぶ

private:
    enum State {
        UNDEFINED,
        WAITING_FOR_START,
        LINE_TRACING,   // 実ライン + PIDでLAP走行
        STOPPED         // 青検知後、完全停止して以降何もしない
    };

    LineTracer*         mLineTracer;
    CheckpointDetector* mCheckpointDetector;
    Odometry*           mOdometry;
    Walker*             mWalker;
    const Starter*      mStarter;

    State mState;

    void execUndefined();
    void execWaitingForStart();
    void execLineTracing();
    void execStopped();
};

#endif  // ETTR_APP_MISSIONSEQUENCER_H_