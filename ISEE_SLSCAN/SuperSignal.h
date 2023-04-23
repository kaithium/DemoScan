#pragma once
#ifndef SUPERSIGNAL_HAHAHA
#define SUPERSIGNAL_HAHAHA
#include <qobject.h>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QDebug>
#include <QMessageBox>
#include <QTime>
#include <QString>

//#include <synchapi.h>

#define HTONL(n) (((((unsigned long)(n) & 0xFF)) << 24) |       \
                  ((((unsigned long)(n) & 0xFF00)) << 8) |      \
                  ((((unsigned long)(n) & 0xFF0000)) >> 8) |    \
                  ((((unsigned long)(n) & 0xFF000000)) >> 24))

#define NTOHL(n) (((((unsigned long)(n) & 0xFF)) << 24) |       \
                  ((((unsigned long)(n) & 0xFF00)) << 8) |      \
                  ((((unsigned long)(n) & 0xFF0000)) >> 8) |    \
                  ((((unsigned long)(n) & 0xFF000000)) >> 24))
//本机字节序和网络字节序的转化

struct SuperSignal_REQUES_FRAME
{
	unsigned char address_code;
	unsigned char function_code;
	unsigned char register_address_H;
	unsigned char register_address_L;
	unsigned char register_num_H;
	unsigned char register_num_L;
	unsigned char CRC_code_H;
	unsigned char CRC_code_L;
};

struct SuperSignal_ANSWERREQUES_FRAME
{
	unsigned char address_code;
	unsigned char function_code;
	unsigned char datalenth;
	unsigned char period_H;
	unsigned char period_L;

	unsigned char pulsewidth_H;
	unsigned char pulsewidth_L;

	unsigned char voltage_H;
	unsigned char voltage_L;

	unsigned char CRC_code_H;
	unsigned char CRC_code_L;

};

struct SuperSignal_SETTING_FRAME
{
	unsigned char address_code;
	unsigned char function_code;
	unsigned char register_address_H;
	unsigned char register_address_L;

	unsigned char register_num_H;
	unsigned char register_num_L;

	unsigned char datalenth;

	unsigned char period_H;
	unsigned char period_L;

	unsigned char pulsewidth_H;
	unsigned char pulsewidth_L;

	unsigned char voltage_H;
	unsigned char voltage_L;

	unsigned char CRC_code_H;
	unsigned char CRC_code_L;
};

struct SuperSignal_SETTINGRESPONSE_FRAME
{
	unsigned char address_code;
	unsigned char function_code;
	unsigned char register_address_H;
	unsigned char register_address_L;

	unsigned char register_num_H;
	unsigned char register_num_L;
	
	unsigned char CRC_code_H;
	unsigned char CRC_code_L;
};

struct SuperSignal_REQUESTRESPONSE_FRAME
{
	unsigned char address_code;
	unsigned char function_code;
	unsigned char datalenth;
	unsigned char data1;
	unsigned char data2;

	unsigned char CRC_code_H;
	unsigned char CRC_code_L;
};





class SuperSignal :public QObject
{
	Q_OBJECT

public:
	SuperSignal();
	~SuperSignal();

	void scanport();
	void openport();

	bool startEmit();		//开始发射
	bool stopEmit();		//停止发射
	bool setVotage(int);	//设置发射电压
	bool setEmitPeriod(int);//设置发射周期
	bool setPulseWidth(int);//设置脉冲宽度
	bool setAll(int Voltage, int Period, int Width);//一次性设置三项参数
	bool setExtTrig(bool);  //外触发开启关闭

public slots:
	bool setRefGain(int);     //反射增益开启关闭
	bool setTraGain(int);     //反射增益开启关闭


private:
	QSerialPort *SignalPort = NULL;
	int BaudRate;  //波特率
	char buffer[128];
	unsigned int CRC;//CRC校验码

	SuperSignal_REQUES_FRAME QuerySetting_frame;		//上位机问询帧
	SuperSignal_ANSWERREQUES_FRAME ParaRev_frame;				//超声板问询应答帧
	SuperSignal_SETTING_FRAME ParaSet_frame;			//上位机设置帧
	SuperSignal_SETTINGRESPONSE_FRAME ParaSetResponse_frame;	//超声板设置应答帧
	SuperSignal_REQUES_FRAME StartSignal_frame;			//上位机启动超声发射帧
	SuperSignal_REQUES_FRAME StopSignal_frame;			//上位机停止超声发射帧
	SuperSignal_REQUESTRESPONSE_FRAME Startresponse_frame;		//上位机启动超声发射应答帧
	SuperSignal_REQUESTRESPONSE_FRAME Stopresponse_frame;			//上位机停止超声发射应答帧
	SuperSignal_REQUES_FRAME Startextrig_frame;						//外触发开启帧
	SuperSignal_REQUES_FRAME Stopextrig_frame;						//外触发关闭帧
	SuperSignal_REQUESTRESPONSE_FRAME Startextrigrespons_frame;		//外触发开启应答帧
	SuperSignal_REQUESTRESPONSE_FRAME Stopextrigrespons_frame;		//外触发关闭应答帧
	SuperSignal_REQUES_FRAME StartRefgain_frame;						//反射增益发开启帧
	SuperSignal_REQUES_FRAME StopRefgain_frame;						//反射增益发关闭帧
	SuperSignal_REQUESTRESPONSE_FRAME StartRefgainrespons_frame;		//反射增益发开启应答帧
	SuperSignal_REQUESTRESPONSE_FRAME StopRefgainrespons_frame;		//反射增益发关闭应答帧
	SuperSignal_REQUES_FRAME StartTragain_frame;						//透射增益发开启帧
	SuperSignal_REQUES_FRAME StopTragain_frame;						//透射增益发关闭帧
	SuperSignal_REQUESTRESPONSE_FRAME StartTragainrespons_frame;		//透射增益发开启应答帧
	SuperSignal_REQUESTRESPONSE_FRAME StopTragainrespons_frame;		//透射增益发关闭应答帧




	void My_qsleep(unsigned int delay); //延时程序

	void initFrame();



	uint16_t crc16(uint8_t* puchMsg, uint16_t usDataLen);

};

#endif // !SUPERSIGNAL_HAHAHA
