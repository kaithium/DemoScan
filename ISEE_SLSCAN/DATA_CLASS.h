#pragma once
#ifndef DATA_CLASS_HAHAHA
#define DATA_CLASS_HAHAHA

#include "mtld.h"
#include "X22struct.h"
#include<qobject.h>
#include<qthread.h>


class DATA_Class:public QObject
{
	Q_OBJECT
public:
	const static int _pe2_device_number = 20;
	const static int _pe8_device_number = 80;
	const static int _pe_invalidate_device = -1;
	const static int _nb_pe2_channel = 2;
	const static int _nb_pe8_channel = 8;
	const static int _max_nb_pe_channesl = _nb_pe8_channel;
	const static int _pe_channel1 = 1;
	const static int _pe_channel2 = 2;
	const static int _pe_channel3 = 3;
	const static int _pe_channel4 = 4;
	const static int _pe_channel5 = 5;
	const static int _pe_channel6 = 6;
	const static int _pe_channel7 = 7;
	const static int _pe_channel8 = 8;

	DATA_Class();
	~DATA_Class();

	X22_Waveform* getPEChannelsAWave(int channel_number);
	
	void dataFlush();

private:
	QMutex mutex;//互斥锁

	QTimer *_timeoutTimer;          //判断连接是否超时的定时器
	QTcpSocket *_dataSocket;
	MTLDQTcpSocketReadWrite * _dataSource;

	QTimer *_reciveTimer;
	QTimer *_emitTimer;

	QTimer *_periodTimer;
	double _period;

	X22_Waveform _peDevicesAWave[2];
	X22_Waveform_Pack _wavePack4emit;

	bool is_Recode_on;//是否开启记录
	PeriodDataPackage _Ppackage;//记录数据包
	
	void Connected();
	void Disconnected();
	void ConnectTimeout();  //连接超时

	void DataUpdate();  //数据更新

private slots:
	void TryToConnectWithIP(QString IPaddress);  //尝试同设备进行连接
	void reciveTimerEvent();
	void emittimerEvent();
	void startData();   //开始数据流
	void stopData();    //停止数据流

	void StartRecording();   //开启数据记录
	void StopRecording();    //停止数据记录
	void StopRecordingandEmit(); //停止数据记录并发送相应的数据包

	void ClearBuffer();  //清空数据缓存
signals:
	void connectStatus(int);   //反馈链接状态信息
	void dataemit(X22_Waveform_Pack _wavePack); //波形数据发送

	void scandataemit(PeriodDataPackage);
};

#endif // !DATA_CLASS_HAHAHA


