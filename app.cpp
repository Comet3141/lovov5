/******************************************************************************
 * app.cpp (for SPIKE / RasPike-ART)
 *
 * ★★★ テストビルド版 ★★★
 * ライントレース→青チェックポイント検知→停止、のみを確認する構成。
 * VirtualLineTracer / PoseCorrector / VisionClient はまだ結線していない。
 *****************************************************************************/
#include "app.h"
#include "Clock.h"
#include "MissionSequencer.h"
#include "Odometry.h"
#include "CheckpointDetector.h"

#include "Light.h"
#include "Button.h"
#include "Display.h"

using namespace spikeapi;

ColorSensor gColorSensor(EPort::PORT_E);
ForceSensor gForceSensor(EPort::PORT_D);
Motor       gLeftWheel(EPort::PORT_B, Motor::EDirection::COUNTERCLOCKWISE, true);
Motor       gRightWheel(EPort::PORT_A, Motor::EDirection::CLOCKWISE, true);
Clock       gClock;

static Walker              *gWalker;
static LineMonitor         *gLineMonitor;
static Starter              *gStarter;
static DistanceMeter        *gDistanceMeter;
static LineTracer            *gLineTracer;
static Odometry              *gOdometry;
static CheckpointDetector    *gCheckpointDetector;
static MissionSequencer        *gMissionSequencer;

static void user_system_create() {
    tslp_tsk(2U * 1000U);

    gWalker             = new Walker(gLeftWheel, gRightWheel);
    gLineMonitor        = new LineMonitor(gColorSensor);
    gStarter            = new Starter(gForceSensor);
    gDistanceMeter      = new DistanceMeter(gLeftWheel, gRightWheel);
    gLineTracer         = new LineTracer(gLineMonitor, gWalker);
    gOdometry           = new Odometry(gDistanceMeter);
    gCheckpointDetector = new CheckpointDetector(gLineMonitor);

    gMissionSequencer = new MissionSequencer(
        gLineTracer,
        gCheckpointDetector,
        gOdometry,
        gWalker,
        gStarter);

    Light light;
    light.turnOnColor(Light::EColor::ORANGE);
}

static void user_system_destroy() {
    gLeftWheel.stop();
    gRightWheel.stop();

    delete gCheckpointDetector;
    delete gOdometry;
    delete gMissionSequencer;
    delete gLineTracer;
    delete gDistanceMeter;
    delete gLineMonitor;
    delete gStarter;
    delete gWalker;
}

void main_task(intptr_t unused) {
    user_system_create();

    while (gStarter->isPushed())  { tslp_tsk(10U * 1000U); }
    while (!gStarter->isPushed()) { tslp_tsk(10U * 1000U); }
    while (gStarter->isPushed())  { tslp_tsk(10U * 1000U); }

    gDistanceMeter->init();

    sta_cyc(CYC_TRACER);

    while (!gStarter->isPushed()) { tslp_tsk(100U * 1000U); }

    stp_cyc(CYC_TRACER);
    user_system_destroy();
}

void tracer_task(intptr_t unused) {
    gDistanceMeter->update();
    gMissionSequencer->run();
    ext_tsk();
}