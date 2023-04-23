#pragma once
#ifndef ULTRASONICCLASS_HAHAHA
#define ULTRASONICCLASS_HAHAHA


#include "COMMAND_Class.h"
#include "DATA_Class.h"
#include "X22struct.h"
#include <qthread.h>
#include <qobject.h>


enum X22TrigMode { X22_INNER, X22_EXTERN_RISE, X22_EXTERN_FALL, X22_SOFTWARE, X22_SOFTWARE_STEP, X22_ENCODER}; 
/*
1、 inner：内部触发，由内部定时器根据 PRF（重复频率）自动触发扫查， 此为默认模式。 
2、 extern_rise：外部触发，由外部方波信号的上升沿触发仪器进行扫查。 
3、 extern_fall：外部触发，由外部方波信号的下降沿触发仪器进行扫查。 
4、 software：软件触发，由客户端软件发送 set soft_trig 命令触发仪器进行 扫查。仪器每接收到一个 set soft_trig 命令就进行一次发射和接收。 
5、 software_step：软件逐声束触发，客户端每发送一次 set soft_trig 命令，仪器进行一条声束的触发。此模式下，直至图像所包含的所有声束触发完
成，仪器才会向客户端发送刷新的图像和波形数据。本模式主要配合 read_ele_waveform 命令使用，用户可以每次触发一条声束，然后读取各个阵元的原始采样数据，
再触发下一条声束，再读取原始数据，直至读完一 幅图像的所有原始数据。 
6、 encoder：编码器触发，以编码器 1 的 A 相输入信号上升沿触发扫查
*/

class UltraSonicClass : public QObject
{
	Q_OBJECT
public:
	UltraSonicClass();
	~UltraSonicClass();

	PESettingParameter _pe_channel_parameter[2];  //各通道的超声参数
	public slots:
	//更新参数
	void setPEChannel(int  TabIndex);

	void UpData_gain(double GAIN);
	void UpData_voltage(int Voltage);
	void UpData_pulse_width(int PULSE_WIDTH);
	void UpData_prf(int PRF);
	void UpData_range(double RANGE);
	void UpData_delay(double DELAY);
	//void UpData_origin(double ORIGIN);
	void UpData_velocity(int VELOCITY);

	void UpData_dual_mode(int Index);
	void UpData_damping(int Index);
	void UpData_filter(int Index);
	void UpData_average_rate(int Index);

	void UpData_gate_a_pos(double APOS);
	void UpData_gate_a_width(double AWIDTH);
	void UpData_gate_a_height(int AHEIGHT);
	void UpData_gate_b_pos(double BPOS);
	void UpData_gate_b_width(double BWIDTH);
	void UpData_gate_b_height(int BHEIGHT);



	void InitPEChannelParameters(); //超声参数初始化
	void InitDevice();              //根据超声参数对设备进行初始化
	void savePara();
	void PEParameter2Input(PESettingParameter& parameter, int channel_number);
	void Input2PEParameter(PESettingParameter& parameter, int channel_number);


	void Data_Start();
	void Data_Stop();
	void Set_TrigMode(X22TrigMode Mode);
private:
	COMMAND_Class CommandWork;  //命令类
	DATA_Class DataWork;       //数据类
	QThread Commthread;  //命令类所运行的线程
	QThread Datathread;  //数据类所运行的线程



	//保存命令类和数据类的连接状态信息
	int _CommandconnectStatus;
	int _DataconnectStatus;

	int _selected_device;       //当前选择的设备
	int _selected_pe_channel;   //当前选择的通道

	void CommandThreadConnect();   //掌管所有和命令线程有关系信号槽
	void DataThreadConnect();      //掌管所有和数据线程有关的信号槽



private slots:
	void CommandConnectStatus(int); //用来接收命令线程连接状态
	void DataConnectStatus(int);    //用来接收命令线程连接状态
signals:
	void ConnectDevice(QString);  //用于发射设备连接指令
	void DeviceStatus(int);   //用于发射设备整体状态信息       1连接成功 0连接断开  -1连接超时 
	void Parameter2Input_signal(PESettingParameter parameter, int channel_number);
	void startData();   //用于开启Data线程数据采集

	void dataemit(X22_Waveform_Pack _wavePack);

	void StartRecording();   //开启数据记录
	void StopRecording();    //停止数据记录
	void StopRecordingandEmit();//停止数据记录并发送相应的数据包

	void scandataemit(PeriodDataPackage);

	void ClearDataBuffer();//清除数据缓存
};




#endif // !ULTRASONICCLASS_HAHAHA
