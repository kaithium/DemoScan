#pragma once
#ifndef MTLD4MITSUBISHI_HAHAHA
#define MTLD4MITSUBISHI_HAHAHA

#include <string>
#include <vector>
#include <QtNetwork>
#include <QDebug>
#include <QThread>
#include <QMutex>

enum MTLD_ERROR_CODE { ME_SUCCESS, ME_ERROR, ME_EOF, ME_UNOPEN };
enum MTLD_MODE { MM_READ, MM_WRITE, MM_READWRITE };

const int MTLD_HEADER_LEN = 16;

class MTLDPacket4Mitsubishi
{


};


#endif // !MTLD4MITSUBISHI_HAHAHA

