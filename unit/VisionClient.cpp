/******************************************************************************
 * VisionClient.cpp (for SPIKE / RasPike-ART)
 * QRSampleのapp.cppにあるソケット接続パターンを踏襲
 *****************************************************************************/
#include "VisionClient.h"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <cstdio>
#include <cstdlib>

static const char* SOCKET_PATH = "/tmp/vision_socket";

VisionClient::VisionClient()
    : mSocketFd(-1),
      mConnected(false),
      mHasNewFix(false),
      mRecvLen(0) {
    mLatestFix.valid = false;
}

VisionClient::~VisionClient() {
    if (mSocketFd >= 0) {
        close(mSocketFd);
    }
}

bool VisionClient::connect() {
    mSocketFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (mSocketFd < 0) {
        return false;
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    for (int i = 0; i < 30; i++) {
        if (::connect(mSocketFd, reinterpret_cast<struct sockaddr*>(&addr),
                      sizeof(addr)) == 0) {
            mConnected = true;
            break;
        }
        usleep(100 * 1000);
    }

    if (!mConnected) {
        close(mSocketFd);
        mSocketFd = -1;
        return false;
    }

    const char* clientHello = "ASP_VISION_CLIENT";
    send(mSocketFd, clientHello, strlen(clientHello), 0);

    char reply[64] = {0};
    recv(mSocketFd, reply, sizeof(reply) - 1, 0);

    int flags = fcntl(mSocketFd, F_GETFL, 0);
    fcntl(mSocketFd, F_SETFL, flags | O_NONBLOCK);

    return true;
}

void VisionClient::poll() {
    if (!mConnected) {
        return;
    }

    char buf[256];
    int n = recv(mSocketFd, buf, sizeof(buf) - 1, 0);
    if (n <= 0) {
        return;
    }
    buf[n] = '\0';

    char* line = strtok(buf, "\n");
    while (line != 0) {
        parseLine(line);
        line = strtok(0, "\n");
    }
}

void VisionClient::parseLine(const char* line) {
    // フォーマット例：
    // "QR,GATE_A_LEFT,120,80,340,85,335,210,115,205"
    // "LEG,150,200,40,60,0.87;300,205,38,58,0.91"
    // ★TODO: 実際のプロトコル仕様に合わせてパース処理を実装する

    if (strncmp(line, "QR,", 3) == 0) {
        // TODO: QRの四隅座標からLandmarkFixを計算してmLatestFixにセット
        mHasNewFix = false;
    } else if (strncmp(line, "LEG,", 4) == 0) {
        // TODO: ゲート脚のbboxからLandmarkFixを計算してmLatestFixにセット
        mHasNewFix = false;
    }
}

bool VisionClient::hasNewLandmarkFix() const {
    return mHasNewFix;
}

LandmarkFix VisionClient::consumeLandmarkFix() {
    LandmarkFix fix = mLatestFix;
    mHasNewFix = false;
    return fix;
}
