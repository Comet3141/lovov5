/******************************************************************************
 *  SimpleTimer.cpp  (for SPIKE )
 *  Created on: 2025/01/05
 *  Definition of the Class SimpleTimer
 *  Author: Kenya Yabe
 *  Modifier : Yuki Tsuchitoi
 *  Copyright (c) 2025 Embedded Technology Software Design Robot Contest
 *****************************************************************************/

#include "SimpleTimer.h"

SimpleTimer::SimpleTimer(const spikeapi::Clock& clock)
    : mClock(clock),
      mDelayMs(0),
      mStartTime(0),
      mTargetTime(0) {
}

void SimpleTimer::setTime(uint32_t delay) {
    mDelayMs = delay;
}

void SimpleTimer::start() {
    mStartTime  = mClock.now();
    mTargetTime = mStartTime + mDelayMs;
}

void SimpleTimer::stop() {
    mStartTime  = 0;
    mTargetTime = 0;
}

bool SimpleTimer::isTimedOut() const {
    return (mClock.now() >= mTargetTime) ? true : false;
}

bool SimpleTimer::isStarted() const {
    return (mStartTime == 0) ? false : true;
}
