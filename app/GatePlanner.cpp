#include "GatePlanner.h"
#include <cmath>

static void addPoint(Waypoint* buf, int& idx, int maxPoints, float x, float y) {
    if (idx < maxPoints) { buf[idx].x = x; buf[idx].y = y; idx++; }
}

void GatePlanner::appendGateCrossing(const GateInfo& gate, float fromX, float fromY,
                                      Waypoint* buf, int& idx, int maxPoints) {
    Waypoint w1 = CourseMap::gridToWorld(gate.leg1);
    Waypoint w2 = CourseMap::gridToWorld(gate.leg2);
    float mx = (w1.x + w2.x) / 2.0f;
    float my = (w1.y + w2.y) / 2.0f;

    float ax = w2.x - w1.x, ay = w2.y - w1.y;
    float alen = sqrtf(ax*ax + ay*ay);
    if (alen < 1e-3f) alen = 1.0f;
    ax /= alen; ay /= alen;

    float px = -ay, py = ax;  // ゲート軸に垂直な通過方向
    float dx = fromX - mx, dy = fromY - my;
    if (dx*px + dy*py < 0) { px = -px; py = -py; }

    // ★TODO(6.2節)：この固定マージンは実際のグリッド間隔(250mm)に対して
    //   適切か要再検証。現状は暫定値のまま。
    const float APPROACH_MM = 150.0f;
    const float EXIT_MM     = 150.0f;

    addPoint(buf, idx, maxPoints, mx - px*APPROACH_MM, my - py*APPROACH_MM);
    addPoint(buf, idx, maxPoints, mx,                  my);
    addPoint(buf, idx, maxPoints, mx + px*EXIT_MM,      my + py*EXIT_MM);
}

int GatePlanner::buildPath(const GateInfo& red, const GateInfo& blue, const GateInfo& yellow,
                            int laps, float startX, float startY,
                            Waypoint* outBuffer, int maxPoints) {
    int idx = 0;
    float curX = startX, curY = startY;
    for (int lap = 0; lap < laps; lap++) {
        appendGateCrossing(red,    curX, curY, outBuffer, idx, maxPoints);
        if (idx > 0) { curX = outBuffer[idx-1].x; curY = outBuffer[idx-1].y; }
        appendGateCrossing(blue,   curX, curY, outBuffer, idx, maxPoints);
        if (idx > 0) { curX = outBuffer[idx-1].x; curY = outBuffer[idx-1].y; }
        appendGateCrossing(yellow, curX, curY, outBuffer, idx, maxPoints);
        if (idx > 0) { curX = outBuffer[idx-1].x; curY = outBuffer[idx-1].y; }
    }
    return idx;
}