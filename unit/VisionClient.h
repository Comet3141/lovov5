/******************************************************************************
 * VisionClient.h (for SPIKE / RasPike-ART)
 * Vision側(Python)とのUNIXドメインソケット通信クライアント
 *****************************************************************************/
#ifndef ETTR_UNIT_VISIONCLIENT_H_
#define ETTR_UNIT_VISIONCLIENT_H_

#include "PoseCorrector.h"  // LandmarkFix定義を使う

class VisionClient {
public:
    VisionClient();
    ~VisionClient();

    bool connect();
    void poll();
    bool hasNewLandmarkFix() const;
    LandmarkFix consumeLandmarkFix();

private:
    int  mSocketFd;
    bool mConnected;

    LandmarkFix mLatestFix;
    bool mHasNewFix;

    char mRecvBuffer[256];
    int  mRecvLen;

    void parseLine(const char* line);
};

#endif  // ETTR_UNIT_VISIONCLIENT_H_
