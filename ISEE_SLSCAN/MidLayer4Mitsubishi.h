#pragma once
#ifndef MIDLAYER4MITSUBISHI_HAHAHA
#define MIDLAYER4MITSUBISHI_HAHAHA

#include<qobject.h>
#include <QTcpSocket>
#include <qthread.h>
#include <QTimer>

#include "BottomLayer4Mitsubishi.h"




class midlayermitsubishi:public QObject
{
	Q_OBJECT
public:
	midlayermitsubishi();
	~midlayermitsubishi();
	
	MitsubishiParaStruct _Para;

	char XaxisCode[6] = { '0', '0', '0', '2','1','0' };
	char XspeedCode[6] = { '0', '0', '0', '2','1','1' };
	char XstartCode[6] = { '0', '0', '0', '2','1','2' };
	char XpositionCode[6] = { '0', '0', '0', '2','2','0' };
	char XoriginCode[6] = { '0', '0', '0', '2','2','1' };
	char XavailableCode[6] = { '0', '0', '0', '2','2','2' };
	char XnumCode[6]= { '0', '0', '0', '2','2','3' };

	char YaxisCode[6] = { '0', '0', '0', '2','3','0' };
	char YspeedCode[6] = { '0', '0', '0', '2','3','1' };
	char YstartCode[6] = { '0', '0', '0', '2','3','2' };
	char YpositionCode[6] = { '0', '0', '0', '2','4','0' };
	char YoriginCode[6] = { '0', '0', '0', '2','4','1' };
	char YavailableCode[6] = { '0', '0', '0', '2','4','2' };
	char YnumCode[6] = { '0', '0', '0', '2','4','3' };

	char AxisResetCode[6] = { '0', '0', '0', '2','5','0' };
	char BreakDownCode[6] = { '0', '0', '0', '2','5','1' };
	char LimiterStatusCode[6] = { '0', '0', '0', '2','5','2' };

public slots:
	void TryToConnectWithIP(QString IPaddress);  //尝试同设备进行连接

	int InitMitsubishi();

	int setXSpeed(int speed);
	int moveX(double distance);
	int checkXavailable();
	int checkXorigin();
	int getXposition();
	int moveXposition(int xpos);
	int getXnum();
	int setXnum(int Num);

	int setYSpeed(int speed);
	int moveY(double distance);
	int checkYavailable();
	int checkYorigin();
	int getYposition();
	int moveYposition(int ypos);
	int getYnum();
	int setYnum(int Num);

	int getposition();
	int checkavailable();
	int backOrigin();
	int forceStop();
	int checkLimiterStatus();
	

private:
	bottomlayermitsubishi _BTLayer;
	QTimer * _timeoutTimer;          //判断连接是否超时的定时器
	QTcpSocket * _MitusbishiSocket;	


	void Connected();
	void Disconnected();
	void ConnectTimeout();  //连接超时


signals:
	void connectStatus(int);   //反馈链接状态信息
};


#endif // !MIDLAYER4MITSUBISHI_HAHAHA
