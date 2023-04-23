#pragma once
#ifndef BOTTOMLAYER4MITSUBISHI_HAHAHA
#define BOTTOMLAYER4MITSUBISHI_HAHAHA

#include <QTcpSocket>
#include <QString>
#include <qthread.h>
#include <QTimer>




struct MitsubishiParaStruct
{
	int Xposition;
	int Yposition;
	int Xspeed;
	int Yspeed;
	int Xorigin;
	int Yorigin;
};

struct MitsubishiHead
{
	char ViceFrameHead[4] = {'5','0','0','0'};                 //帧头
	char DestinationNetwork[2] = {'0','0'};                    //目标网路
	char PCNumber[2] = {'F','F'};                              //PC编号
	char IORequestModuleNumber[4] = {'0','3','F','F'};         //I/O编号请求目标模块
	char RequestTargetMStationNumber[2] = {'0','0'};           //请求目标多点站号
	char RequestDataLenth[4] = {'0','0','1','8'};              //请求数据长度
	
};

struct MitusbishiCommand
{
	MitsubishiHead Head;                          
	char ReserveSpace[4] = {'0','0','0','0'};                         //保留
	char Instruction[4] = {'0','0','0','0'};                          //指令
	char SubInstruction[4] = { '0','0','0','0' };                     //子指令
	char DataNameCode[2] = { 'D','*'};                                //数据名称代码
	char DataNumber[6] = { '0', '0', '0', '0' ,'0', '0' };            //数据编号
	char DataQuantity[4] = { '0', '0', '0',  '1' };                   //数据个数
};

struct MitusbishiAnswer
{
	MitsubishiHead Head;
	char EndCode[4]= { '0','0','0','0' };                             //结束代码
};


class bottomlayermitsubishi:public QObject
{
	Q_OBJECT
public:
	char ReadCode[4] = { '0','4','0','1' };
	char WriteCode[4] = { '1','4','0','1' };

	bottomlayermitsubishi();
	~bottomlayermitsubishi();


	char buffer[200];
	int ReadData(char [6],int &);
	int WriteData(char[6], int);

	int IsMatch(char A[],char B[],int Num);
	int Char2Int16(char src);
	char Int2Char16(int src);
	int Int2ASC16(int &, char[4]);
	int ASC2Int16(int &, char[4]);
public slots:
	void startWithSocket(QTcpSocket* MitusbishiSocket);

private:
	QTcpSocket * _MitusbishiSocket;


signals:
	void connectStatus(int);   //反馈链接状态信息
};
	
#endif // !BOTTOMLAYER4MITSUBISHI_HAHAHA
