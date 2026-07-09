/******************************************************************************
 *  Scenario.cpp (for SPIKE)
 *  Created on: 2025/01/05
 *  Implementation of the Class Scenario
 *  Author: Kenya Yabe
 *  Modifier: Yuki Tsuchitoi
 *  Copyright (c) 2025 Embedded Technology Software Design Robot Contest
 *****************************************************************************/

#include "Scenario.h"

Scenario::Scenario(Scene* scene)
    : mTopScene(scene),
      mCurrentScene(scene) {
}

void Scenario::add(Scene* scene) {
    if (mTopScene == 0) {
        mTopScene = scene;
    } else {
        Scene* s = mTopScene;
        while (s->next != top()) {
            s = s->next;
        }
        s->next = scene;
    }
    scene->next = top();
}

Scene* Scenario::top() const {
    return mTopScene;
}

Scene* Scenario::current() const {
    return mCurrentScene;
}

Scene* Scenario::next() {
    if (mCurrentScene != 0) {
        mCurrentScene = mCurrentScene->next;
    } else {
        mCurrentScene = mTopScene;
    }
    return mCurrentScene;
}

SceneCommands Scenario::currentSceneCommand() const {
    return (mCurrentScene == 0) ? GO_STRAIGHT : mCurrentScene->command;
}

uint32_t Scenario::currentSceneTime() const {
    return (mCurrentScene == 0) ? 0 : mCurrentScene->time;
}
