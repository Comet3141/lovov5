#ifndef ETTR_APP_COURSEMAP_H_
#define ETTR_APP_COURSEMAP_H_
#include "Waypoint.h"

struct GatePosition { int col; int row; };  // G(col)-(row), 1〜5

class CourseMap {
public:
    static Waypoint gridToWorld(GatePosition g);
private:
    // 難所組立図1.0.2版より算出：ゲート内側幅240mm + パイプ外径約18mm ≒ 258mm
    // 丸め値250mmで運用。試走時に実コースで再測定して微調整すること。
    static const float ORIGIN_X_MM;
    static const float ORIGIN_Y_MM;
    static const float SPACING_X_MM;
    static const float SPACING_Y_MM;
};
#endif