#ifndef ETTR_APP_GATEINFO_H_
#define ETTR_APP_GATEINFO_H_
#include "CourseMap.h"

enum GateColor { GATE_RED, GATE_BLUE, GATE_YELLOW };

struct GateInfo {
    GatePosition leg1;
    GatePosition leg2;
    GateColor color;
    bool valid;
};
#endif