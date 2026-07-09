/******************************************************************************
 *  ScenarioTracer.cpp (for SPIKE)
 *  Created on: 2025/01/05
 *  Implementation of the Class ScenarioTracer
 *  Author: Kenya Yabe
 *  Modifier: Yuki Tsuchitoi
 *  Copyright (c) 2025 Embedded Technology Software Design Robot Contest
 *****************************************************************************/

#include "ScenarioTracer.h"

ScenarioTracer::ScenarioTracer(Walker* walker,
                               Scenario* scenario,
                               SimpleTimer* timer)
    : mWalker(walker),
      mScenario(scenario),
      mSimpleTimer(timer),
      mState(UNDEFINED) {
}

void ScenarioTracer::run() {
    switch (mState) {
    case UNDEFINED:
        execUndefined();
        break;
    case INITIAL:
        execInitial();
        break;
    case WALKING:
        execWalking();
        break;
    default:
        break;
    }
}

void ScenarioTracer::initAction() {
    mWalker->init();
}

void ScenarioTracer::setCommand(SceneCommands command) {
    int turn = -1;
    if (command == TURN_LEFT) {
      turn = Walker::LEFT_TURN;
    } else if (command == TURN_RIGHT) {
      turn = Walker::RIGHT_TURN;
    }

    mWalker->setCommand(turn);
}

void ScenarioTracer::modeChangeAction() {
    mScenario->next();

    SceneCommands command = mScenario->currentSceneCommand();
    setCommand(command);

    mSimpleTimer->setTime(mScenario->currentSceneTime());
    mSimpleTimer->start();
}

void ScenarioTracer::execUndefined() {
    mState = INITIAL;
}

void ScenarioTracer::execInitial() {
    initAction();
    mState = WALKING;
    modeChangeAction();
}

void ScenarioTracer::execWalking() {
    mWalker->run();

    if (mSimpleTimer->isTimedOut()) {
        mSimpleTimer->stop();
        modeChangeAction();
    }
}
