/******************************************************************************
 * MissionSequencer.cpp (for SPIKE)
 *
 * ★★★ テストビルド版 ★★★
 * ライントレース中に青チェックポイントを検知したら、その場で完全停止する。
 *****************************************************************************/
#include "MissionSequencer.h"

MissionSequencer::MissionSequencer(LineTracer* lineTracer,
                                    CheckpointDetector* checkpointDetector,
                                    Odometry* odometry,
                                    Walker* walker,
                                    const Starter* starter)
    : mLineTracer(lineTracer),
      mCheckpointDetector(checkpointDetector),
      mOdometry(odometry),
      mWalker(walker),
      mStarter(starter),
      mState(UNDEFINED) {
}

void MissionSequencer::run() {
    switch (mState) {
    case UNDEFINED:
        execUndefined();
        break;
    case WAITING_FOR_START:
        execWaitingForStart();
        break;
    case LINE_TRACING:
        execLineTracing();
        break;
    case STOPPED:
        execStopped();
        break;
    default:
        break;
    }
}

void MissionSequencer::execUndefined() {
    mState = WAITING_FOR_START;
}

void MissionSequencer::execWaitingForStart() {
    if (mStarter->isPushed()) {
        mState = LINE_TRACING;
    }
}

void MissionSequencer::execLineTracing() {
    mOdometry->update();
    mLineTracer->run();

    CheckpointEvent event = mCheckpointDetector->update();

    // ★テスト用：どのチェックポイントであるかを問わず、
    //   最初に青を検知した時点で停止する
    if (event != CP_NONE) {
        mWalker->stop();
        mState = STOPPED;
    }
}

void MissionSequencer::execStopped() {
    // 何もしない（完全停止を維持）
}