#pragma once
#ifndef COMMAND_CLASS_HAHAHA
#define COMMAND_CLASS_HAHAHA


#include<qobject.h>
#include "mtld.h"




class COMMAND_Class:public QObject
{
	Q_OBJECT
public:
	COMMAND_Class(QObject* parent = nullptr);
	~COMMAND_Class();
	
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

public slots:
	int getPEDeviceNumber();
	void sendCommand(QString commandString);
	void sendCommandSync(QString commandString, QString& response);

private:
	QTimer _timeoutTimer;          //判断连接是否超时的定时器
	QTcpSocket _commandSocket;

	void Connected();
	void Disconnected();
	void ConnectTimeout();
private slots:
    void TryToConnectWithIP(QString IPaddress);  //尝试同设备进行连接
signals:
	void connectStatus(int);   //反馈链接状态信息
	void responseGot(QString);  //反馈命令执行的回应
};

#endif // !COMMAND_CLASS_HAHAHA


