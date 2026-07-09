/******************************************************************************
 *  Starter.cpp (for SPIKE )
 *  Created on: 2025/01/05
 *  Definition of the Class Starter
 *  Author: Kazuhiro Kawachi
 *  Modifier : Yuki Tsuchitoi
 *  Copyright (c) 2025 Embedded Technology Software Design Robot Contest
 *****************************************************************************/

#include "Starter.h"

Starter::Starter(const spikeapi::ForceSensor& forceSensor)
    : mForceSensor(forceSensor) {
}

bool Starter::isPushed() const {
    return mForceSensor.isTouched();
}
