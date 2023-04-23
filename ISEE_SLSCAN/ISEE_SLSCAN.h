#pragma once

#include <QtWidgets/QMainWindow>
#include <QThread> 
#include <QDoubleValidator> 
#include <QString>
#include <QMessageBox> 
#include <QMetaType>    //用来做类型注册
#include "ui_ISEE_SLSCAN.h"
#include "MidLayer4Mitsubishi.h"
#include "ISEEstruct.h"
#include "ATS9350_MIDLAYER.h"
#include "SuperSignal.h"
#include "FileClass.h"
//#include "DataFile.h"




class ISEE_SLSCAN : public QMainWindow
{
	Q_OBJECT

public:
	ISEE_SLSCAN(QWidget *parent = Q_NULLPTR);
	~ISEE_SLSCAN();
	
private:
	Ui::ISEE_SLSCANClass ui;
	ScanPara _scanPara;  //扫描参数
	SonicPara _sonicPara;//超声参数

	//四个通道的超声参数
	SonicPara _CH1Para;
	SonicPara _CH2Para;
	SonicPara _CH3Para;
	SonicPara _CH4Para;

	midlayermitsubishi _MIDLayer;  //实例化模组模块
	ATS9350_MIDLAYER _ATS_Module;  //采集卡模块
	SuperSignal _Signal_Module;    //信号源模块
	FileClass _File_Module;        //数据存放模块

	QThread Datathread;

	//double samplesPerSec; //采样频率
	////////////////////////////////////
	bool saveornot;
	////////////////////////////////////
	//记录零点
	//int  Xzero;
	//int  Yzero;
	bool ForcestopMark = false; //强制停止标记
	bool IsCycling =false;      //循环扫描状态标记

	//计算区域
	int STA=0,STB=0,ENDA=10000,ENDB=10000;
	QList <double> FFZA, FFZB, MaxPosA, MinPosA, MaxPosB, MinPosB;

	QMutex   m_mutexChannel;  //通道进程锁
	//四通道计算区域
	int STACH1 = 0, ENDCH1 = 10000;
	int STACH2 = 0, ENDCH2 = 10000;
	int STACH3 = 0, ENDCH3 = 10000;
	int STACH4 = 0, ENDCH4 = 10000;
	//四通道记录数
	int CH1Num = 0;
	int CH2Num = 0;
	int CH3Num = 0;
	int CH4Num = 0;

	int VAGNUM = 64; //十六次平均值

	int LineNum = -1;   //当前扫描列数
	bool LineComplete = false; //判断列扫描是否完成
	//bool ScanComplete = false; //判断面扫描是否完成

	QTimer _cycleScanTimer;  //用于循环扫描
	int _restcycleNum;//剩余循环次数
	int _cycleNum;  //当前循环圈数

	QTime TimeforScan; //用来计算扫描时间

	//四个通道计时器
	QTimer _TimerCH1;
	QTimer _TimerCH2;
	QTimer _TimerCH3;
	QTimer _TimerCH4;
	//四个计时器状态
	bool IsCH1work = false;
	bool IsCH2work = false;
	bool IsCH3work = false;
	bool IsCH4work = false;


	//ALAZAR_INPUT_RANGES Transmission_inputrange;
	//ALAZAR_INPUT_RANGES Reflection_inputrange;

	void module_construt();   //模组构建
	void Signal_construt();	//信号模组构建
	void My_qsleep(unsigned int delay); //延时程序

	void ClearAll();  //清空数据缓存

	bool OverrideCheck(); //检查文件是否存在，提醒是否覆盖文件

	void CyclingFinished(int N); //N = 1,finished, N = 2 stoped

	void LockUI();
	void UnLockUI();

	//参数的保存与更新
	void SaveScanPara();
	void SaveSonicPara();
	void Save4CHPara();
	void LoadScanPara();
	void LoadSonicPara();
	void Load4CHPara();
	void SetScanPara();
	void SetSonicPara();

private slots:
//模组
	void on_Module_Connect_Button_clicked(); //模组连接按钮
	void on_Module_Init_Button_clicked();   //模组初始化按钮
	void on_Force_Stop_Button_clicked();   //强制停止按钮
	
	void on_X_Plush_Button_clicked();
	void on_X_Minus_Button_clicked();

	void on_Y_Plush_Button_clicked();
	void on_Y_Minus_Button_clicked();


	void on_Set_zero_point_Button_clicked();  //设零点按钮
	void on_Back_zero_point_Button_clicked(); //回零点按钮
	void on_Back_origin_point_Button_clicked();

	void Module_connect_status_changed(int StatusNUM);//模组连接状态变化
			
//ATS
	void on_ATS_connect_button_clicked();      //超声连接按钮
	void AVG_checkBox_Changed(int);  //数据平均处理改变
	void setSamples(int SampleNum); //采样频率设置
//SuperSignal
	void EmitVoltage_spinBox_Changed(int); //设置发射电压
	void RepeatPeriod_spinBox_Changed(int);//设置重复周期
	void PulseWidth_spinBox_Changed(int);  //设置脉冲宽度

	void UpdateRange();  //更新计算范围
	void UpdataFFZ();    //更新FFZ

//绘图
	void updataOSC(DataPacket _wavepacket);    //波形数据更新绘图

	//void LineScanUpdata();  //线扫更新
	void LineScanUpdataSimple();

	DataPacket Buffer2DataPacket(U16 *);
	DataPacket Buffer2DataPacketSimple(int NumStart,int NumLenth);

	void SaveLine(DataPacket);


//数据与扫描
	void on_Start_Scan_Button_clicked(); //开始扫描按钮

	void on_Save_Image_Button_clicked(); //扫描图片保存按钮
////////////////////////////////////////////////////////////
	void on_Save_Image_Button_2_clicked(); //透射图片保存按钮
	void on_Save_Image_Button_3_clicked(); //反射图片保存按钮
	//void on_savetwave_Button_clicked();    


////////////////////////////////////////////////////////////
	void on_Cycle_Scan_Button_clicked();   //循环扫描按钮

	void cycleScan_Timeout();   //循环扫描实现

	void on_Test_pushButton_clicked();  //测试按钮

//保存路径选择
	void on_SavePos_Button_clicked();

//创建保存文件
	void CreateDataFile();
	bool CreateDataFileForCH(int ch);
//保存发射与反射图片
	void SaveTRPic();

//定点测试
	//更改储存路径
	void on_Savepath_CH1_Button_clicked();
	void on_Savepath_CH2_Button_clicked();
	void on_Savepath_CH3_Button_clicked();
	void on_Savepath_CH4_Button_clicked();

	//开始记录
	void on_Start_CH1_Button_clicked();
	void on_Start_CH2_Button_clicked();
	void on_Start_CH3_Button_clicked();
	void on_Start_CH4_Button_clicked();

	//停止记录
	void on_Stop_CH1_Button_clicked();
	void on_Stop_CH2_Button_clicked();
	void on_Stop_CH3_Button_clicked();
	void on_Stop_CH4_Button_clicked();

	//计时器触发
	void CH1_Timeout();
	void CH2_Timeout();
	void CH3_Timeout();
	void CH4_Timeout();

	//移动 X Y
	bool moveXY(int X,int Y);

	//保存通道数据
	bool createFileHeader02(QString Path, FileHeader02& head2);
	bool SaveElectricData(QString Path, ElectricDataPacket& electricdatapacket);
	bool SaveWaveData(QString Path, DataPacket& datapacket);
signals:
	void ConnectDeviceSignal(QString);
	void StartThreadTimer();
	void StopThreadTimer();

	void setAvg(bool);

	void StartLineScan();
	void StopLineScan();

	// CyclingFinished();

	void StartRecording();			//开启数据记录
	void StopRecording();			//停止数据记录
	void StopRecordingandEmit();	//停止数据记录并发送相应的数据包

	void ClearDataBuffer();//清除数据缓存
};
