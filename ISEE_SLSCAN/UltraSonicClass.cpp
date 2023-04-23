#include "UltraSonicClass.h"




UltraSonicClass::UltraSonicClass():_CommandconnectStatus(0), _DataconnectStatus(0)
{

	CommandThreadConnect();  //初始化命令线程有关系信号槽
	DataThreadConnect();     //初始化数据线程有关系信号槽

	// CommandThread.moveToThread(&Commthread);      //将命令类移动到命令专属线程内 （非必要）
	DataWork.moveToThread(&Datathread);            //将数据类移动到数据专属线程内

	//connect(&Datathread, &QThread::finished, &DataWork, &QObject::deleteLater); //进程结束时触发这一句来销毁对象

	Datathread.start(QThread::TimeCriticalPriority);    //数据专属线程启动      //TimeCriticalPriority    scheduled as often as possible    以最高的优先级运行此线程

}

UltraSonicClass::~UltraSonicClass()
{
	Datathread.quit();
	Datathread.wait();
	savePara();
}

void UltraSonicClass::CommandThreadConnect()   //掌管所有和命令线程有关系信号槽
{
	connect(this,SIGNAL(ConnectDevice(QString)),&CommandWork,SLOT(TryToConnectWithIP(QString)));
	connect(&CommandWork,SIGNAL(connectStatus(int)),this,SLOT(CommandConnectStatus(int)));

}

void UltraSonicClass::DataThreadConnect()      //掌管所有和数据线程有关的信号槽
{
	connect(this, SIGNAL(ConnectDevice(QString)),&DataWork, SLOT(TryToConnectWithIP(QString)),Qt::QueuedConnection);
	connect(&DataWork, SIGNAL(connectStatus(int)), this, SLOT(DataConnectStatus(int)));

	connect(this, SIGNAL(ClearDataBuffer()), &DataWork, SLOT(ClearBuffer()));  //清除数据缓存 连接
	

	//开始数据的信号
	connect(this, SIGNAL(startData()), &DataWork, SLOT(startData()));

	//X22数据更新
	connect(&DataWork, SIGNAL(dataemit(X22_Waveform_Pack)), this, SIGNAL(dataemit(X22_Waveform_Pack)));

	//开启数据记录
	connect(this, SIGNAL(StartRecording()), &DataWork, SLOT(StartRecording()));
	//停止数据记录
	connect(this, SIGNAL(StopRecording()), &DataWork, SLOT(StopRecording()));
	//停止数据记录并发送相应的数据包
	connect(this, SIGNAL(StopRecordingandEmit()), &DataWork, SLOT(StopRecordingandEmit()));
	
	//扫描数据更新
	connect(&DataWork, SIGNAL(scandataemit(PeriodDataPackage)), this, SIGNAL(scandataemit(PeriodDataPackage)));
}


void UltraSonicClass::CommandConnectStatus(int status)
{
	_CommandconnectStatus = status;
	qDebug() << "Status" << status;

	if(_CommandconnectStatus==-1)
	{ 
		emit DeviceStatus(-1);
	}
	else if (_CommandconnectStatus == 0)
	{
		emit DeviceStatus(0);
	}
	else if(_CommandconnectStatus ==1)
	{ 
		if (_DataconnectStatus == 1)
		{
			emit DeviceStatus(1);
			InitDevice();
			emit startData();
		}
	}
}


void UltraSonicClass::DataConnectStatus(int  status)
{
	_DataconnectStatus = status;
	qDebug() << "Status" << status;

	if (_DataconnectStatus == -1)
	{
		emit DeviceStatus(-1);
	}
	else if (_DataconnectStatus == 0)
	{
		emit DeviceStatus(0);
	}
	else if (_DataconnectStatus == 1)
	{
		if (_CommandconnectStatus == 1)
		{
			emit DeviceStatus(1);
			InitDevice();
			emit startData();
		}
	}
}


//超声参数初始化

void UltraSonicClass::InitPEChannelParameters()
{
	if (!QFileInfo("X22CTS.ini").isFile())
	{
		for (int i = 0; i < 8; i++) {
			_pe_channel_parameter[i].gain = 37.0f;
			_pe_channel_parameter[i].voltage = -150;
			_pe_channel_parameter[i].pulse_width = 125;
			_pe_channel_parameter[i].prf = 1000;
			_pe_channel_parameter[i].range = 400;
			_pe_channel_parameter[i].delay = 0;
			_pe_channel_parameter[i].origin = 0;
			_pe_channel_parameter[i].filter = FilterType1;
			_pe_channel_parameter[i].dual_mode = PEModeDual;
			_pe_channel_parameter[i].damping = PEDamping400;
			_pe_channel_parameter[i].velocity = 5900;
			_pe_channel_parameter[i].gate_a_pos = 5.0f;
			_pe_channel_parameter[i].gate_a_width = 200.0f;
			_pe_channel_parameter[i].gate_a_height = 10;
			_pe_channel_parameter[i].gate_b_pos = 5.0f;
			_pe_channel_parameter[i].gate_b_width = 200.0f;
			_pe_channel_parameter[i].gate_b_height = 10;
		}
	}
	else
	{
		QSettings *configIniRead = new QSettings("X22CTS.ini", QSettings::IniFormat);
		//将读取到的ini文件保存在QString中，先取值，然后通过toString()函数转换成QString类型
		_pe_channel_parameter[0].gain = configIniRead->value("/CH1para/GAIN").toDouble();
		_pe_channel_parameter[0].voltage = configIniRead->value("CH1para/VOLTAGE").toDouble();
		_pe_channel_parameter[0].pulse_width = configIniRead->value("CH1para/PULSE_WIDTH").toDouble();
		_pe_channel_parameter[0].prf = configIniRead->value("CH1para/PRF").toDouble();
		_pe_channel_parameter[0].range = configIniRead->value("CH1para/RANGE").toDouble();
		_pe_channel_parameter[0].delay = configIniRead->value("CH1para/DELAY").toDouble();
		_pe_channel_parameter[0].origin = configIniRead->value("CH1para/ORIGNIN").toDouble();
		_pe_channel_parameter[0].filter = configIniRead->value("CH1para/FILTER").toDouble();
		_pe_channel_parameter[0].dual_mode = configIniRead->value("CH1para/DUAL_MODE").toDouble();
		_pe_channel_parameter[0].damping = configIniRead->value("CH1para/DAMPING").toDouble();
		_pe_channel_parameter[0].velocity = configIniRead->value("CH1para/VELOCITY").toDouble();
		_pe_channel_parameter[0].gate_a_pos = configIniRead->value("CH1para/GATE_A_POS").toDouble();
		_pe_channel_parameter[0].gate_a_width = configIniRead->value("CH1para/GATE_A_WIDTH").toDouble();
		_pe_channel_parameter[0].gate_a_height = configIniRead->value("CH1para/GATE_A_HEIGHT").toDouble();
		_pe_channel_parameter[0].gate_b_pos = configIniRead->value("CH1para/GATE_B_POS").toDouble();
		_pe_channel_parameter[0].gate_b_width = configIniRead->value("CH1para/GATE_B_WIDTH").toDouble();
		_pe_channel_parameter[0].gate_b_height = configIniRead->value("CH1para/GATE_B_HEIGHT").toDouble();

		_pe_channel_parameter[1].gain = configIniRead->value("/CH2para/GAIN").toDouble();
		_pe_channel_parameter[1].voltage = configIniRead->value("CH2para/VOLTAGE").toDouble();
		_pe_channel_parameter[1].pulse_width = configIniRead->value("CH2para/PULSE_WIDTH").toDouble();
		_pe_channel_parameter[1].prf = configIniRead->value("CH2para/PRF").toDouble();
		_pe_channel_parameter[1].range = configIniRead->value("CH2para/RANGE").toDouble();
		_pe_channel_parameter[1].delay = configIniRead->value("CH2para/DELAY").toDouble();
		_pe_channel_parameter[1].origin = configIniRead->value("CH2para/ORIGNIN").toDouble();
		_pe_channel_parameter[1].filter = configIniRead->value("CH2para/FILTER").toDouble();
		_pe_channel_parameter[1].dual_mode = configIniRead->value("CH2para/DUAL_MODE").toDouble();
		_pe_channel_parameter[1].damping = configIniRead->value("CH2para/DAMPING").toDouble();
		_pe_channel_parameter[1].velocity = configIniRead->value("CH2para/VELOCITY").toDouble();
		_pe_channel_parameter[1].gate_a_pos = configIniRead->value("CH2para/GATE_A_POS").toDouble();
		_pe_channel_parameter[1].gate_a_width = configIniRead->value("CH2para/GATE_A_WIDTH").toDouble();
		_pe_channel_parameter[1].gate_a_height = configIniRead->value("CH2para/GATE_A_HEIGHT").toDouble();
		_pe_channel_parameter[1].gate_b_pos = configIniRead->value("CH2para/GATE_B_POS").toDouble();
		_pe_channel_parameter[1].gate_b_width = configIniRead->value("CH2para/GATE_B_WIDTH").toDouble();
		_pe_channel_parameter[1].gate_b_height = configIniRead->value("CH2para/GATE_B_HEIGHT").toDouble();

		//_pe_channel_parameter[2].gain = configIniRead->value("/CH3para/GAIN").toDouble();
		//_pe_channel_parameter[2].voltage = configIniRead->value("CH3para/VOLTAGE").toDouble();
		//_pe_channel_parameter[2].pulse_width = configIniRead->value("CH3para/PULSE_WIDTH").toDouble();
		//_pe_channel_parameter[2].prf = configIniRead->value("CH3para/PRF").toDouble();
		//_pe_channel_parameter[2].range = configIniRead->value("CH3para/RANGE").toDouble();
		//_pe_channel_parameter[2].delay = configIniRead->value("CH3para/DELAY").toDouble();
		//_pe_channel_parameter[2].origin = configIniRead->value("CH3para/ORIGNIN").toDouble();
		//_pe_channel_parameter[2].filter = configIniRead->value("CH3para/FILTER").toDouble();
		//_pe_channel_parameter[2].dual_mode = configIniRead->value("CH3para/DUAL_MODE").toDouble();
		//_pe_channel_parameter[2].damping = configIniRead->value("CH3para/DAMPING").toDouble();
		//_pe_channel_parameter[2].velocity = configIniRead->value("CH3para/VELOCITY").toDouble();
		//_pe_channel_parameter[2].gate_a_pos = configIniRead->value("CH3para/GATE_A_POS").toDouble();
		//_pe_channel_parameter[2].gate_a_width = configIniRead->value("CH3para/GATE_A_WIDTH").toDouble();
		//_pe_channel_parameter[2].gate_a_height = configIniRead->value("CH3para/GATE_A_HEIGHT").toDouble();
		//_pe_channel_parameter[2].gate_b_pos = configIniRead->value("CH3para/GATE_B_POS").toDouble();
		//_pe_channel_parameter[2].gate_b_width = configIniRead->value("CH3para/GATE_B_WIDTH").toDouble();
		//_pe_channel_parameter[2].gate_b_height = configIniRead->value("CH3para/GATE_B_HEIGHT").toDouble();

		//_pe_channel_parameter[3].gain = configIniRead->value("/CH4para/GAIN").toDouble();
		//_pe_channel_parameter[3].voltage = configIniRead->value("CH4para/VOLTAGE").toDouble();
		//_pe_channel_parameter[3].pulse_width = configIniRead->value("CH4para/PULSE_WIDTH").toDouble();
		//_pe_channel_parameter[3].prf = configIniRead->value("CH4para/PRF").toDouble();
		//_pe_channel_parameter[3].range = configIniRead->value("CH4para/RANGE").toDouble();
		//_pe_channel_parameter[3].delay = configIniRead->value("CH4para/DELAY").toDouble();
		//_pe_channel_parameter[3].origin = configIniRead->value("CH4para/ORIGNIN").toDouble();
		//_pe_channel_parameter[3].filter = configIniRead->value("CH4para/FILTER").toDouble();
		//_pe_channel_parameter[3].dual_mode = configIniRead->value("CH4para/DUAL_MODE").toDouble();
		//_pe_channel_parameter[3].damping = configIniRead->value("CH4para/DAMPING").toDouble();
		//_pe_channel_parameter[3].velocity = configIniRead->value("CH4para/VELOCITY").toDouble();
		//_pe_channel_parameter[3].gate_a_pos = configIniRead->value("CH4para/GATE_A_POS").toDouble();
		//_pe_channel_parameter[3].gate_a_width = configIniRead->value("CH4para/GATE_A_WIDTH").toDouble();
		//_pe_channel_parameter[3].gate_a_height = configIniRead->value("CH4para/GATE_A_HEIGHT").toDouble();
		//_pe_channel_parameter[3].gate_b_pos = configIniRead->value("CH4para/GATE_B_POS").toDouble();
		//_pe_channel_parameter[3].gate_b_width = configIniRead->value("CH4para/GATE_B_WIDTH").toDouble();
		//_pe_channel_parameter[3].gate_b_height = configIniRead->value("CH4para/GATE_B_HEIGHT").toDouble();


		//_pe_channel_parameter[4].gain = configIniRead->value("/CH5para/GAIN").toDouble();
		//_pe_channel_parameter[4].voltage = configIniRead->value("CH5para/VOLTAGE").toDouble();
		//_pe_channel_parameter[4].pulse_width = configIniRead->value("CH5para/PULSE_WIDTH").toDouble();
		//_pe_channel_parameter[4].prf = configIniRead->value("CH5para/PRF").toDouble();
		//_pe_channel_parameter[4].range = configIniRead->value("CH5para/RANGE").toDouble();
		//_pe_channel_parameter[4].delay = configIniRead->value("CH5para/DELAY").toDouble();
		//_pe_channel_parameter[4].origin = configIniRead->value("CH5para/ORIGNIN").toDouble();
		//_pe_channel_parameter[4].filter = configIniRead->value("CH5para/FILTER").toDouble();
		//_pe_channel_parameter[4].dual_mode = configIniRead->value("CH5para/DUAL_MODE").toDouble();
		//_pe_channel_parameter[4].damping = configIniRead->value("CH5para/DAMPING").toDouble();
		//_pe_channel_parameter[4].velocity = configIniRead->value("CH5para/VELOCITY").toDouble();
		//_pe_channel_parameter[4].gate_a_pos = configIniRead->value("CH5para/GATE_A_POS").toDouble();
		//_pe_channel_parameter[4].gate_a_width = configIniRead->value("CH5para/GATE_A_WIDTH").toDouble();
		//_pe_channel_parameter[4].gate_a_height = configIniRead->value("CH5para/GATE_A_HEIGHT").toDouble();
		//_pe_channel_parameter[4].gate_b_pos = configIniRead->value("CH5para/GATE_B_POS").toDouble();
		//_pe_channel_parameter[4].gate_b_width = configIniRead->value("CH5para/GATE_B_WIDTH").toDouble();
		//_pe_channel_parameter[4].gate_b_height = configIniRead->value("CH5para/GATE_B_HEIGHT").toDouble();

		//_pe_channel_parameter[5].gain = configIniRead->value("/CH6para/GAIN").toDouble();
		//_pe_channel_parameter[5].voltage = configIniRead->value("CH6para/VOLTAGE").toDouble();
		//_pe_channel_parameter[5].pulse_width = configIniRead->value("CH6para/PULSE_WIDTH").toDouble();
		//_pe_channel_parameter[5].prf = configIniRead->value("CH6para/PRF").toDouble();
		//_pe_channel_parameter[5].range = configIniRead->value("CH6para/RANGE").toDouble();
		//_pe_channel_parameter[5].delay = configIniRead->value("CH6para/DELAY").toDouble();
		//_pe_channel_parameter[5].origin = configIniRead->value("CH6para/ORIGNIN").toDouble();
		//_pe_channel_parameter[5].filter = configIniRead->value("CH6para/FILTER").toDouble();
		//_pe_channel_parameter[5].dual_mode = configIniRead->value("CH6para/DUAL_MODE").toDouble();
		//_pe_channel_parameter[5].damping = configIniRead->value("CH6para/DAMPING").toDouble();
		//_pe_channel_parameter[5].velocity = configIniRead->value("CH6para/VELOCITY").toDouble();
		//_pe_channel_parameter[5].gate_a_pos = configIniRead->value("CH6para/GATE_A_POS").toDouble();
		//_pe_channel_parameter[5].gate_a_width = configIniRead->value("CH6para/GATE_A_WIDTH").toDouble();
		//_pe_channel_parameter[5].gate_a_height = configIniRead->value("CH6para/GATE_A_HEIGHT").toDouble();
		//_pe_channel_parameter[5].gate_b_pos = configIniRead->value("CH6para/GATE_B_POS").toDouble();
		//_pe_channel_parameter[5].gate_b_width = configIniRead->value("CH6para/GATE_B_WIDTH").toDouble();
		//_pe_channel_parameter[5].gate_b_height = configIniRead->value("CH6para/GATE_B_HEIGHT").toDouble();

		//_pe_channel_parameter[6].gain = configIniRead->value("/CH7para/GAIN").toDouble();
		//_pe_channel_parameter[6].voltage = configIniRead->value("CH7para/VOLTAGE").toDouble();
		//_pe_channel_parameter[6].pulse_width = configIniRead->value("CH7para/PULSE_WIDTH").toDouble();
		//_pe_channel_parameter[6].prf = configIniRead->value("CH7para/PRF").toDouble();
		//_pe_channel_parameter[6].range = configIniRead->value("CH7para/RANGE").toDouble();
		//_pe_channel_parameter[6].delay = configIniRead->value("CH7para/DELAY").toDouble();
		//_pe_channel_parameter[6].origin = configIniRead->value("CH7para/ORIGNIN").toDouble();
		//_pe_channel_parameter[6].filter = configIniRead->value("CH7para/FILTER").toDouble();
		//_pe_channel_parameter[6].dual_mode = configIniRead->value("CH7para/DUAL_MODE").toDouble();
		//_pe_channel_parameter[6].damping = configIniRead->value("CH7para/DAMPING").toDouble();
		//_pe_channel_parameter[6].velocity = configIniRead->value("CH7para/VELOCITY").toDouble();
		//_pe_channel_parameter[6].gate_a_pos = configIniRead->value("CH7para/GATE_A_POS").toDouble();
		//_pe_channel_parameter[6].gate_a_width = configIniRead->value("CH7para/GATE_A_WIDTH").toDouble();
		//_pe_channel_parameter[6].gate_a_height = configIniRead->value("CH7para/GATE_A_HEIGHT").toDouble();
		//_pe_channel_parameter[6].gate_b_pos = configIniRead->value("CH7para/GATE_B_POS").toDouble();
		//_pe_channel_parameter[6].gate_b_width = configIniRead->value("CH7para/GATE_B_WIDTH").toDouble();
		//_pe_channel_parameter[6].gate_b_height = configIniRead->value("CH7para/GATE_B_HEIGHT").toDouble();


		//_pe_channel_parameter[7].gain = configIniRead->value("/CH8para/GAIN").toDouble();
		//_pe_channel_parameter[7].voltage = configIniRead->value("CH8para/VOLTAGE").toDouble();
		//_pe_channel_parameter[7].pulse_width = configIniRead->value("CH8para/PULSE_WIDTH").toDouble();
		//_pe_channel_parameter[7].prf = configIniRead->value("CH8para/PRF").toDouble();
		//_pe_channel_parameter[7].range = configIniRead->value("CH8para/RANGE").toDouble();
		//_pe_channel_parameter[7].delay = configIniRead->value("CH8para/DELAY").toDouble();
		//_pe_channel_parameter[7].origin = configIniRead->value("CH8para/ORIGNIN").toDouble();
		//_pe_channel_parameter[7].filter = configIniRead->value("CH8para/FILTER").toDouble();
		//_pe_channel_parameter[7].dual_mode = configIniRead->value("CH8para/DUAL_MODE").toDouble();
		//_pe_channel_parameter[7].damping = configIniRead->value("CH8para/DAMPING").toDouble();
		//_pe_channel_parameter[7].velocity = configIniRead->value("CH8para/VELOCITY").toDouble();
		//_pe_channel_parameter[7].gate_a_pos = configIniRead->value("CH8para/GATE_A_POS").toDouble();
		//_pe_channel_parameter[7].gate_a_width = configIniRead->value("CH8para/GATE_A_WIDTH").toDouble();
		//_pe_channel_parameter[7].gate_a_height = configIniRead->value("CH8para/GATE_A_HEIGHT").toDouble();
		//_pe_channel_parameter[7].gate_b_pos = configIniRead->value("CH8para/GATE_B_POS").toDouble();
		//_pe_channel_parameter[7].gate_b_width = configIniRead->value("CH8para/GATE_B_WIDTH").toDouble();
		//_pe_channel_parameter[7].gate_b_height = configIniRead->value("CH8para/GATE_B_HEIGHT").toDouble();

		delete configIniRead;
	}
}

//超声参数保存
void UltraSonicClass::savePara()
{
	QSettings *configIniWrite = new QSettings("X22CTS.ini", QSettings::IniFormat);
	//向ini文件中写入内容,setValue函数的两个参数是键值对
	//向ini文件的第一个节写入内容,ip节下的第一个参数
	configIniWrite->setValue("/CH1para/GAIN", _pe_channel_parameter[0].gain);
	//向ini文件的第一个节写入内容,ip节下的第二个参数
	configIniWrite->setValue("CH1para/VOLTAGE", _pe_channel_parameter[0].voltage);
	configIniWrite->setValue("CH1para/PULSE_WIDTH", _pe_channel_parameter[0].pulse_width);
	configIniWrite->setValue("CH1para/PRF", _pe_channel_parameter[0].prf);
	configIniWrite->setValue("CH1para/RANGE", _pe_channel_parameter[0].range);
	configIniWrite->setValue("CH1para/DELAY", _pe_channel_parameter[0].delay);
	configIniWrite->setValue("CH1para/ORIGNIN", _pe_channel_parameter[0].origin);
	configIniWrite->setValue("CH1para/FILTER", _pe_channel_parameter[0].filter);
	configIniWrite->setValue("CH1para/DUAL_MODE", _pe_channel_parameter[0].dual_mode);
	configIniWrite->setValue("CH1para/DAMPING", _pe_channel_parameter[0].damping);
	configIniWrite->setValue("CH1para/VELOCITY", _pe_channel_parameter[0].velocity);
	configIniWrite->setValue("CH1para/GATE_A_POS", _pe_channel_parameter[0].gate_a_pos);
	configIniWrite->setValue("CH1para/GATE_A_WIDTH", _pe_channel_parameter[0].gate_a_width);
	configIniWrite->setValue("CH1para/GATE_A_HEIGHT", _pe_channel_parameter[0].gate_a_height);
	configIniWrite->setValue("CH1para/GATE_B_POS", _pe_channel_parameter[0].gate_b_pos);
	configIniWrite->setValue("CH1para/GATE_B_WIDTH", _pe_channel_parameter[0].gate_b_width);
	configIniWrite->setValue("CH1para/GATE_B_HEIGHT", _pe_channel_parameter[0].gate_b_height);

	configIniWrite->setValue("/CH2para/GAIN", _pe_channel_parameter[1].gain);
	configIniWrite->setValue("CH2para/VOLTAGE", _pe_channel_parameter[1].voltage);
	configIniWrite->setValue("CH2para/PULSE_WIDTH", _pe_channel_parameter[1].pulse_width);
	configIniWrite->setValue("CH2para/PRF", _pe_channel_parameter[1].prf);
	configIniWrite->setValue("CH2para/RANGE", _pe_channel_parameter[1].range);
	configIniWrite->setValue("CH2para/DELAY", _pe_channel_parameter[1].delay);
	configIniWrite->setValue("CH2para/ORIGNIN", _pe_channel_parameter[1].origin);
	configIniWrite->setValue("CH2para/FILTER", _pe_channel_parameter[1].filter);
	configIniWrite->setValue("CH2para/DUAL_MODE", _pe_channel_parameter[1].dual_mode);
	configIniWrite->setValue("CH2para/DAMPING", _pe_channel_parameter[1].damping);
	configIniWrite->setValue("CH2para/VELOCITY", _pe_channel_parameter[1].velocity);
	configIniWrite->setValue("CH2para/GATE_A_POS", _pe_channel_parameter[1].gate_a_pos);
	configIniWrite->setValue("CH2para/GATE_A_WIDTH", _pe_channel_parameter[1].gate_a_width);
	configIniWrite->setValue("CH2para/GATE_A_HEIGHT", _pe_channel_parameter[1].gate_a_height);
	configIniWrite->setValue("CH2para/GATE_B_POS", _pe_channel_parameter[1].gate_b_pos);
	configIniWrite->setValue("CH2para/GATE_B_WIDTH", _pe_channel_parameter[1].gate_b_width);
	configIniWrite->setValue("CH2para/GATE_B_HEIGHT", _pe_channel_parameter[1].gate_b_height);

	//configIniWrite->setValue("/CH3para/GAIN", _pe_channel_parameter[2].gain);
	//configIniWrite->setValue("CH3para/VOLTAGE", _pe_channel_parameter[2].voltage);
	//configIniWrite->setValue("CH3para/PULSE_WIDTH", _pe_channel_parameter[2].pulse_width);
	//configIniWrite->setValue("CH3para/PRF", _pe_channel_parameter[2].prf);
	//configIniWrite->setValue("CH3para/RANGE", _pe_channel_parameter[2].range);
	//configIniWrite->setValue("CH3para/DELAY", _pe_channel_parameter[2].delay);
	//configIniWrite->setValue("CH3para/ORIGNIN", _pe_channel_parameter[2].origin);
	//configIniWrite->setValue("CH3para/FILTER", _pe_channel_parameter[2].filter);
	//configIniWrite->setValue("CH3para/DUAL_MODE", _pe_channel_parameter[2].dual_mode);
	//configIniWrite->setValue("CH3para/DAMPING", _pe_channel_parameter[2].damping);
	//configIniWrite->setValue("CH3para/VELOCITY", _pe_channel_parameter[2].velocity);
	//configIniWrite->setValue("CH3para/GATE_A_POS", _pe_channel_parameter[2].gate_a_pos);
	//configIniWrite->setValue("CH3para/GATE_A_WIDTH", _pe_channel_parameter[2].gate_a_width);
	//configIniWrite->setValue("CH3para/GATE_A_HEIGHT", _pe_channel_parameter[2].gate_a_height);
	//configIniWrite->setValue("CH3para/GATE_B_POS", _pe_channel_parameter[2].gate_b_pos);
	//configIniWrite->setValue("CH3para/GATE_B_WIDTH", _pe_channel_parameter[2].gate_b_width);
	//configIniWrite->setValue("CH3para/GATE_B_HEIGHT", _pe_channel_parameter[2].gate_b_height);

	//configIniWrite->setValue("/CH4para/GAIN", _pe_channel_parameter[3].gain);
	//configIniWrite->setValue("CH4para/VOLTAGE", _pe_channel_parameter[3].voltage);
	//configIniWrite->setValue("CH4para/PULSE_WIDTH", _pe_channel_parameter[3].pulse_width);
	//configIniWrite->setValue("CH4para/PRF", _pe_channel_parameter[3].prf);
	//configIniWrite->setValue("CH4para/RANGE", _pe_channel_parameter[3].range);
	//configIniWrite->setValue("CH4para/DELAY", _pe_channel_parameter[3].delay);
	//configIniWrite->setValue("CH4para/ORIGNIN", _pe_channel_parameter[3].origin);
	//configIniWrite->setValue("CH4para/FILTER", _pe_channel_parameter[3].filter);
	//configIniWrite->setValue("CH4para/DUAL_MODE", _pe_channel_parameter[3].dual_mode);
	//configIniWrite->setValue("CH4para/DAMPING", _pe_channel_parameter[3].damping);
	//configIniWrite->setValue("CH4para/VELOCITY", _pe_channel_parameter[3].velocity);
	//configIniWrite->setValue("CH4para/GATE_A_POS", _pe_channel_parameter[3].gate_a_pos);
	//configIniWrite->setValue("CH4para/GATE_A_WIDTH", _pe_channel_parameter[3].gate_a_width);
	//configIniWrite->setValue("CH4para/GATE_A_HEIGHT", _pe_channel_parameter[3].gate_a_height);
	//configIniWrite->setValue("CH4para/GATE_B_POS", _pe_channel_parameter[3].gate_b_pos);
	//configIniWrite->setValue("CH4para/GATE_B_WIDTH", _pe_channel_parameter[3].gate_b_width);
	//configIniWrite->setValue("CH4para/GATE_B_HEIGHT", _pe_channel_parameter[3].gate_b_height);

	//configIniWrite->setValue("/CH5para/GAIN", _pe_channel_parameter[4].gain);
	//configIniWrite->setValue("CH5para/VOLTAGE", _pe_channel_parameter[4].voltage);
	//configIniWrite->setValue("CH5para/PULSE_WIDTH", _pe_channel_parameter[4].pulse_width);
	//configIniWrite->setValue("CH5para/PRF", _pe_channel_parameter[4].prf);
	//configIniWrite->setValue("CH5para/RANGE", _pe_channel_parameter[4].range);
	//configIniWrite->setValue("CH5para/DELAY", _pe_channel_parameter[4].delay);
	//configIniWrite->setValue("CH5para/ORIGNIN", _pe_channel_parameter[4].origin);
	//configIniWrite->setValue("CH5para/FILTER", _pe_channel_parameter[4].filter);
	//configIniWrite->setValue("CH5para/DUAL_MODE", _pe_channel_parameter[4].dual_mode);
	//configIniWrite->setValue("CH5para/DAMPING", _pe_channel_parameter[4].damping);
	//configIniWrite->setValue("CH5para/VELOCITY", _pe_channel_parameter[4].velocity);
	//configIniWrite->setValue("CH5para/GATE_A_POS", _pe_channel_parameter[4].gate_a_pos);
	//configIniWrite->setValue("CH5para/GATE_A_WIDTH", _pe_channel_parameter[4].gate_a_width);
	//configIniWrite->setValue("CH5para/GATE_A_HEIGHT", _pe_channel_parameter[4].gate_a_height);
	//configIniWrite->setValue("CH5para/GATE_B_POS", _pe_channel_parameter[4].gate_b_pos);
	//configIniWrite->setValue("CH5para/GATE_B_WIDTH", _pe_channel_parameter[4].gate_b_width);
	//configIniWrite->setValue("CH5para/GATE_B_HEIGHT", _pe_channel_parameter[4].gate_b_height);

	//configIniWrite->setValue("/CH6para/GAIN", _pe_channel_parameter[5].gain);
	//configIniWrite->setValue("CH6para/VOLTAGE", _pe_channel_parameter[5].voltage);
	//configIniWrite->setValue("CH6para/PULSE_WIDTH", _pe_channel_parameter[5].pulse_width);
	//configIniWrite->setValue("CH6para/PRF", _pe_channel_parameter[5].prf);
	//configIniWrite->setValue("CH6para/RANGE", _pe_channel_parameter[5].range);
	//configIniWrite->setValue("CH6para/DELAY", _pe_channel_parameter[5].delay);
	//configIniWrite->setValue("CH6para/ORIGNIN", _pe_channel_parameter[5].origin);
	//configIniWrite->setValue("CH6para/FILTER", _pe_channel_parameter[5].filter);
	//configIniWrite->setValue("CH6para/DUAL_MODE", _pe_channel_parameter[5].dual_mode);
	//configIniWrite->setValue("CH6para/DAMPING", _pe_channel_parameter[5].damping);
	//configIniWrite->setValue("CH6para/VELOCITY", _pe_channel_parameter[5].velocity);
	//configIniWrite->setValue("CH6para/GATE_A_POS", _pe_channel_parameter[5].gate_a_pos);
	//configIniWrite->setValue("CH6para/GATE_A_WIDTH", _pe_channel_parameter[5].gate_a_width);
	//configIniWrite->setValue("CH6para/GATE_A_HEIGHT", _pe_channel_parameter[5].gate_a_height);
	//configIniWrite->setValue("CH6para/GATE_B_POS", _pe_channel_parameter[5].gate_b_pos);
	//configIniWrite->setValue("CH6para/GATE_B_WIDTH", _pe_channel_parameter[5].gate_b_width);
	//configIniWrite->setValue("CH6para/GATE_B_HEIGHT", _pe_channel_parameter[5].gate_b_height);

	//configIniWrite->setValue("/CH7para/GAIN", _pe_channel_parameter[6].gain);
	//configIniWrite->setValue("CH7para/VOLTAGE", _pe_channel_parameter[6].voltage);
	//configIniWrite->setValue("CH7para/PULSE_WIDTH", _pe_channel_parameter[6].pulse_width);
	//configIniWrite->setValue("CH7para/PRF", _pe_channel_parameter[6].prf);
	//configIniWrite->setValue("CH7para/RANGE", _pe_channel_parameter[6].range);
	//configIniWrite->setValue("CH7para/DELAY", _pe_channel_parameter[6].delay);
	//configIniWrite->setValue("CH7para/ORIGNIN", _pe_channel_parameter[6].origin);
	//configIniWrite->setValue("CH7para/FILTER", _pe_channel_parameter[6].filter);
	//configIniWrite->setValue("CH7para/DUAL_MODE", _pe_channel_parameter[6].dual_mode);
	//configIniWrite->setValue("CH7para/DAMPING", _pe_channel_parameter[6].damping);
	//configIniWrite->setValue("CH7para/VELOCITY", _pe_channel_parameter[6].velocity);
	//configIniWrite->setValue("CH7para/GATE_A_POS", _pe_channel_parameter[6].gate_a_pos);
	//configIniWrite->setValue("CH7para/GATE_A_WIDTH", _pe_channel_parameter[6].gate_a_width);
	//configIniWrite->setValue("CH7para/GATE_A_HEIGHT", _pe_channel_parameter[6].gate_a_height);
	//configIniWrite->setValue("CH7para/GATE_B_POS", _pe_channel_parameter[6].gate_b_pos);
	//configIniWrite->setValue("CH7para/GATE_B_WIDTH", _pe_channel_parameter[6].gate_b_width);
	//configIniWrite->setValue("CH7para/GATE_B_HEIGHT", _pe_channel_parameter[6].gate_b_height);

	//configIniWrite->setValue("/CH8para/GAIN", _pe_channel_parameter[7].gain);
	//configIniWrite->setValue("CH8para/VOLTAGE", _pe_channel_parameter[7].voltage);
	//configIniWrite->setValue("CH8para/PULSE_WIDTH", _pe_channel_parameter[7].pulse_width);
	//configIniWrite->setValue("CH8para/PRF", _pe_channel_parameter[7].prf);
	//configIniWrite->setValue("CH8para/RANGE", _pe_channel_parameter[7].range);
	//configIniWrite->setValue("CH8para/DELAY", _pe_channel_parameter[7].delay);
	//configIniWrite->setValue("CH8para/ORIGNIN", _pe_channel_parameter[7].origin);
	//configIniWrite->setValue("CH8para/FILTER", _pe_channel_parameter[7].filter);
	//configIniWrite->setValue("CH8para/DUAL_MODE", _pe_channel_parameter[7].dual_mode);
	//configIniWrite->setValue("CH8para/DAMPING", _pe_channel_parameter[7].damping);
	//configIniWrite->setValue("CH8para/VELOCITY", _pe_channel_parameter[7].velocity);
	//configIniWrite->setValue("CH8para/GATE_A_POS", _pe_channel_parameter[7].gate_a_pos);
	//configIniWrite->setValue("CH8para/GATE_A_WIDTH", _pe_channel_parameter[7].gate_a_width);
	//configIniWrite->setValue("CH8para/GATE_A_HEIGHT", _pe_channel_parameter[7].gate_a_height);
	//configIniWrite->setValue("CH8para/GATE_B_POS", _pe_channel_parameter[7].gate_b_pos);
	//configIniWrite->setValue("CH8para/GATE_B_WIDTH", _pe_channel_parameter[7].gate_b_width);
	//configIniWrite->setValue("CH8para/GATE_B_HEIGHT", _pe_channel_parameter[7].gate_b_height);
	//写入完成后删除指针
	delete configIniWrite;
}

//设备初始化
void UltraSonicClass::InitDevice()  
{
	//_selected_device = COMMAND_Class::_pe2_device_number;
	CommandWork.sendCommand(QString("Set open_dev"));
	_selected_pe_channel = 1;

	//int pe_device_number = CommandThread.getPEDeviceNumber();
	int pe_device_number = COMMAND_Class::_pe8_device_number;
	//int pe_device_number = COMMAND_Class::_pe2_device_number;

	_selected_device = pe_device_number;

	int nb_pe_channel = 0;

	//if (pe_device_number == COMMAND_Class::_pe8_device_number)
	//	nb_pe_channel = COMMAND_Class::_nb_pe8_channel;
	//else if (pe_device_number == COMMAND_Class::_pe2_device_number)
	//	nb_pe_channel = COMMAND_Class::_nb_pe2_channel;
	nb_pe_channel = 2;

	CommandWork.sendCommand(QString("set dev_select %1").arg(pe_device_number));//选择设备
	//CommandThread.sendCommand(QString("set dev_active true"));//激活设备

	for (int i = 0; i < nb_pe_channel; i++) {
		_selected_pe_channel = i+1;
		CommandWork.sendCommand(QString("set ch_select %1").arg(_selected_pe_channel));
		CommandWork.sendCommand(QString("set gain %1").arg(_pe_channel_parameter[i].gain));
		CommandWork.sendCommand(QString("Set high_voltage %1").arg(_pe_channel_parameter[i].voltage));
		CommandWork.sendCommand(QString("set pulse_width %1").arg(_pe_channel_parameter[i].pulse_width));
		CommandWork.sendCommand(QString("set prf %1").arg(_pe_channel_parameter[i].prf));
		CommandWork.sendCommand(QString("set range %1").arg(_pe_channel_parameter[i].range));
		CommandWork.sendCommand(QString("set delay %1").arg(_pe_channel_parameter[i].delay));
		CommandWork.sendCommand(QString("set filter %1").arg(_pe_channel_parameter[i].filter));

		if (_pe_channel_parameter[i].dual_mode == PEModeSingle)
			CommandWork.sendCommand(QString("set dual_mode false"));
		else if (_pe_channel_parameter[i].dual_mode == PEModeDual)
			CommandWork.sendCommand(QString("set dual_mode true"));

		CommandWork.sendCommand(QString("set damping %1").arg(_pe_channel_parameter[i].damping));
		CommandWork.sendCommand(QString("set velocity %1").arg(_pe_channel_parameter[i].velocity));

		CommandWork.sendCommand(QString("set gate_ctl a peek false"));
		
		CommandWork.sendCommand(QString("set gate_pos a %1 %2 %3").
			arg(_pe_channel_parameter[i].gate_a_pos).
			arg(_pe_channel_parameter[i].gate_a_width).
			arg(_pe_channel_parameter[i].gate_a_height));
		CommandWork.sendCommand(QString("set gate_pos b %1 %2 %3").
			arg(_pe_channel_parameter[i].gate_b_pos).
			arg(_pe_channel_parameter[i].gate_b_width).
			arg(_pe_channel_parameter[i].gate_b_height));
		CommandWork.sendCommand(QString("set gate_ctl a peek false"));
		CommandWork.sendCommand(QString("set gate_ctl b peek false"));
	}
	CommandWork.sendCommand(QString("set ch_select %1").arg(COMMAND_Class::_pe_channel1));
	_selected_pe_channel = COMMAND_Class::_pe_channel1;

	CommandWork.sendCommand(QString("Set data_start"));

}

void UltraSonicClass::PEParameter2Input(PESettingParameter& parameter, int channel_number)
{
	emit Parameter2Input_signal(parameter, channel_number);
}

void UltraSonicClass::Input2PEParameter(PESettingParameter& parameter, int channel_number)
{
}




//状态更新
void UltraSonicClass::setPEChannel(int  TabIndex)
{
	int ChannelNum = TabIndex+1;
	if (ChannelNum != _selected_pe_channel)
	{
		_selected_pe_channel = ChannelNum;
		CommandWork.sendCommand(QString("set ch_select %1").arg(_selected_pe_channel));
	}
}

void UltraSonicClass::UpData_gain(double GAIN)
{
	_pe_channel_parameter[_selected_pe_channel-1].gain = GAIN;
	CommandWork.sendCommand(QString("set gain %1").arg(GAIN));
}

void UltraSonicClass::UpData_voltage(int Voltage)
{
	_pe_channel_parameter[_selected_pe_channel-1].voltage = Voltage;
	CommandWork.sendCommand(QString("set high_voltage %1").arg(Voltage));
}

void UltraSonicClass::UpData_pulse_width(int PULSE_WIDTH)
{
	_pe_channel_parameter[_selected_pe_channel-1].pulse_width = PULSE_WIDTH;
	CommandWork.sendCommand(QString("set pulse_width %1").arg(PULSE_WIDTH));
}

void UltraSonicClass::UpData_prf(int PRF)
{
	_pe_channel_parameter[_selected_pe_channel-1].prf = PRF;
	CommandWork.sendCommand(QString("set prf %1").arg(PRF));
}

void UltraSonicClass::UpData_range(double RANGE)
{
	_pe_channel_parameter[_selected_pe_channel-1].range = RANGE;
	CommandWork.sendCommand(QString("set range %1").arg(RANGE));
}

void UltraSonicClass::UpData_delay(double DELAY)
{
	_pe_channel_parameter[_selected_pe_channel-1].delay = DELAY;
	CommandWork.sendCommand(QString("set delay %1").arg(DELAY));
}


void UltraSonicClass::UpData_velocity(int VELOCITY)
{
	_pe_channel_parameter[_selected_pe_channel-1].velocity = VELOCITY;
	CommandWork.sendCommand(QString("set velocity %1").arg(VELOCITY));
}

void UltraSonicClass::UpData_dual_mode(int Index)
{
	_pe_channel_parameter[_selected_pe_channel-1].dual_mode = Index;
	if (Index == PEModeSingle)
		CommandWork.sendCommand(QString("set dual_mode false"));
	else if (Index == PEModeDual)
		CommandWork.sendCommand(QString("set dual_mode true"));
}

void UltraSonicClass::UpData_damping(int Index)
{
	_pe_channel_parameter[_selected_pe_channel-1].damping = Index;
	if (Index == 0)
		CommandWork.sendCommand(QString("set damping %1").arg(80));
	else
		CommandWork.sendCommand(QString("set damping %1").arg(400));
}

void UltraSonicClass::UpData_filter(int Index)
{
  	_pe_channel_parameter[_selected_pe_channel-1].filter = Index;
	CommandWork.sendCommand(QString("set filter %1").arg(Index));
}

void UltraSonicClass::UpData_average_rate(int Index)
{
	//_pe_channel_parameter[_selected_pe_channel-1].
}

void UltraSonicClass::UpData_gate_a_pos(double APOS)
{
	_pe_channel_parameter[_selected_pe_channel-1].gate_a_pos = APOS;
	CommandWork.sendCommand(QString("set gate_pos a %1 %2 %3").
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_pos).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_width).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_height));
}

void UltraSonicClass::UpData_gate_a_width(double AWIDTH)
{
	_pe_channel_parameter[_selected_pe_channel-1].gate_a_width = AWIDTH;
	CommandWork.sendCommand(QString("set gate_pos a %1 %2 %3").
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_pos).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_width).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_height));
}

void UltraSonicClass::UpData_gate_a_height(int AHEIGHT)
{
	_pe_channel_parameter[_selected_pe_channel-1].gate_a_height = AHEIGHT;
	CommandWork.sendCommand(QString("set gate_pos a %1 %2 %3").
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_pos).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_width).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_a_height));
}

void UltraSonicClass::UpData_gate_b_pos(double BPOS)
{
	_pe_channel_parameter[_selected_pe_channel-1].gate_b_pos = BPOS;
	CommandWork.sendCommand(QString("set gate_pos b %1 %2 %3").
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_pos).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_width).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_height));
}

void UltraSonicClass::UpData_gate_b_width(double BWIDTH)
{
	_pe_channel_parameter[_selected_pe_channel-1].gate_b_width = BWIDTH;
	CommandWork.sendCommand(QString("set gate_pos b %1 %2 %3").
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_pos).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_width).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_height));
}

void UltraSonicClass::UpData_gate_b_height(int BHEIGHT)
{
	_pe_channel_parameter[_selected_pe_channel-1].gate_b_height = BHEIGHT;
	CommandWork.sendCommand(QString("set gate_pos b %1 %2 %3").
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_pos).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_width).
		arg(_pe_channel_parameter[_selected_pe_channel-1].gate_b_height));
}

void UltraSonicClass::Data_Start()
{
	CommandWork.sendCommand(QString("Set data_start"));
}

void UltraSonicClass::Data_Stop()
{
	CommandWork.sendCommand(QString("Set data_stop"));
}

void UltraSonicClass::Set_TrigMode(X22TrigMode Mode)
{
	switch (Mode)
	{
	case X22_INNER:
		CommandWork.sendCommand(QString("set trig_mode inner"));
		break;
	case X22_EXTERN_RISE:
		CommandWork.sendCommand(QString("set trig_mode extern_rise"));
		break;
	case X22_EXTERN_FALL:
		CommandWork.sendCommand(QString("set trig_mode extern_fall"));
		break;
	case X22_SOFTWARE:
		CommandWork.sendCommand(QString("set trig_mode software"));
		break;
	case X22_SOFTWARE_STEP:
		CommandWork.sendCommand(QString("set trig_mode software_step"));
		break;
	case X22_ENCODER:
		CommandWork.sendCommand(QString("set trig_mode encoder"));
		break;
	default:
		break;
	}
}