#pragma once
#ifndef ATS9350_MIDLAYER_HAHAHA
#define ATS9350_MIDLAYER_HAHAHA

#include <qobject.h>
#include <Qtimer>
#include <QDebug>
#include <QMessageBox>
#include <QThread> 
#include <QMutex>
#include <QMutexLocker>
#include "./Include/AlazarApi.h"
#include "./Include/AlazarCmd.h"
#include "./Include/AlazarDSP.h"
#include "./Include/AlazarError.h"
#include "./Include/AlazarRC.h"

//#include "DataAcquireThread.h"
#include "ATSstruct.h"

#define BUFFER_COUNT 64

class ATS9350_MIDLAYER : public QObject
{
	Q_OBJECT
public:
	ATS9350_MIDLAYER();
	~ATS9350_MIDLAYER();

	void SetInitPara(int SampleRateIndex,int TrRangeIndex,int ReRangeIndex); //设置用于初始化的参数

	bool avg = true; //是否需要做平均处理的标志位
	bool LineScanning = false;
	QMutex   m_mutex;

	//int IniteBoard();
	int ATS_Start(); //开发测试用临时函数
	
	DataPacket _wavepacket;
	//QVector <BufferArray>DataLine;
	QList <U16 *>DataLine;

	// 触发前采样数  NPT模式下不存在触发前采样数
	U32 preTriggerSamples;

	// 触发后采样数 
	U32 postTriggerSamples;

	// 每个DMA缓冲包含的记录数
	U32 recordsPerBuffer;

	// 总共需要捕捉的缓冲数
	U32 buffersPerAcquisition;

	U32 BufferSize;  //单个Buffer的元素数

	U8 bitsPerSample;       //采样对应bits数
	float bytesPerSample;	//采样对应bytes数

public slots:
	void StartBasicTimer();
	void StopBasicTimer();
	void BasicTimerTimeOut();
	void stopAcquire(); //停止采集


	void setTransmission_SamplingVoltageRange(int RangeIndex);
	void setReflection_SamplingVoltageRange(int RangeIndex);

	void fetchData(DataPacket *packet, int AVGNum);   //主动抽取数据

	BOOL DataAcquiring();    //数据获取
	BOOL DataAcquiring(int AVGNum);    //数据获取 多次平均模式
	void setAvg(bool);

	void ScanLine();   //列扫描
	BOOL StopScanLine(); //停止列扫描

	//输入电压范围
	double Transmission_InputRangeIdToVolts();
	double Reflection_InputRangeIdToVolts();
	//设置采样频率
	int setSamples(int);
	//延迟设置
	int setDelay();
private:
	//DataAcquireThread _DataThread;  //数据进程
	QTimer *_basicTimer;

	U32 systemId;    //系统ID
	U32 boardId;     //采集卡ID
	HANDLE boardHandle; //采集卡句柄

	double samplesPerSec; //采样频率

	ALAZAR_INPUT_RANGES Transmission_inputrange;
	ALAZAR_INPUT_RANGES Reflection_inputrange;
	ALAZAR_SAMPLE_RATES Sample_rates;

	// 需要抓取的通道
	U32 channelMask;

	//int buffersCompleted = 0;    //当前采集中完成的buffer数，帮助定位当前的数据位置


	U16 *Newesrbuffer = NULL; //最新的buffer


	//抓取通道数
	int channelCount = 0;

	U16 *BufferArray[BUFFER_COUNT] = { NULL };  //Buffer存放区

	//U16 *BufferLine[5000] = {};

	int Boardinstall();  //安装采集卡

	int BoardConfigure(); //设置采集卡参数

	BOOL Buffer2AVGVolte();


signals:
	void OSCSIGNAL(DataPacket);
	void LineScanFinished();
};








#endif // !ATS9350_MIDLAYER_HAHAHA
