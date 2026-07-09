mkfile_path := $(dir $(lastword $(MAKEFILE_LIST)))
APPL_CXXOBJS +=  \
    Walker.o \
    LineTracer.o \
    Scenario.o \
    ScenarioTracer.o \
    MissionSequencer.o \
    LineMonitor.o \
    Starter.o \
    SimpleTimer.o \
    DistanceMeter.o \
    Odometry.o \
    CheckpointDetector.o \
    VirtualLineTracer.o \
    PoseCorrector.o \
    VisionClient.o \
    CourseMap.o \
    GatePlanner.o
SRCLANG := c++
ifdef CONFIG_EV3RT_APPLICATION
include $(EV3RT_SDK_LIB_DIR)/libcpp-spike/Makefile
endif
APPL_DIRS += $(mkfile_path)app $(mkfile_path)unit
INCLUDES += \
	-I$(mkfile_path)app \
	-I$(mkfile_path)unit
