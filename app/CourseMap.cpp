#include "CourseMap.h"

const float CourseMap::ORIGIN_X_MM  = 0.0f;   // TODO: CP3(青③)リセット点からの実測オフセットに要更新
const float CourseMap::ORIGIN_Y_MM  = 0.0f;   // 同上
const float CourseMap::SPACING_X_MM = 250.0f; // ★難所組立図の実測相当値
const float CourseMap::SPACING_Y_MM = 250.0f; // ★同上

Waypoint CourseMap::gridToWorld(GatePosition g) {
    Waypoint w;
    w.x = CourseMap::ORIGIN_X_MM + static_cast<float>(g.col - 1) * CourseMap::SPACING_X_MM;
    w.y = CourseMap::ORIGIN_Y_MM + static_cast<float>(g.row - 1) * CourseMap::SPACING_Y_MM;
    return w;
}