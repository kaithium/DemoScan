#pragma once
#ifndef FILECLASS_HAHAHA
#define FILECLASS_HAHAHA
#include <qobject.h>
#include <QDebug>
#include <QDateTime> 
#include <QDir>

#include "ISEEstruct.h"
#include "ATSstruct.h"

struct FileHeader
{
	double DataVersion = 0;
	unsigned char DataMode = 'a';

	QDateTime StartTime;
//	QDateTime EndTime;

	int Xposition = 0;
	int Yposition = 0;
	int Xrange = 0;
	int Yrange = 0;
	int Xprecision = 0;
	int Yprecision = 0;
	int Xspeed = 0;
	int Yspeed = 0;

	int EmitVoltage = 0;
	int RepeatPeriod = 0;
	int PulseWidth = 0;
	int SamplingFrequency = 0;
	int SamplingNum = 0;
	int TimePeriod = 0;
	double Delay = 0;

	bool TransmissionGain = false;
	bool ReflectionGain = false;

	double TranStratTime = 0;
	double RefStartTime = 0;
	double TranEndTime = 0;
	double RefEndTime = 0;
	double TranMaxV = 0;
	double ReflMaxV = 0;

	char reserve1 = '0';
	char reserve2 = '0';
	char reserve3 = '0';
	char reserve4 = '0';
	char reserve5 = '0';
};

struct FileHeader02
{
	int TimeInval = 0;
	int RepeatNum = -1;
	bool isElectricDataOn = false;
};

class FileClass :public QObject
{
	Q_OBJECT
public:
	FileClass();
	~FileClass();

	void Test();

	FileHeader head_;
	QString  FileDir_;
	QString Name_;

	void SetDir(QString);
	void SetName(QString);

	bool CreateDataFile();
	bool SetLineNumMark(int);
	bool SaveData(DataPacket &);

	bool SetStartTime();
//	bool SetEndTime();
	void SaveLine();
	void SavePic();

private:

};



#endif // !FILECLASS_HAHAHA