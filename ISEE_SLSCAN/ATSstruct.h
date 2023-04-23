#pragma once
#ifndef S
#define ATSSTRUCT_HAHAHA
#include <QMetaType>    //用来做类型注册

struct DataPacket
{
	double samplesPerSec;
	double WaveA[10000];
	double WaveB[10000];
};
Q_DECLARE_METATYPE(DataPacket);


#endif // !ATSSTRUCT_HAHAHA
