#include "Walker.h"

Walker::Walker(spikeapi::Motor& leftWheel,
                                 spikeapi::Motor& rightWheel)
    : mLeftWheel(leftWheel),
      mRightWheel(rightWheel),
      mTurn(0) {
}

void Walker::run() {
    mLeftWheel.setPower(pwm - mTurn);
    mRightWheel.setPower(pwm + mTurn);
}

void Walker::init() {
    mLeftWheel.resetCount();
    mRightWheel.resetCount();
}

void Walker::setCommand(float turn) {
    mTurn    = turn;
}

// ★追加：左右モーターを完全停止させる
void Walker::stop() {
    mLeftWheel.stop();
    mRightWheel.stop();
    mTurn = 0;
}