#ifndef ETTR_APP_GATEPLANNER_H_
#define ETTR_APP_GATEPLANNER_H_
#include "Waypoint.h"
#include "GateInfo.h"

class GatePlanner {
public:
    static int buildPath(const GateInfo& red, const GateInfo& blue, const GateInfo& yellow,
                          int laps, float startX, float startY,
                          Waypoint* outBuffer, int maxPoints);
private:
    static void appendGateCrossing(const GateInfo& gate, float fromX, float fromY,
                                    Waypoint* buf, int& idx, int maxPoints);
};
#endif