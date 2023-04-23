#pragma once
#ifndef ISEESTRUCT_HAHAHA
#define ISEESTRUCT_HAHAHA

struct ScanPara
{
	int Xposition;
	int Yposition;
	int Xrange;
	int Yrange;
	int Xprecision;
	int Yprecision;
	int Xspeed;
	int Yspeed;
	int Xzero;
	int Yzero;
};

struct ElectricDataPacket
{
	double Voltage = 0;
	double Currents = 0;
	double Capacity = 0;
	double Temperature = 0;
};

struct SonicPara
{
	int samplesPerSecIndex;
	double samplesPerSec;
	int AverageRate;
	double triggerDelay_sec;
	bool TranTrace;
	bool RefTrace;

	int TranSamplingVoltageRangeIndex;
	int RefSamplingVoltageRangeIndex;

	double TranStratTime;
	double RefStartTime;
	double TranEndTime;
	double RefEndTime;
	double TranMaxV;
	double ReflMaxV;

	int EmitVoltage;
	int RepeatPeriod;
	int PulseWidth;

	bool TransmissionGain;
	bool ReflectionGain;
};



#endif // !ISEESTRUCT_HAHAHA
