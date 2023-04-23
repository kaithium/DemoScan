#include "ISEE_SLSCAN.h"

#if defined(_MSC_VER)
#pragma execution_character_set("utf-8")
#endif


ISEE_SLSCAN::ISEE_SLSCAN(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);

	_sonicPara.samplesPerSec = 250000000.0;
	_cycleNum = 0;

	//为波形作图建立两个图层
	ui.Transmission_Wave_Plot_Canvas->addGraph();
	ui.Reflaction_Wave_Plot_Canvas->addGraph();

	ui.Transmission_Wave_Plot_Canvas->xAxis->setLabel("Time / μs");
	ui.Transmission_Wave_Plot_Canvas->yAxis->setLabel("Voltage / V");

	ui.Reflaction_Wave_Plot_Canvas->xAxis->setLabel("Time / μs");
	ui.Reflaction_Wave_Plot_Canvas->yAxis->setLabel("Voltage / V");
	//赋予缩放属性
	ui.Transmission_Wave_Plot_Canvas->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
	ui.Reflaction_Wave_Plot_Canvas->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

	module_construt();       //机械模组构建
	Signal_construt();		//信号模组构建

	Load4CHPara();


	qRegisterMetaType<DataPacket>("DataPacket");


	//连接中间层数据给模拟示波器
	connect(&_ATS_Module, SIGNAL(OSCSIGNAL(DataPacket)), this, SLOT(updataOSC(DataPacket)));

	//范围的变化
	connect(ui.TrStrat_input, SIGNAL(valueChanged(double)), this, SLOT(UpdateRange()));
	connect(ui.ReStrat_input, SIGNAL(valueChanged(double)), this, SLOT(UpdateRange()));
	connect(ui.TrEnd_input, SIGNAL(valueChanged(double)), this, SLOT(UpdateRange()));
	connect(ui.ReEnd_input, SIGNAL(valueChanged(double)), this, SLOT(UpdateRange()));

	QRegExp Vlimit("4000|[0-3]{0,1}([0-9]{1,3}[\.][0-9]{0,3})");
	ui.tranLimitV_lineEdit->setValidator(new QRegExpValidator(Vlimit,this));
	ui.reflLimitV_lineEdit->setValidator(new QRegExpValidator(Vlimit, this));

	connect(&_cycleScanTimer, SIGNAL(timeout()), this, SLOT(cycleScan_Timeout()));

	ui.ProgramMode_stackedWidget->setCurrentIndex(0);
	connect(ui.ProgramMode_comboBox, SIGNAL(activated(int)), ui.ProgramMode_stackedWidget, SLOT(setCurrentIndex(int)));

	connect(&_TimerCH1, SIGNAL(timeout()), this, SLOT(CH1_Timeout()));
	connect(&_TimerCH2, SIGNAL(timeout()), this, SLOT(CH2_Timeout()));
	connect(&_TimerCH3, SIGNAL(timeout()), this, SLOT(CH3_Timeout()));
	connect(&_TimerCH4, SIGNAL(timeout()), this, SLOT(CH4_Timeout()));


	///test
		//为波形作图建立两个图层
	ui.PLOT_CH1->addGraph();
	ui.PLOT_CH2->addGraph();
	ui.PLOT_CH3->addGraph();
	ui.PLOT_CH4->addGraph();


	ui.PLOT_CH1->xAxis->setLabel("Time / min");
	ui.PLOT_CH1->yAxis->setLabel("Peak to peak Voltage / V");

	ui.PLOT_CH2->xAxis->setLabel("Time / min");
	ui.PLOT_CH2->yAxis->setLabel("Peak to peak Voltage / V");

	ui.PLOT_CH3->xAxis->setLabel("Time / min");
	ui.PLOT_CH3->yAxis->setLabel("Peak to peak Voltage / V");

	ui.PLOT_CH4->xAxis->setLabel("Time / min");
	ui.PLOT_CH4->yAxis->setLabel("Peak to peak Voltage / V");
	//赋予缩放属性
	ui.PLOT_CH1->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
	ui.PLOT_CH2->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
	ui.PLOT_CH3->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
	ui.PLOT_CH4->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);


	connect(ui.FunctionMode_comboBox, SIGNAL(activated(int)), ui.MyCustomDraw, SLOT(colorrange(int)));
	connect(ui.FunctionMode_comboBox, SIGNAL(activated(int)), ui.MyCustomDraw_2, SLOT(colorrange(int)));
	
}


ISEE_SLSCAN::~ISEE_SLSCAN()
{
	emit StopThreadTimer();
	_ATS_Module.stopAcquire();
	_Signal_Module.stopEmit();
	Datathread.quit();
	Datathread.wait();
	ClearAll();

	SaveScanPara();
	SaveSonicPara();
	Save4CHPara();
}




//模组模块

void ISEE_SLSCAN::module_construt()
{
	LoadScanPara();
	connect(&_MIDLayer, SIGNAL(connectStatus(int)), this, SLOT(Module_connect_status_changed(int)));
}


//信号模块
void ISEE_SLSCAN::Signal_construt()
{
	LoadSonicPara();
	//设置发射电压
	connect(ui.EmitVoltage_spinBox, SIGNAL(valueChanged(int)), this, SLOT(EmitVoltage_spinBox_Changed(int)));

	//设置重复周期
	connect(ui.RepeatPeriod_spinBox, SIGNAL(valueChanged(int)), this, SLOT(RepeatPeriod_spinBox_Changed(int)));

	//设置脉冲宽度
	connect(ui.PulseWidth_spinBox, SIGNAL(valueChanged(int)), this, SLOT(PulseWidth_spinBox_Changed(int)));

	//反射增益
	connect(ui.ReflectionGain_checkBox, SIGNAL(stateChanged(int)), &_Signal_Module, SLOT(setRefGain(int)));

	//透射增益
	connect(ui.TransmissionGain_checkBox, SIGNAL(stateChanged(int)),& _Signal_Module, SLOT(setTraGain(int)));

}







void ISEE_SLSCAN::on_Module_Connect_Button_clicked()    //模组连接按钮
{

	//切换一下以激活内部的控件
	ui.tabWidget->setCurrentIndex(1);

	ui.tabWidget->setCurrentIndex(0);

	_MIDLayer.TryToConnectWithIP(QString("192.168.3.250"));
	qDebug() << "Try to connect With IP";
	//_MIDLayer.TryToConnectWithIP(QString("10.14.96.171"));
}

void ISEE_SLSCAN::on_Module_Init_Button_clicked()  //模组初始化按钮
{
	_MIDLayer.InitMitsubishi();
}

void ISEE_SLSCAN::on_Force_Stop_Button_clicked()  //强制停止按钮
{
	if (ForcestopMark)
	{
		ForcestopMark = false;
		UnLockUI();
		ui.Force_Stop_Button->setText(tr("Stop"));
		_Signal_Module.setExtTrig(false);
		emit StartThreadTimer();
	}
	else
	{
		ForcestopMark = true;
		_MIDLayer.forceStop();
		emit StopRecording();

		if (_cycleScanTimer.isActive())
		{
			IsCycling = false;
			_cycleScanTimer.stop();
		}
		ui.Force_Stop_Button->setText(tr("Unlock"));
	}
}

void ISEE_SLSCAN::on_X_Plush_Button_clicked()
{
	_MIDLayer.setXSpeed(ui.X_move_speed_Input->value());
	_MIDLayer.moveX(ui.X_move_distance_Input->value());
	//getXposition();
}


void ISEE_SLSCAN::on_X_Minus_Button_clicked()
{
	_MIDLayer.setXSpeed(ui.X_move_speed_Input->value());
	_MIDLayer.moveX(-ui.X_move_distance_Input->value());
}

void ISEE_SLSCAN::on_Y_Plush_Button_clicked()
{
	_MIDLayer.setYSpeed(ui.Y_move_speed_Input->value());
	_MIDLayer.moveY(ui.Y_move_distance_Input->value());
}

void ISEE_SLSCAN::on_Y_Minus_Button_clicked()
{
	_MIDLayer.setYSpeed(ui.Y_move_speed_Input->value());
	_MIDLayer.moveY(-ui.Y_move_distance_Input->value());
}

void ISEE_SLSCAN::on_Set_zero_point_Button_clicked() //设零点按钮
{
	_MIDLayer.getposition();
	_scanPara.Xzero = _MIDLayer._Para.Xposition;
	_scanPara.Yzero = _MIDLayer._Para.Yposition;

	//QString XzeroStr = tr("X:");
	//XzeroStr.append(QString::number(_scanPara.Xzero));
	//ui.X_0_label->setText(XzeroStr);
	ui.X_0_spinBox->setValue(_scanPara.Xzero);
	//QString YzeroStr = tr("Y:");
	//YzeroStr.append(QString::number(_scanPara.Yzero));
	//ui.Y_0_label->setText(YzeroStr);
	ui.Y_0_spinBox->setValue(_scanPara.Yzero);
}

void ISEE_SLSCAN::on_Back_zero_point_Button_clicked() //回零点按钮
{
	_MIDLayer.setXSpeed(50);
	_MIDLayer.setYSpeed(50);
	_scanPara.Xzero = ui.X_0_spinBox->value();
	_scanPara.Yzero = ui.Y_0_spinBox->value();

	while(_MIDLayer.moveXposition(_scanPara.Xzero)!=1)         //移动x轴
	{ 
		My_qsleep(1000);	//等待1000ms
	}
	while(_MIDLayer.moveYposition(_scanPara.Yzero)!=1)		//移动y轴
	{
		My_qsleep(1000);	//等待1000ms
	}
}

void ISEE_SLSCAN::on_Back_origin_point_Button_clicked() //回原点按钮
{
	_MIDLayer.setXSpeed(50);
	_MIDLayer.setYSpeed(50);
	_MIDLayer.moveXposition(0);
	_MIDLayer.moveYposition(0);
}


void ISEE_SLSCAN::Module_connect_status_changed(int StatusNUM)
{
	if (StatusNUM == 1)
	{
		ui.Module_Connect_Status_label->setText("Movement Module Connected");
		ui.Module_Connect_Button->setStyleSheet("background:#98FB98"); //绿色
		ui.Module_Connect_Button->setEnabled(false);
	}
	else if (StatusNUM == 0)
	{
		ui.Module_Connect_Status_label->setText("ConnectBreak");
		ui.Module_Connect_Button->setStyleSheet("background:#EEEE00");//黄色
	}
	else if (StatusNUM == -1)
	{
		ui.Module_Connect_Status_label->setText("ConnectTimeOut");
		ui.Module_Connect_Button->setStyleSheet("background:#EEEE00");//黄色
	}
	else if (StatusNUM == -10)
	{
		ui.Module_Connect_Status_label->setText("ConnectFailed");
		ui.Module_Connect_Button->setStyleSheet("background:#EEEE00");//黄色
	}
}

void ISEE_SLSCAN::on_ATS_connect_button_clicked()      //超声连接按钮
{

	ui.ATS_connect_status_label->setText("Initializing...");
	_Signal_Module.scanport();
	_Signal_Module.openport();

	if (_Signal_Module.startEmit())
	{
		_Signal_Module.setAll(_sonicPara.EmitVoltage, _sonicPara.RepeatPeriod, _sonicPara.PulseWidth);

		
		_Signal_Module.setExtTrig(false);
		//_Signal_Module.setExtTrig(true);

		//_Signal_Module.setGain(true);
		_Signal_Module.setRefGain(_sonicPara.ReflectionGain);
		_Signal_Module.setTraGain(_sonicPara.TransmissionGain);
		
		My_qsleep(500);
		ui.ATS_connect_status_label->setText("Initializing...");
		
		_ATS_Module.SetInitPara(_sonicPara.samplesPerSecIndex, _sonicPara.TranSamplingVoltageRangeIndex, _sonicPara.RefSamplingVoltageRangeIndex);
		setSamples(_sonicPara.samplesPerSecIndex);
		_ATS_Module.ATS_Start();

		qDebug() << "button_clicked thread:" << QThread::currentThreadId();

		My_qsleep(500);
		_ATS_Module.moveToThread(&Datathread);
		//开启波形更新定时器
		connect(this, SIGNAL(StartThreadTimer()), &_ATS_Module, SLOT(StartBasicTimer()));
		//关闭波形更新定时器
		connect(this, SIGNAL(StopThreadTimer()), &_ATS_Module, SLOT(StopBasicTimer()));
		//平均
		connect(this, SIGNAL(setAvg(bool)), &_ATS_Module, SLOT(setAvg(bool)));
		//开始列扫描
		connect(this, SIGNAL(StartLineScan()), &_ATS_Module, SLOT(ScanLine()));
		//停止列扫描
		connect(this, SIGNAL(StopLineScan()), &_ATS_Module, SLOT(StopScanLine()), Qt::DirectConnection);
		//列扫描数据更新
		//connect(&_ATS_Module, SIGNAL(LineScanFinished()), this, SLOT(LineScanUpdata()));
		connect(&_ATS_Module, SIGNAL(LineScanFinished()), this, SLOT(LineScanUpdataSimple()));
		//采样电压范围
		connect(ui.Transmission_Sampling_voltageRange_comboBox, SIGNAL(currentIndexChanged(int)), &_ATS_Module, SLOT(setTransmission_SamplingVoltageRange(int)));
		connect(ui.Reflection_Sampling_voltageRange_comboBox, SIGNAL(currentIndexChanged(int)), &_ATS_Module, SLOT(setReflection_SamplingVoltageRange(int)));
		//采集卡采样频率
		connect(ui.SamplingFrq_comboBox, SIGNAL(activated(int)), &_ATS_Module, SLOT(setSamples(int)));
		//主进程采样频率
		connect(ui.SamplingFrq_comboBox, SIGNAL(activated(int)), this, SLOT(setSamples(int)));
		 

		
		//开启线程
		Datathread.start();

		emit setAvg(true);


		//_Signal_Module.setExtTrig(true);

		//抓取波形

		emit StartThreadTimer();
	


		//qDebug() << _ATS_Module.avg;
		ui.ATS_connect_status_label->setText("Ultrasonic Module Connected");
		ui.ATS_connect_button->setStyleSheet("background:#98FB98"); //绿色
		ui.ATS_connect_button->setEnabled(false);

		SetSonicPara(); // 连接成功，设置超声参数
	}
	else
	{
		ui.ATS_connect_status_label->setText("SignalStartFailed");
		ui.ATS_connect_button->setStyleSheet("background:#EEEE00");//黄色
		
	}
	
}


//文件储存路径
void ISEE_SLSCAN::on_SavePos_Button_clicked()
{
	QString file_path = ui.SavePos_lineEdit->text();
	//QFileInfo fi;//文件路径
	file_path = QFileDialog::getExistingDirectory(this, tr("Open Directory"), file_path);

	if (file_path.isEmpty())
	{

	}
	else
	{
		////_File_Module
		////qDebug()<<path;
		//QFileInfo FInfo = QFileInfo(path);
		//QString Dir = FInfo.path();
		////QString Name = FInfo.fileName();
		//QString Name2 = FInfo.baseName();
		////qDebug() << Dir;
		////qDebug() << Name;
		////qDebug() << Name2;
		//_File_Module.SetDir(Dir);
		//_File_Module.SetName(Name2);

		ui.SavePos_lineEdit->setText(file_path);
	}
}


////////////////////////////////////////////测试按钮！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
//void ISEE_SLSCAN::on_pushButton_clicked()
//{
//	_File_Module.Test();
//}



//更新示波器图像
void ISEE_SLSCAN::updataOSC(DataPacket _wavepacket)
{
	//qDebug() << "updataOSC thread:" << QThread::currentThreadId();
	QPen graphPen;
	QVector<double> xA(10000), yA(10000), xB(10000), yB(10000);

	double maxA = 0, maxB = 0, minA = 0, minB = 0;
	int MaxPA = 0, MinPA = 0, MaxPB = 0, MinPB = 0;

	for (int i = 0; i < 10000; i++)
	{
		xA[i] = i / _sonicPara.samplesPerSec * 1000000;
		yA[i] = _wavepacket.WaveA[i];
		if (i >= STA & i < ENDA)
		{
			if (maxA < yA[i])
			{
				maxA = yA[i];
				MaxPA = i;
			}

			if (minA > yA[i])
			{
				minA = yA[i];
				MinPA = i;
			}
		}

		xB[i] = i / _sonicPara.samplesPerSec * 1000000;
		yB[i] = _wavepacket.WaveB[i];

		if (i >= STB & i < ENDB)
		{
			if (maxB < yB[i])
			{
				maxB = yB[i];
				MaxPB = i;
			}

			if (minB > yB[i])
			{
				minB = yB[i];
				MinPB = i;
			}
		}
	}
	//FFZ更新
	ui.TrFFZ_label->setText(QString("PPV: %1 mV").arg((maxA - minA) * 1000));
	ui.ReFFZ_label->setText(QString("PPV: %1 mV").arg((maxB - minB) * 1000));

	graphPen.setColor(Qt::blue);

	ui.Transmission_Wave_Plot_Canvas->graph(0)->setPen(graphPen);
	ui.Transmission_Wave_Plot_Canvas->graph(0)->setData(xA, yA);
	ui.Transmission_Wave_Plot_Canvas->replot();

	ui.Reflaction_Wave_Plot_Canvas->graph(0)->setPen(graphPen);
	ui.Reflaction_Wave_Plot_Canvas->graph(0)->setData(xB, yB);
	ui.Reflaction_Wave_Plot_Canvas->replot();
	
}

//更新线性扫描图像
//void ISEE_SLSCAN::LineScanUpdata()
//{
//	int datanum = _ATS_Module.DataLine.count();
//	qDebug() << "Start proccese data";
//	ClearAll();
//
//	for (int i = 0; i < datanum; i++)
//	{
//		DataPacket tempPacket= Buffer2DataPacket(_ATS_Module.DataLine.at(i));
//		SaveLine(tempPacket);
//		//free(_ATS_Module.DataLine[i]);
//
//		double MaxA = 0;
//		double MinA = 0;
//		double MaxB = 0;
//		double MinB = 0;
//		int MaxPA = 0;
//		int MinPA = 0;
//		int MaxPB = 0;
//		int MinPB = 0;
//
//		for (int j = STA; j < ENDA; j++)
//		{
//			if (tempPacket.WaveA[j] > MaxA)
//			{
//				MaxA = tempPacket.WaveA[j];
//				MaxPA = j;
//			}
//			else if (tempPacket.WaveA[j] < MinA)
//			{
//				MinA = tempPacket.WaveA[j];
//				MinPA = j;
//			}
//		}
//		for (int j = STB; j < ENDB; j++)
//		{
//			if (tempPacket.WaveB[j] > MaxB)
//			{
//				MaxB = tempPacket.WaveB[j];
//				MaxPB = j;
//			}
//			else if (tempPacket.WaveB[j] < MinB)
//			{
//				MinB = tempPacket.WaveB[j];
//				MinPB = j;
//			}
//		}
//		FFZA.append(MaxA - MinA);
//		FFZB.append(MaxB - MinB);
//		MaxPosA.append(MaxPA);
//		MinPosA.append(MinPA);
//		MaxPosB.append(MaxPB);
//		MinPosB.append(MinPB);
//
//
//		qDebug() << "FFZA:" << FFZA.at(i) << " MaxPosA" << MaxPosA.at(i) << " MinPosA" << MinPosA.at(i);
//		qDebug() << "FFZB:" << FFZB.at(i) << " MaxPosB" << MaxPosB.at(i) << " MinPosB" << MinPosB.at(i);
//
//	}
//
//	qDebug() <<" FFZA Num:" << FFZA.count();
//
//	foreach(U16 * w, _ATS_Module.DataLine)
//	{
//		if (NULL != w) {
//			free(w);
//			w = NULL;
//		}
//	}
//	_ATS_Module.DataLine.clear();
//
//	//线扫做图
//	double TranMaxV = ui.tranLimitV_lineEdit->text().toDouble()/1000;
//	double ReflMaxV = ui.reflLimitV_lineEdit->text().toDouble() /1000;
//
//	ui.MyCustomDraw->PaintLine(FFZA, TranMaxV, LineNum);
//	ui.MyCustomDraw->repaint();
//
//
//	LineComplete = true;  //线扫作图完成
//	//_Signal_Module.setExtTrig(false);
//}


void ISEE_SLSCAN::LineScanUpdataSimple()
{
	//My_qsleep(100);
	int datanum = _ATS_Module.DataLine.count();
	qDebug() << "Start proccese data:"<< datanum;
	ClearAll();

	int _ystepNum = _scanPara.Yrange * 1.0 / _scanPara.Yprecision + 0.5;
	double stepdatanum = datanum * 1.0 / _ystepNum;
	double TranMaxV = ui.tranLimitV_lineEdit->text().toDouble() / 1000;
	double ReflMaxV = ui.reflLimitV_lineEdit->text().toDouble() / 1000;


	if (!ui.SavePicOnly_checkBox->isChecked())
	{
		//设置列标识
		_File_Module.SetLineNumMark(LineNum);
	}


	for (int i = 0; i < _ystepNum; i++)
	{
		//1962
		int k = i * stepdatanum + 0.5;
		//qDebug() << "k = " << k;

		DataPacket tempPacket = Buffer2DataPacketSimple(k, ((int)((i + 1) * stepdatanum + 0.5) - (int)(i * stepdatanum + 0.5)));

		double MaxA = 0;
		double MinA = 0;
		double MaxB = 0;
		double MinB = 0;
		int MaxPA = 0;
		int MinPA = 0;
		int MaxPB = 0;
		int MinPB = 0;

		for (int j = STA; j < ENDA; j++)
		{
			if (tempPacket.WaveA[j] > MaxA)
			{
				MaxA = tempPacket.WaveA[j];
				MaxPA = j;
			}
			else if (tempPacket.WaveA[j] < MinA)
			{
				MinA = tempPacket.WaveA[j];
				MinPA = j;
			}
		}

		for (int j = STB; j < ENDB; j++)
		{
			if (tempPacket.WaveB[j] > MaxB)
			{
				MaxB = tempPacket.WaveB[j];
				MaxPB = j;
			}
			else if (tempPacket.WaveB[j] < MinB)
			{
				MinB = tempPacket.WaveB[j];
				MinPB = j;
			}
		}

		if (MaxA - MinA < TranMaxV)
		{
			FFZA.append(MaxA - MinA);
		}
		else
		{
			FFZA.append(TranMaxV);
		}

		if (MaxB - MinB < ReflMaxV)
		{
			FFZB.append(MaxB - MinB);
		}
		else
		{
			FFZB.append(ReflMaxV);
		}

		MaxPosA.append(MaxPA);
	//	qDebug() << "MaxPA = " << MaxPA;
		MinPosA.append(MinPA);

		MaxPosB.append(MaxPB);
	//	qDebug() << "MaxPB = " << MaxPB;
		MinPosB.append(MinPB);

		//qDebug() << "FFZA:" << FFZA.at(i) << " MaxPosA" << MaxPosA.at(i) << " MinPosA" << MinPosA.at(i);
		//qDebug() << "FFZB:" << FFZB.at(i) << " MaxPosB" << MaxPosB.at(i) << " MinPosB" << MinPosB.at(i);

		//save tempPacket


		if (!ui.SavePicOnly_checkBox->isChecked())
		{
			//保存数据文件
			_File_Module.SaveData(tempPacket);
		}
	}

	//qDebug() << " FFZA Num:" << FFZA.count();

	foreach(U16 * w, _ATS_Module.DataLine)
	{
		if (NULL != w) {
			free(w);
			w = NULL;
		}
	}
	_ATS_Module.DataLine.clear();

	//线扫做图
	
	qDebug() << "Data proccese finished.";
	ui.MyCustomDraw->PaintLineSimple(FFZA, TranMaxV, LineNum);
	ui.MyCustomDraw->repaint();
	ui.MyCustomDraw_2->PaintLineSimple(FFZB, ReflMaxV, LineNum);
	ui.MyCustomDraw_2->repaint();
	LineComplete = true;  //线扫作图完成
	//_Signal_Module.setExtTrig(false);
}





DataPacket ISEE_SLSCAN::Buffer2DataPacket(U16* Buffer)
{
	DataPacket packet;
	// 输入电压范围
	double Transmission_inputRange_volts = _ATS_Module.Transmission_InputRangeIdToVolts();
	double Reflection_inputrange_volts = _ATS_Module.Reflection_InputRangeIdToVolts();


	// AlazarTech boards are calibrated as follows
	double codeZero = (1 << (_ATS_Module.bitsPerSample - 1)) - 0.5;
	double codeRange = (1 << (_ATS_Module.bitsPerSample - 1)) - 0.5;

	U32 samplesPerRecord = (_ATS_Module.preTriggerSamples + _ATS_Module.postTriggerSamples);

	//
	for (U32 sample = 0;
		(sample < 10000); sample++)
	{
		// Convert code to volts
		packet.WaveA[sample] = 0.;
		packet.WaveB[sample] = 0.;

		int sampleBitShift =
			(int)(8 * _ATS_Module.bytesPerSample - _ATS_Module.bitsPerSample + 0.5);


		if (true)
		{
			//
			for (U32 record = 0; (record < _ATS_Module.recordsPerBuffer); record++)
			{
				// samplesPerRecord* recordsPerBuffer
				//U16 sampleValue = ((U16*)Newesrbuffer)[ recordsPerBuffer * samplesPerRecord + record * samplesPerRecord + sample];
				U16 sampleAValue = Buffer[record * samplesPerRecord + sample];
				U16 sampleACode = sampleAValue >> sampleBitShift;

				U16 sampleBValue = Buffer[record * samplesPerRecord + samplesPerRecord * _ATS_Module.recordsPerBuffer + sample];

				U16 sampleBCode = sampleBValue >> sampleBitShift;

				packet.WaveA[sample] = packet.WaveA[sample] + Transmission_inputRange_volts *
					((double)(sampleACode - codeZero) / codeRange);

				packet.WaveB[sample] = packet.WaveB[sample] + Reflection_inputrange_volts *
					((double)(sampleBCode - codeZero) / codeRange);
			}
			packet.WaveA[sample] = packet.WaveA[sample] / _ATS_Module.recordsPerBuffer;
			packet.WaveB[sample] = packet.WaveB[sample] / _ATS_Module.recordsPerBuffer;

		}
	}
	packet.samplesPerSec = _sonicPara.samplesPerSec;

	//	emit OSCSIGNAL(_wavepacket);
	return packet;
}

DataPacket ISEE_SLSCAN::Buffer2DataPacketSimple(int NumStart, int NumLenth)
{

	DataPacket packet;

	//qDebug() << "NumStart = " << NumStart;
	//qDebug() << "NumLenth = " << NumLenth;


	// 输入电压范围
	double Transmission_inputRange_volts = _ATS_Module.Transmission_InputRangeIdToVolts();
	double Reflection_inputrange_volts = _ATS_Module.Reflection_InputRangeIdToVolts();

	// AlazarTech boards are calibrated as follows
	double codeZero = (1 << (_ATS_Module.bitsPerSample - 1)) - 0.5;
	double codeRange = (1 << (_ATS_Module.bitsPerSample - 1)) - 0.5;

	U32 samplesPerRecord = (_ATS_Module.preTriggerSamples + _ATS_Module.postTriggerSamples);


	// 波形数据初始化
	for (U32 sample = 0;
		(sample < 10000); sample++)
	{
		packet.WaveA[sample] = 0.;
		packet.WaveB[sample] = 0.;
	}

	int sampleBitShift =
			(int)(8 * _ATS_Module.bytesPerSample - _ATS_Module.bitsPerSample + 0.5);

	for (U32 record = 0; record < NumLenth; record++)       //依次取N行数据
	{
		U16* Buffer = _ATS_Module.DataLine.at(NumStart + record);

		for (U32 sample = 0;(sample < 10000); sample++)      //列除以个数求和
		{
			U16 sampleAValue = Buffer[sample]; 
			

			U16 sampleACode = sampleAValue >> sampleBitShift;

			U16 sampleBValue = Buffer[_ATS_Module.recordsPerBuffer * samplesPerRecord + sample];


			U16 sampleBCode = sampleBValue >> sampleBitShift;

			packet.WaveA[sample] = packet.WaveA[sample] + Transmission_inputRange_volts *
				((double)(sampleACode - codeZero) / codeRange) / NumLenth;

			packet.WaveB[sample] = packet.WaveB[sample] + Reflection_inputrange_volts *
				((double)(sampleBCode - codeZero) / codeRange) / NumLenth;
		}
	}

	packet.samplesPerSec = _sonicPara.samplesPerSec;

	//qDebug() << "Buffer2DataPacketSimple Finish";
	return packet;

}










void ISEE_SLSCAN::SaveLine(DataPacket)
{

}

//设置发射电压
void ISEE_SLSCAN::EmitVoltage_spinBox_Changed(int EmitVoltage)
{
	qDebug() << "EmitVoltage = " << EmitVoltage;
	_Signal_Module.setVotage(EmitVoltage);
}

//设置重复周期
void ISEE_SLSCAN::RepeatPeriod_spinBox_Changed(int RepeatPeriod)
{
	qDebug() << "RepeatPeriod = " << RepeatPeriod;
	_Signal_Module.setEmitPeriod(RepeatPeriod);
}

//设置脉冲宽度
void ISEE_SLSCAN::PulseWidth_spinBox_Changed(int PulseWidth)
{

	//当脉宽小于1000ns时，步进值是5ns,如果不是5ns的整数倍，会有误差。当大于1000ns时，步进值是20ns, 如果不是20ns的整数倍，会有误差。
	if (PulseWidth <= 1000)
	{
		PulseWidth = PulseWidth / 5 * 5;
	}
	else
	{
		PulseWidth = PulseWidth / 20 * 20;
	}
	int Frq = 1000000 / PulseWidth / 2; //脉宽对应的发射频率

	ui.EmitFrequency_lcdNumber->display(Frq);   //设置脉宽对应的发射频率的显示

	qDebug() << "PulseWidth = " << PulseWidth;

	_Signal_Module.setPulseWidth(PulseWidth);
}

//数据平均与否
void ISEE_SLSCAN::AVG_checkBox_Changed(int state)
{
	if (!state)
	{
		_ATS_Module.avg = false;
	}
	else
	{
		_ATS_Module.avg = true;
	}
}


//采样率设置
void ISEE_SLSCAN::setSamples(int SampleNum)
{
	_sonicPara.samplesPerSecIndex = SampleNum;
	switch (SampleNum)
	{
	case 0:
		_sonicPara.samplesPerSec = 500000000.0;
		break;
	case 1:

		_sonicPara.samplesPerSec = 250000000.0;  //250MHz
		break;
	case 2:
		_sonicPara.samplesPerSec = 100000000.0;  //100MHz
		break;
	case 3:
		_sonicPara.samplesPerSec = 50000000.0;  //50MHz
		break;
	case 4:
		_sonicPara.samplesPerSec = 20000000.0;  //20MHz
		break;
	case 5:
		_sonicPara.samplesPerSec = 10000000.0;  //10MHz
		break;
	default:
		break;
	}
}





//波形数据接收

//波形作图
/*
void ISEE_SLSCAN::wavePlot()
{
}
*/



void ISEE_SLSCAN::on_Start_Scan_Button_clicked()        //开始扫描
{
	LockUI();
	TimeforScan = QTime::currentTime(); //记录开始时间

	//更新采样范围
	UpdateRange();

	//if (!_MIDLayer.getposition()) 
	//{
	//	qDebug() << "Failed to aquire the Current Position";
	//	return;
	//}
	on_Set_zero_point_Button_clicked();  //主动定零点

	//更新扫描参数
	_scanPara.Xposition = _MIDLayer._Para.Xposition;
	_scanPara.Yposition = _MIDLayer._Para.Yposition;

	_scanPara.Xrange = ui.X_Scan_Range_Input->value() * 10;
	_scanPara.Yrange = ui.Y_Scan_Range_Input->value() * 10;

	_scanPara.Xspeed = ui.X_move_speed_Input->value();

	_scanPara.Yspeed = ui.Y_move_speed_Input->value();

	_scanPara.Xprecision = ui.X_Scan_Precision_Input->value() * 10;
	_scanPara.Yprecision = ui.Y_Scan_Precision_Input->value() * 10;


	
	if (!OverrideCheck())
	{
		UnLockUI();
		return;
	}

	//创建数据文件
	if (!ui.SavePicOnly_checkBox->isChecked()) 
	{
		CreateDataFile();
	}

	//ScanComplete = false;

	int err = 0;
	int BadErr = 0;

	while (_MIDLayer.checkavailable() != 1)         //判断模组是否准备好了，没准备好就一直等待
	{
		qApp->processEvents();//防止程序阻塞

	}

	if (ForcestopMark)
	{
		return;
	}

	err = _MIDLayer.getposition();   //更新当前x、y坐标 

	//调试信息，正式程序发布时删除
	//if (err) { qDebug() << "x=" << _MIDLayer._Para.Xposition << ";y=" << _MIDLayer._Para.Yposition << endl; } else { qDebug() << "初始位置更新失败" << endl; }




	//设置x y轴运动速度
	_MIDLayer.setXSpeed(_scanPara.Xspeed);
	_MIDLayer.setYSpeed(_scanPara.Yspeed);

	//画布初始化
	ui.MyCustomDraw->SetPara(_scanPara);
	ui.MyCustomDraw->InitDraw();
	ui.MyCustomDraw_2->SetPara(_scanPara);
	ui.MyCustomDraw_2->InitDraw();

	//开始执行扫描
	//x y轴总步进数
	int xStepNum = _scanPara.Xrange * 1.0 / _scanPara.Xprecision + 0.5;
	int yStepNum = _scanPara.Yrange * 1.0 / _scanPara.Yprecision + 0.5;


	qDebug() << "xStepNum = " << xStepNum << endl;
	

	//进入线扫模式
	_Signal_Module.setExtTrig(true);

	for (int i = 0;i< xStepNum; i++)
	{
		//强制停止
		if (ForcestopMark)
		{
			return;
		}

		BadErr = 0;
		//移动x轴/////////////////////////////////////////////////////
		if (i != 0)
		{
			err = _MIDLayer.setXnum(0);  //x轴运动次数清零
			qDebug() << "clear x movement" << err ;

			qDebug() << "The " << i <<"cycle,attempt move X";
			while (_MIDLayer.moveXposition(_scanPara.Xposition + i* _scanPara .Xprecision)!= 1)    //尝试发送x轴移动指令直到成功
			{
				BadErr = _MIDLayer.checkLimiterStatus();  //检测是否是由于触碰到限位开关导致轴无法移动
				if (BadErr>0)
				{
					qDebug() << "限位开关被触碰，错误代码" << BadErr;
					///////////////////////////////////////////////////////////////////错误处理  待写
					break;
				}

				My_qsleep(200);	//等待200ms
			}
			qDebug() << "send Xmove command succeed" << endl;

			while (_MIDLayer.getXnum() == 0)   //查询模组是否开始移动
			{
				My_qsleep(50);  //等待50ms
			}

			qDebug() << "x start to move" << endl;

			while (_MIDLayer.checkXavailable() != 1)     //查询模组移动是否结束
			{
				My_qsleep(50);  //等待50ms
			}


			qDebug() << "Xmove finished" << endl;
		}

		//强制停止
		if (ForcestopMark)
		{
			return;
		}

		//移动y轴/////////////////////////////////////////////////////
		err = _MIDLayer.setYnum(0);  //y轴运动次数清零
		//isScandata = false; //扫描数据的更新判据归零

		qDebug() << "clear y movement" << err << endl;

		My_qsleep(50);



		LineComplete = false;
		emit StartLineScan(); /////采集卡线扫开启
		LineNum = i;      //第i列扫描

		if(i%2==0)     //y轴运动方向判定
		{
			qDebug() << "attempt ypositive move" << endl;

			while(_MIDLayer.moveYposition(_scanPara.Yposition + _scanPara.Yrange) != 1)    //尝试发送y轴移动指令直到成功
			{
				BadErr = _MIDLayer.checkLimiterStatus();  //检测是否是由于触碰到限位开关导致轴无法移动
				if (BadErr>0)
				{
					qDebug() << "限位开关被触碰，错误代码" << BadErr << endl;
					///////////////////////////////////////////////////////////////////错误处理  待写
					break;
				}

				My_qsleep(50);	//等待50ms
			}
		}
		else											//y轴负向运动
		{
			qDebug() << "attempt ynegative move" << endl;

			while (_MIDLayer.moveYposition(_scanPara.Yposition) != 1)    //尝试发送y轴移动指令直到成功
			{
				BadErr = _MIDLayer.checkLimiterStatus();  //检测是否是由于触碰到限位开关导致轴无法移动
				if (BadErr>0)
				{
					qDebug() << "限位开关被触碰，错误代码" << BadErr << endl;
					///////////////////////////////////////////////////////////////////错误处理  待写
					break;
				}

				My_qsleep(50);	//等待50ms
			}
		}

		qDebug() << "send Ymove command succeed" << endl;

		while (_MIDLayer.getYnum() == 0)   //反复查询模组是否开始移动
		{
			//My_qsleep(5);  //等待5ms
			My_qsleep(10);  //等待10ms
		}
		qDebug() << "y start to move" << endl;

		//强制停止
		if (ForcestopMark)
		{
			return;
		}

		//模组开始移动
		if ((100 * (_scanPara.Yrange / _scanPara.Yspeed) - 1000) > 100)
		{
			My_qsleep(100 * (_scanPara.Yrange / _scanPara.Yspeed) - 1000);
		}
		else
		{
			My_qsleep(50);
		}


		while (_MIDLayer.checkYavailable() != 1)     //查询模组移动是否结束
		{
			My_qsleep(50);  //等待5ms
		}
		qDebug() << "y move finished" << endl;

		//单列采集结束   //这里可能有bug
		//if (_ATS_Module.StopScanLine())
		//{
		//	qDebug() << QString("_ATSstop succeed");
		//}
		_ATS_Module.StopScanLine();
		while (_ATS_Module.LineScanning)   //加入停止是否成功的检查
		{
			qDebug() << "Try to stop LineScanning";
			_ATS_Module.StopScanLine();
			My_qsleep(100);  //等待100ms
		}
		

		//判断数据处理是否结束
		while (!LineComplete)
		{
			qDebug() << "DataProcess not ready yet.";
			////if()                        ADD STOP Here

			My_qsleep(50);  //等待50ms 再次询问
			//qApp->processEvents();//防止程序阻塞
		}
		qDebug() << "Colums finished";
	}


	//保存图片
	SaveTRPic();
	////回到正常模式
	_Signal_Module.setExtTrig(false);
	emit StartThreadTimer();
	


	//模组返回零点
	on_Back_zero_point_Button_clicked();

	My_qsleep(50);  //等待50ms
	while (_MIDLayer.checkXavailable() != 1| _MIDLayer.checkYavailable() != 1)     //查询模组移动是否结束
	{
		My_qsleep(50);  //等待50ms
	}

	int Time = TimeforScan.secsTo(QTime::currentTime());
	QString ScanTimer = "Scan Time: " + QString::number(Time) + " seconds";
	ui.ScanTimer_label->setText(ScanTimer);

	if (!IsCycling)
	{
		UnLockUI();
	}
	
}

void ISEE_SLSCAN::on_Cycle_Scan_Button_clicked()  //循环扫描按钮
{

	//循环时间间隔
	int Interval_Time = ui.Cycle_Scan_Interval_Input->value();
	//剩余循环次数
	_restcycleNum = ui.Cycle_Scan_Interval_Times_Input->value();
	IsCycling = true;
	_cycleScanTimer.start(Interval_Time * 1000);

	if(_cycleScanTimer.isActive())
	{
		if (_restcycleNum != 0)
		{
			//当前循环次数初始化
			_cycleNum = 0;


			//强制停止
			if (ForcestopMark)
			{
				IsCycling = false;
				CyclingFinished(2);
				return;
			}

			//循环开始
			cycleScan_Timeout(); //主动开始第一圈的循环
		}
	}
	else
	{


	}
}



void ISEE_SLSCAN::cycleScan_Timeout()   //循环扫描实现
{
	ui.CurrentCycleNum_label->setText(QString("Cycle #:%1").arg(_cycleNum+1));

	if (_restcycleNum == 0)
	{
		_cycleScanTimer.stop(); //循环结束
		_cycleNum = 0;
		IsCycling = false;
		UnLockUI();
	}
	else if(_restcycleNum == 1) //最后一圈
	{
		_cycleScanTimer.stop(); //循环结束

		_restcycleNum = _restcycleNum - 1;
		_cycleNum = _cycleNum + 1;

		qDebug() << "开始第" << _cycleNum << "圈扫描";

		//强制停止
		if (ForcestopMark)
		{
			_cycleScanTimer.stop(); //循环结束
			_cycleNum = 0;
			CyclingFinished(2);
			return;
		}

		//扫描
		on_Start_Scan_Button_clicked();
		My_qsleep(100);

		_cycleNum = 0;
		IsCycling = false;
		CyclingFinished(1);
		UnLockUI();
	}
	else
	{
		_restcycleNum = _restcycleNum - 1;
		_cycleNum = _cycleNum + 1;

		qDebug() << "开始第"<< _cycleNum <<"圈扫描";

		//强制停止
		if (ForcestopMark)
		{
			_cycleScanTimer.stop(); //循环结束
			_cycleNum = 0;
			IsCycling = false;
			CyclingFinished(2);
			return;
		}

		//扫描
		on_Start_Scan_Button_clicked();
		My_qsleep(100);

		//强制停止
		if (ForcestopMark)
		{
			_cycleScanTimer.stop(); //循环结束
			_cycleNum = 0;
			IsCycling = false;
			CyclingFinished(2);
			return;
		}

	}


}

void ISEE_SLSCAN::CyclingFinished(int N)
{

}

void ISEE_SLSCAN::UpdateRange()
{
	_sonicPara.TranStratTime = ui.TrStrat_input->value();
	_sonicPara.TranEndTime = ui.TrEnd_input->value();

	_sonicPara.RefStartTime = ui.ReStrat_input->value();
	_sonicPara.RefEndTime = ui.ReEnd_input->value();

	//double sta = ui.TrStrat_input->value();
	//double enda = ui.TrEnd_input->value();
	//double stb = ui.ReStrat_input->value();
	//double endb = ui.ReEnd_input->value();

	if (_sonicPara.TranEndTime <= _sonicPara.TranStratTime)
	{
		STA = 0;
		ENDA = 10000;
	}
	else
	{
		STA = _sonicPara.TranStratTime * _sonicPara.samplesPerSec / 1000000;
		ENDA = _sonicPara.TranEndTime * _sonicPara.samplesPerSec / 1000000;
		if (STA >= 10000)
		{
			STA = 0;
		}
		if (ENDA > 10000)
		{
			ENDA = 10000;
		}
	}

	if (_sonicPara.RefEndTime <= _sonicPara.RefStartTime)
	{
		STB = 0;
		ENDB = 10000;
	}
	else
	{
		STB = _sonicPara.RefStartTime * _sonicPara.samplesPerSec / 1000000;
		ENDB = _sonicPara.RefEndTime * _sonicPara.samplesPerSec / 1000000;
		if (STB >= 10000)
		{
			STB = 0;
		}
		if (ENDB > 10000)
		{
			ENDB = 10000;
		}
	}

}

void ISEE_SLSCAN::UpdataFFZ()
{

}


void ISEE_SLSCAN::ClearAll()
{
	FFZA.clear();
	FFZB.clear();
	MaxPosA.clear(); 
	MinPosA.clear();
	MaxPosB.clear();
	MinPosB.clear();
}



void ISEE_SLSCAN::on_Save_Image_Button_clicked()   //扫描图片保存按钮
{
	QString file_dir;
	//QFileInfo fi;//文件路径
	file_dir = QFileDialog::getExistingDirectory(this, tr("Open Directory"));

	//file_full = QFileDialog::getSaveFileName(this, tr("Save File"), "./SaveImage.png", tr("Images (*.png)"));
	if (!file_dir.isNull())
	{
		//qDebug() << "Save dir:" << file_dir;
		//ui.MyCustomDraw->SaveCanvas(file_full);
		QString Transmission_dir;
		Transmission_dir = file_dir + "\\TransmissionImage.png";
		QString Reflection_dir;
		Reflection_dir = file_dir + "\\ReflectionImage.png";
		qDebug() << Transmission_dir;
		qDebug() << Reflection_dir;

		ui.MyCustomDraw->SaveCanvas(Transmission_dir);
		ui.MyCustomDraw_2->SaveCanvas(Reflection_dir);
	}
	else
	{

		//点的是取消
	}
}


void ISEE_SLSCAN::on_Save_Image_Button_2_clicked()   //透射波形保存按钮
{
	QString file_full;
	QFileInfo fi;//文件路径
	file_full = QFileDialog::getSaveFileName(this, tr("Save File"), "./TransmissionWave.png", tr("Images (*.png)"));
	if (!file_full.isNull())
	{
		qDebug() << "Save dir:" << file_full;
		ui.Transmission_Wave_Plot_Canvas->savePng(file_full);
	}
	else
	{

		//点的是取消
	}
}

void ISEE_SLSCAN::on_Save_Image_Button_3_clicked()   //反射波形保存按钮
{
	QString file_full;
	QFileInfo fi;//文件路径
	file_full = QFileDialog::getSaveFileName(this, tr("Save File"), "./ReflectionWave.png", tr("Images (*.png)"));
	if (!file_full.isNull())
	{
		qDebug() << "Save dir:" << file_full;
		ui.Reflaction_Wave_Plot_Canvas->savePng(file_full);
	}
	else
	{

		//点的是取消
	}
}

void ISEE_SLSCAN::SaveTRPic()
{
	QString Dir = ui.SavePos_lineEdit->text();
	QString Name = ui.FileName_lineEdit->text();

	if (_cycleNum > 0)
	{
		Name.append('_');
		Name.append(QString::number(_cycleNum));
	}
	QString Transmission_dir;
	//Transmission_dir = Dir+"\\" + Name + "_Tr.png";
	QString Reflection_dir;
	//Reflection_dir = Dir+"\\" + Name + "_Re.png";
	if (Dir.endsWith("/"))
	{
		Transmission_dir = Dir + Name + QString("_Tr.png");
		Reflection_dir = Dir + Name + QString("_Re.png");

	}
	else
	{
		Transmission_dir = Dir + QString("/") + Name + QString("_Tr.png");
		Reflection_dir = Dir + QString("/") + Name + QString("_Re.png");
	}
	ui.MyCustomDraw->SaveCanvas(Transmission_dir);
	ui.MyCustomDraw_2->SaveCanvas(Reflection_dir);
}

//void ISEE_SLSCAN::on_savetwave_Button_clicked()   //图片保存按钮
//{
//
//}

//创建数据文件
void ISEE_SLSCAN::CreateDataFile()
{
	QString Dir = ui.SavePos_lineEdit->text();
	QString Name = ui.FileName_lineEdit->text();

	if (_cycleNum > 0)
	{
		Name.append('_');
		Name.append(QString::number(_cycleNum));
		_File_Module.head_.TimePeriod = ui.Cycle_Scan_Interval_Input->value();
	}
	else
	{
		_File_Module.head_.TimePeriod = -1;
	}

	_File_Module.SetDir(Dir);
	_File_Module.SetName(Name);


	_File_Module.head_.DataVersion = 1.0;
	_File_Module.head_.DataMode = 'a';


	//_File_Module.SetEndTime();

	//_File_Module.head_.StartTime;
	//_File_Module.head_.EndTime;

	_File_Module.head_.Xposition = _scanPara.Xposition;
	_File_Module.head_.Yposition = _scanPara.Yposition;
	_File_Module.head_.Xrange = _scanPara.Xrange;
	_File_Module.head_.Yrange = _scanPara.Yrange;
	_File_Module.head_.Xprecision = _scanPara.Xprecision;
	_File_Module.head_.Yprecision = _scanPara.Yprecision;
	_File_Module.head_.Xspeed = _scanPara.Xspeed;
	_File_Module.head_.Yspeed = _scanPara.Yspeed;

	_File_Module.head_.EmitVoltage = ui.EmitVoltage_spinBox->value();
	_File_Module.head_.RepeatPeriod = ui.RepeatPeriod_spinBox->value();
	_File_Module.head_.PulseWidth = ui.PulseWidth_spinBox->value();
	_File_Module.head_.SamplingFrequency = _sonicPara.samplesPerSec;
	_File_Module.head_.SamplingNum = 10000;


	_sonicPara.TranStratTime = ui.TrStrat_input->value();
	_sonicPara.TranEndTime = ui.TrEnd_input->value();

	_sonicPara.RefStartTime = ui.ReStrat_input->value();
	_sonicPara.RefEndTime = ui.ReEnd_input->value();

	_File_Module.head_.TranMaxV = ui.tranLimitV_lineEdit->text().toDouble();
	_File_Module.head_.ReflMaxV = ui.reflLimitV_lineEdit->text().toDouble();

	_File_Module.head_.TransmissionGain = ui.TransmissionGain_checkBox->isChecked();
	_File_Module.head_.ReflectionGain = ui.ReflectionGain_checkBox->isChecked();


	//正式创建数据文件
	_File_Module.CreateDataFile();
}

bool ISEE_SLSCAN::CreateDataFileForCH(int ch)
{
	QString Path;
	switch (ch)
	{
	case 1:
		Path = ui.Savepath_CH1_lineEdit->text();
		_File_Module.head_.Xposition = ui.XCH1_spinBox->value();
		_File_Module.head_.Yposition = ui.YCH1_spinBox->value();
		_sonicPara.TranStratTime = ui.TrStratCH1_input->value();
		_sonicPara.TranEndTime = ui.TrEndCH1_input->value();
		break;
	case 2:
		Path = ui.Savepath_CH2_lineEdit->text();
		_File_Module.head_.Xposition = ui.XCH2_spinBox->value();
		_File_Module.head_.Yposition = ui.YCH2_spinBox->value();
		_sonicPara.TranStratTime = ui.TrStratCH2_input->value();
		_sonicPara.TranEndTime = ui.TrEndCH2_input->value();
		break;
	case 3:
		Path = ui.Savepath_CH3_lineEdit->text();
		_File_Module.head_.Xposition = ui.XCH3_spinBox->value();
		_File_Module.head_.Yposition = ui.YCH3_spinBox->value();
		_sonicPara.TranStratTime = ui.TrStratCH3_input->value();
		_sonicPara.TranEndTime = ui.TrEndCH3_input->value();
		break;
	case 4:
		Path = ui.Savepath_CH4_lineEdit->text();
		_File_Module.head_.Xposition = ui.XCH4_spinBox->value();
		_File_Module.head_.Yposition = ui.YCH4_spinBox->value();
		_sonicPara.TranStratTime = ui.TrStratCH4_input->value();
		_sonicPara.TranEndTime = ui.TrEndCH4_input->value();
		break;
	default:
		return false;
	}

	QFileInfo fi(Path);
	//QString file_suffix = fi.suffix();

	QString Dir = fi.absolutePath();
	QString Name = fi.baseName();


	_File_Module.SetDir(Dir);
	_File_Module.SetName(Name);


	_File_Module.head_.DataVersion = 1.0;
	_File_Module.head_.DataMode = 'b';


	_File_Module.head_.Xrange = 0;
	_File_Module.head_.Yrange = 0;
	_File_Module.head_.Xprecision = 0;
	_File_Module.head_.Yprecision = 0;
	_File_Module.head_.Xspeed = 0;
	_File_Module.head_.Yspeed = 0;

	_File_Module.head_.EmitVoltage = ui.EmitVoltage_spinBox->value();
	_File_Module.head_.RepeatPeriod = ui.RepeatPeriod_spinBox->value();
	_File_Module.head_.PulseWidth = ui.PulseWidth_spinBox->value();
	_File_Module.head_.SamplingFrequency = _sonicPara.samplesPerSec;
	_File_Module.head_.SamplingNum = 10000;

	//_sonicPara.RefStartTime = ui.ReStrat_input->value();
	//_sonicPara.RefEndTime = ui.ReEnd_input->value();

	_File_Module.head_.TranMaxV = 0;
	_File_Module.head_.ReflMaxV = 0;

	_File_Module.head_.TransmissionGain = ui.TransmissionGain_checkBox->isChecked();
	_File_Module.head_.ReflectionGain = ui.ReflectionGain_checkBox->isChecked();

	//正式创建数据文件
	_File_Module.CreateDataFile();

	return true;
}





bool ISEE_SLSCAN::OverrideCheck() //检查文件是否存在，提醒是否覆盖文件
{
	QString Dir = ui.SavePos_lineEdit->text();
	QString Name = ui.FileName_lineEdit->text();

	if (_cycleNum > 0)
	{
		Name.append('_');
		Name.append(QString::number(_cycleNum));
	}

	QString FilePath;
	QString Transmission_dir;
	QString Reflection_dir;

	if (Dir.endsWith("/"))
	{
		FilePath = Dir + Name + QString(".ISEE");
		Transmission_dir = Dir + Name + QString("_Tr.png");
		Reflection_dir = Dir + Name + QString("_Rr.png");

	}
	else
	{
		FilePath = Dir + QString("/") + Name + QString(".ISEE");
		Transmission_dir = Dir + QString("/") + Name + QString("_Te.png");
		Reflection_dir = Dir + QString("/") + Name + QString("_Re.png");
	}

	if (QFileInfo::exists(FilePath)| QFileInfo::exists(Transmission_dir)| QFileInfo::exists(Reflection_dir))
	{
		if (QMessageBox::warning(NULL, QString("Override Warning"), QString("The Data file is exist,do you want to override?"), QMessageBox::Yes, QMessageBox::Cancel)== QMessageBox::Cancel)
		{
			return false;
		}
	}



	return true;
}



void ISEE_SLSCAN::SaveScanPara()
{
	_scanPara.Xposition = ui.X_move_distance_Input->value();
	_scanPara.Yposition = ui.Y_move_distance_Input->value();
	_scanPara.Xrange = ui.X_Scan_Range_Input->value();
	_scanPara.Yrange = ui.Y_Scan_Range_Input->value();
	_scanPara.Xprecision = ui.X_Scan_Precision_Input->value() * 10;
	_scanPara.Yprecision = ui.Y_Scan_Precision_Input->value() * 10;
	_scanPara.Xspeed = ui.X_move_speed_Input->value();
	_scanPara.Yspeed = ui.Y_move_speed_Input->value();


	QSettings* configIniWrite = new QSettings("ScanPara.ini", QSettings::IniFormat);
	//向ini文件中写入内容,setValue函数的两个参数是键值对
	//向ini文件的第一个节写入内容,ip节下的第一个参数
	configIniWrite->setValue("/ScanPara/Xposition", _scanPara.Xposition);//X绝对位置
	configIniWrite->setValue("/ScanPara/Yposition", _scanPara.Yposition);//Y绝对位置
	configIniWrite->setValue("/ScanPara/Xrange", _scanPara.Xrange);//X扫描范围
	configIniWrite->setValue("/ScanPara/Yrange", _scanPara.Yrange);//Y扫描范围
	configIniWrite->setValue("/ScanPara/Xprecision", _scanPara.Xprecision);//X步进
	configIniWrite->setValue("/ScanPara/Yprecision", _scanPara.Yprecision);//Y步进
	configIniWrite->setValue("/ScanPara/Xspeed", _scanPara.Xspeed);//X速度
	configIniWrite->setValue("/ScanPara/Yspeed", _scanPara.Yspeed);//Y速度
	configIniWrite->setValue("/ScanPara/Xzero", _scanPara.Xzero);//X零点
	configIniWrite->setValue("/ScanPara/Yzero", _scanPara.Yzero);//Y零点
	delete configIniWrite;
}

void ISEE_SLSCAN::SaveSonicPara()
{
	_sonicPara.samplesPerSecIndex = ui.SamplingFrq_comboBox->currentIndex();
	//samplesPerSec在界面上根据samplesPerSecIndex的值设定
	//_sonicPara.samplesPerSec = samplesPerSec;
	_sonicPara.AverageRate = ui.Average_rate_input->value();
	_sonicPara.triggerDelay_sec = ui.Delay_time_input->value();
	_sonicPara.TranTrace = ui.TransmissionTrace_checkBox->isChecked();
	_sonicPara.RefTrace = ui.ReflectionTrace_checkBox->isChecked();
	_sonicPara.TranSamplingVoltageRangeIndex = ui.Transmission_Sampling_voltageRange_comboBox->currentIndex();
	_sonicPara.RefSamplingVoltageRangeIndex = ui.Reflection_Sampling_voltageRange_comboBox->currentIndex();
	_sonicPara.TranStratTime = ui.TrStrat_input->value();
	_sonicPara.RefStartTime = ui.ReStrat_input->value();
	_sonicPara.TranEndTime = ui.TrEnd_input->value();
	_sonicPara.RefEndTime = ui.ReEnd_input->value();
	_sonicPara.TranMaxV = ui.tranLimitV_lineEdit->text().toDouble();
	_sonicPara.ReflMaxV = ui.reflLimitV_lineEdit->text().toDouble();

	_sonicPara.EmitVoltage = ui.EmitVoltage_spinBox->value();
	_sonicPara.RepeatPeriod = ui.RepeatPeriod_spinBox->value();
	_sonicPara.PulseWidth = ui.PulseWidth_spinBox->value();
	_sonicPara.TransmissionGain = ui.TransmissionGain_checkBox->isChecked();
	_sonicPara.ReflectionGain = ui.ReflectionGain_checkBox->isChecked();

	QSettings* configIniWrite = new QSettings("SonicPara.ini", QSettings::IniFormat);

	//向ini文件的第一个节写入内容,ip节下的第一个参数
	configIniWrite->setValue("/SonicPara/samplesPerSecIndex", _sonicPara.samplesPerSecIndex);//采样率标号
	configIniWrite->setValue("/SonicPara/samplesPerSec", _sonicPara.samplesPerSec);//采样率
	configIniWrite->setValue("/SonicPara/AverageRate", _sonicPara.AverageRate);//平均率
	configIniWrite->setValue("/SonicPara/triggerDelay_sec", _sonicPara.triggerDelay_sec);//采样延迟
	configIniWrite->setValue("/SonicPara/TranTrace", _sonicPara.TranTrace);//透射信号追踪
	configIniWrite->setValue("/SonicPara/RefTrace", _sonicPara.RefTrace); //反射信号追踪
	configIniWrite->setValue("/SonicPara/TranSamplingVoltageRangeIndex", _sonicPara.TranSamplingVoltageRangeIndex); //透射信号采样电压范围
	configIniWrite->setValue("/SonicPara/RefSamplingVoltageRangeIndex", _sonicPara.RefSamplingVoltageRangeIndex); //反射信号采样电压范围
	configIniWrite->setValue("/SonicPara/TranStratTime", _sonicPara.TranStratTime); //透射信号闸门开始时间
	configIniWrite->setValue("/SonicPara/RefStartTime", _sonicPara.RefStartTime); //反射信号闸门开始时间
	configIniWrite->setValue("/SonicPara/TranEndTime", _sonicPara.TranEndTime); //透射信号闸门截止时间
	configIniWrite->setValue("/SonicPara/RefEndTime", _sonicPara.RefEndTime); //反射信号闸门截止时间
	configIniWrite->setValue("/SonicPara/TranMaxV", _sonicPara.TranMaxV); //透射信号上限电压
	configIniWrite->setValue("/SonicPara/ReflMaxV", _sonicPara.ReflMaxV); //反射信号上限电压

	configIniWrite->setValue("/SonicPara/EmitVoltage", _sonicPara.EmitVoltage);//发射电压
	configIniWrite->setValue("/SonicPara/RepeatPeriod", _sonicPara.RepeatPeriod);//重复周期
	configIniWrite->setValue("/SonicPara/PulseWidth", _sonicPara.PulseWidth);//脉冲宽度
	configIniWrite->setValue("/SonicPara/TransmissionGain", _sonicPara.TransmissionGain); //透射信号增益
	configIniWrite->setValue("/SonicPara/ReflectionGain", _sonicPara.ReflectionGain); //反射信号增益
	delete configIniWrite;
}
void ISEE_SLSCAN::Save4CHPara()
{
	QSettings* configIniWrite = new QSettings("Save4CHPara.ini", QSettings::IniFormat);
	//向ini文件的第一个节写入内容,ip节下的第一个参数
	configIniWrite->setValue("/CH1/TrStratCH1_input", ui.TrStratCH1_input->value());//
	configIniWrite->setValue("/CH1/TrEndCH1_input", ui.TrEndCH1_input->value());//
	configIniWrite->setValue("/CH1/XCH1_spinBox", ui.XCH1_spinBox->value());//
	configIniWrite->setValue("/CH1/YCH1_spinBox", ui.YCH1_spinBox->value());//
	configIniWrite->setValue("/CH1/TimeInval_CH1_Input", ui.TimeInval_CH1_Input->value());//
	configIniWrite->setValue("/CH1/RepeatNum_CH1_Input", ui.RepeatNum_CH1_Input->value()); //

	configIniWrite->setValue("/CH2/TrStratCH2_input", ui.TrStratCH2_input->value());//
	configIniWrite->setValue("/CH2/TrEndCH2_input", ui.TrEndCH2_input->value());//
	configIniWrite->setValue("/CH2/XCH2_spinBox", ui.XCH2_spinBox->value());//
	configIniWrite->setValue("/CH2/YCH2_spinBox", ui.YCH2_spinBox->value());//
	configIniWrite->setValue("/CH2/TimeInval_CH2_Input", ui.TimeInval_CH2_Input->value());//
	configIniWrite->setValue("/CH2/RepeatNum_CH2_Input", ui.RepeatNum_CH2_Input->value()); //

	configIniWrite->setValue("/CH3/TrStratCH3_input", ui.TrStratCH3_input->value());//
	configIniWrite->setValue("/CH3/TrEndCH3_input", ui.TrEndCH3_input->value());//
	configIniWrite->setValue("/CH3/XCH3_spinBox", ui.XCH3_spinBox->value());//
	configIniWrite->setValue("/CH3/YCH3_spinBox", ui.YCH3_spinBox->value());//
	configIniWrite->setValue("/CH3/TimeInval_CH3_Input", ui.TimeInval_CH3_Input->value());//
	configIniWrite->setValue("/CH3/RepeatNum_CH3_Input", ui.RepeatNum_CH3_Input->value()); //

	configIniWrite->setValue("/CH4/TrStratCH4_input", ui.TrStratCH4_input->value());//
	configIniWrite->setValue("/CH4/TrEndCH4_input", ui.TrEndCH4_input->value());//
	configIniWrite->setValue("/CH4/XCH4_spinBox", ui.XCH4_spinBox->value());//
	configIniWrite->setValue("/CH4/YCH4_spinBox", ui.YCH4_spinBox->value());//
	configIniWrite->setValue("/CH4/TimeInval_CH4_Input", ui.TimeInval_CH4_Input->value());//
	configIniWrite->setValue("/CH4/RepeatNum_CH4_Input", ui.RepeatNum_CH4_Input->value()); //

	delete configIniWrite;
}

void ISEE_SLSCAN::Load4CHPara()
{
	if (QFileInfo("Save4CHPara.ini").isFile())
	{
		QSettings* configIniRead = new QSettings("Save4CHPara.ini", QSettings::IniFormat);
		ui.TrStratCH1_input->setValue(configIniRead->value("/CH1/TrStratCH1_input").toDouble());
		ui.TrEndCH1_input->setValue(configIniRead->value("/CH1/TrEndCH1_input").toDouble());
		ui.XCH1_spinBox->setValue(configIniRead->value("/CH1/XCH1_spinBox").toInt());
		ui.YCH1_spinBox->setValue(configIniRead->value("/CH1/YCH1_spinBox").toInt());
		ui.TimeInval_CH1_Input->setValue(configIniRead->value("/CH1/TimeInval_CH1_Input").toInt());
		ui.RepeatNum_CH1_Input->setValue(configIniRead->value("/CH1/RepeatNum_CH1_Input").toInt());

		ui.TrStratCH2_input->setValue(configIniRead->value("/CH2/TrStratCH2_input").toDouble());
		ui.TrEndCH2_input->setValue(configIniRead->value("/CH2/TrEndCH2_input").toDouble());
		ui.XCH2_spinBox->setValue(configIniRead->value("/CH2/XCH2_spinBox").toInt());
		ui.YCH2_spinBox->setValue(configIniRead->value("/CH2/YCH2_spinBox").toInt());
		ui.TimeInval_CH2_Input->setValue(configIniRead->value("/CH2/TimeInval_CH2_Input").toInt());
		ui.RepeatNum_CH2_Input->setValue(configIniRead->value("/CH2/RepeatNum_CH2_Input").toInt());

		ui.TrStratCH3_input->setValue(configIniRead->value("/CH3/TrStratCH3_input").toDouble());
		ui.TrEndCH3_input->setValue(configIniRead->value("/CH3/TrEndCH3_input").toDouble());
		ui.XCH3_spinBox->setValue(configIniRead->value("/CH3/XCH3_spinBox").toInt());
		ui.YCH3_spinBox->setValue(configIniRead->value("/CH3/YCH3_spinBox").toInt());
		ui.TimeInval_CH3_Input->setValue(configIniRead->value("/CH3/TimeInval_CH3_Input").toInt());
		ui.RepeatNum_CH3_Input->setValue(configIniRead->value("/CH3/RepeatNum_CH3_Input").toInt());


		ui.TrStratCH4_input->setValue(configIniRead->value("/CH4/TrStratCH4_input").toDouble());
		ui.TrEndCH4_input->setValue(configIniRead->value("/CH4/TrEndCH4_input").toDouble());
		ui.XCH4_spinBox->setValue(configIniRead->value("/CH4/XCH4_spinBox").toInt());
		ui.YCH4_spinBox->setValue(configIniRead->value("/CH4/YCH4_spinBox").toInt());
		ui.TimeInval_CH4_Input->setValue(configIniRead->value("/CH4/TimeInval_CH4_Input").toInt());
		ui.RepeatNum_CH4_Input->setValue(configIniRead->value("/CH4/RepeatNum_CH4_Input").toInt());
	}
}
void ISEE_SLSCAN::LoadScanPara()
{
	if (!QFileInfo("ScanPara.ini").isFile())
	{
		_scanPara.Xposition = 10;//X绝对位置
		_scanPara.Yposition = 10;//Y绝对位置
		_scanPara.Xrange = 10;//X扫描范围
		_scanPara.Yrange = 10;//Y扫描范围
		_scanPara.Xprecision = 1;//X步进
		_scanPara.Yprecision = 1;//Y步进
		_scanPara.Xspeed = 40;//X速度
		_scanPara.Yspeed = 40;//Y速度
		_scanPara.Xzero = 0;//X零点
		_scanPara.Yzero = 0;//Y零点
	}
	else
	{
		QSettings* configIniRead = new QSettings("ScanPara.ini", QSettings::IniFormat);
		//将读取到的ini文件保存在QString中，先取值，然后通过toString()函数转换成QString类型

		_scanPara.Xposition = configIniRead->value("/ScanPara/Xposition").toInt();//X绝对位置
		_scanPara.Yposition = configIniRead->value("/ScanPara/Yposition").toInt();//Y绝对位置
		_scanPara.Xrange = configIniRead->value("/ScanPara/Xrange").toInt();//X扫描范围
		_scanPara.Yrange = configIniRead->value("/ScanPara/Yrange").toInt();//Y扫描范围
		_scanPara.Xprecision = configIniRead->value("/ScanPara/Xprecision").toInt();//X步进
		_scanPara.Yprecision = configIniRead->value("/ScanPara/Yprecision").toInt();//Y步进
		_scanPara.Xspeed = configIniRead->value("/ScanPara/Xspeed").toInt();//X速度
		_scanPara.Yspeed = configIniRead->value("/ScanPara/Yspeed").toInt();;//Y速度
		_scanPara.Xzero = configIniRead->value("/ScanPara/Xzero").toInt();//X零点
		_scanPara.Yzero = configIniRead->value("/ScanPara/Yzero").toInt();//Y零点

		delete configIniRead;
	}

	ui.X_move_distance_Input->setValue(_scanPara.Xposition);
	ui.Y_move_distance_Input->setValue(_scanPara.Yposition);
	ui.X_Scan_Range_Input->setValue(_scanPara.Xrange);
	ui.Y_Scan_Range_Input->setValue(_scanPara.Yrange);
	ui.X_Scan_Precision_Input->setValue(_scanPara.Xprecision / 10.0);
	ui.Y_Scan_Precision_Input->setValue(_scanPara.Yprecision / 10.0);
	ui.X_move_speed_Input->setValue(_scanPara.Xspeed);
	ui.Y_move_speed_Input->setValue(_scanPara.Yspeed);

	//QString XzeroStr = tr("X:");
	//XzeroStr.append(QString::number(_scanPara.Xzero));
	//ui.X_0_label->setText(XzeroStr);
	//QString YzeroStr = tr("Y:");
	//YzeroStr.append(QString::number(_scanPara.Yzero));
	//ui.Y_0_label->setText(YzeroStr);
	ui.X_0_spinBox->setValue(_scanPara.Xzero);
	ui.Y_0_spinBox->setValue(_scanPara.Yzero);

}

void ISEE_SLSCAN::LoadSonicPara()
{
	if (!QFileInfo("SonicPara.ini").isFile())
	{
		_sonicPara.samplesPerSecIndex = 1;//采样率标号
		_sonicPara.samplesPerSec = 250000000.0;//采样率
		_sonicPara.AverageRate = 1;//平均率
		_sonicPara.triggerDelay_sec = 0.00;//采样延迟
		_sonicPara.TranTrace = 0;//透射信号追踪
		_sonicPara.RefTrace = 0; //反射信号追踪
		_sonicPara.TranSamplingVoltageRangeIndex = 2; //透射信号采样电压范围
		_sonicPara.RefSamplingVoltageRangeIndex = 2; //反射信号采样电压范围
		_sonicPara.TranStratTime = 40.00; //透射信号闸门开始时间
		_sonicPara.RefStartTime = 40.00; //反射信号闸门开始时间
		_sonicPara.TranEndTime = 90.00; //透射信号闸门截止时间
		_sonicPara.RefEndTime = 90.00; //反射信号闸门截止时间
		_sonicPara.TranMaxV = 1000; //透射信号上限电压
		_sonicPara.ReflMaxV = 1000; //反射信号上限电压

		_sonicPara.EmitVoltage = 200;//发射电压
		_sonicPara.RepeatPeriod = 1;//重复周期
		_sonicPara.PulseWidth = 1000;//脉冲宽度
		_sonicPara.TransmissionGain = 0; //透射信号增益
		_sonicPara.ReflectionGain = 0; //反射信号增益

	}
	else
	{
		QSettings* configIniRead = new QSettings("SonicPara.ini", QSettings::IniFormat);
		//将读取到的ini文件保存在QString中，先取值，然后通过toString()函数转换成QString类型

		_sonicPara.samplesPerSecIndex = configIniRead->value("/SonicPara/samplesPerSecIndex").toInt();//采样率标号
		_sonicPara.samplesPerSec = configIniRead->value("/SonicPara/samplesPerSec").toDouble();//采样率
		_sonicPara.AverageRate = configIniRead->value("/SonicPara/AverageRate").toInt();//平均率
		_sonicPara.triggerDelay_sec = configIniRead->value("/SonicPara/triggerDelay_sec").toDouble();//采样延迟
		_sonicPara.TranTrace = configIniRead->value("/SonicPara/TranTrace").toBool();//透射信号追踪
		_sonicPara.RefTrace = configIniRead->value("/SonicPara/RefTrace").toBool(); //反射信号追踪
		_sonicPara.TranSamplingVoltageRangeIndex = configIniRead->value("/SonicPara/TranSamplingVoltageRangeIndex").toInt(); //透射信号采样电压范围
		_sonicPara.RefSamplingVoltageRangeIndex = configIniRead->value("/SonicPara/RefSamplingVoltageRangeIndex").toInt(); //反射信号采样电压范围
		_sonicPara.TranStratTime = configIniRead->value("/SonicPara/TranStratTime").toDouble(); //透射信号闸门开始时间
		_sonicPara.RefStartTime = configIniRead->value("/SonicPara/RefStartTime").toDouble(); //反射信号闸门开始时间
		_sonicPara.TranEndTime = configIniRead->value("/SonicPara/TranEndTime").toDouble(); //透射信号闸门截止时间
		_sonicPara.RefEndTime = configIniRead->value("/SonicPara/RefEndTime").toDouble(); //反射信号闸门截止时间
		_sonicPara.TranMaxV = configIniRead->value("/SonicPara/TranMaxV").toDouble(); //透射信号上限电压
		_sonicPara.ReflMaxV = configIniRead->value("/SonicPara/ReflMaxV").toDouble(); //反射信号上限电压


		_sonicPara.EmitVoltage = configIniRead->value("/SonicPara/EmitVoltage").toInt();//发射电压
		_sonicPara.RepeatPeriod = configIniRead->value("/SonicPara/RepeatPeriod").toInt();//重复周期
		_sonicPara.PulseWidth = configIniRead->value("/SonicPara/PulseWidth").toInt();//脉冲宽度
		_sonicPara.TransmissionGain = configIniRead->value("/SonicPara/TransMissionGain").toBool(); //透射信号增益
		_sonicPara.ReflectionGain = configIniRead->value("/SonicPara/ReflectionGain").toBool(); //反射信号增益


		delete configIniRead;
	}

	ui.SamplingFrq_comboBox->setCurrentIndex(_sonicPara.samplesPerSecIndex);
	//samplesPerSec在界面上根据samplesPerSecIndex的值设定
	ui.Average_rate_input->setValue(_sonicPara.AverageRate);
	ui.Delay_time_input->setValue(_sonicPara.triggerDelay_sec);
	ui.TransmissionTrace_checkBox->setChecked(_sonicPara.TranTrace);
	ui.ReflectionTrace_checkBox->setChecked(_sonicPara.RefTrace);
	ui.Transmission_Sampling_voltageRange_comboBox->setCurrentIndex(_sonicPara.TranSamplingVoltageRangeIndex);
	ui.Reflection_Sampling_voltageRange_comboBox->setCurrentIndex(_sonicPara.RefSamplingVoltageRangeIndex);
	ui.TrStrat_input->setValue(_sonicPara.TranStratTime);
	ui.ReStrat_input->setValue(_sonicPara.RefStartTime);
	ui.TrEnd_input->setValue(_sonicPara.TranEndTime);
	ui.ReEnd_input->setValue(_sonicPara.RefEndTime);
	ui.tranLimitV_lineEdit->setText(QString::number(_sonicPara.TranMaxV));
	ui.reflLimitV_lineEdit->setText(QString::number(_sonicPara.ReflMaxV));

	ui.EmitVoltage_spinBox->setValue(_sonicPara.EmitVoltage);
	ui.RepeatPeriod_spinBox->setValue(_sonicPara.RepeatPeriod);
	ui.PulseWidth_spinBox->setValue(_sonicPara.PulseWidth);
	ui.TransmissionGain_checkBox->setChecked(_sonicPara.TransmissionGain);
	ui.ReflectionGain_checkBox->setChecked(_sonicPara.ReflectionGain);
}

void ISEE_SLSCAN::SetScanPara()
{

}

void ISEE_SLSCAN::SetSonicPara()
{
	UpdateRange();
	//采样电压范围
	//emit ui.Transmission_Sampling_voltageRange_comboBox.currentIndexChanged(_sonicPara.samplesPerSecIndex);
	//ui.Transmission_Sampling_voltageRange_comboBox->setCurrentIndex(_sonicPara.TranSamplingVoltageRangeIndex);
	//ui.Reflection_Sampling_voltageRange_comboBox->setCurrentIndex(_sonicPara.RefSamplingVoltageRangeIndex);
	//connect(ui.Transmission_Sampling_voltageRange_comboBox, SIGNAL(currentIndexChanged(int)), &_ATS_Module, SLOT(setTransmission_SamplingVoltageRange(int)));
	//connect(ui.Reflection_Sampling_voltageRange_comboBox, SIGNAL(currentIndexChanged(int)), &_ATS_Module, SLOT(setReflection_SamplingVoltageRange(int)));
	//采集卡采样频率
//	ui.SamplingFrq_comboBox->setCurrentIndex(_sonicPara.samplesPerSecIndex);

	//connect(ui.SamplingFrq_comboBox, SIGNAL(activated(int)), &_ATS_Module, SLOT(setSamples(int)));
	//主进程采样频率
	//connect(ui.SamplingFrq_comboBox, SIGNAL(activated(int)), this, SLOT(setSamples(int)));
}



void ISEE_SLSCAN::LockUI()
{
	ui.X_Plush_Button->setEnabled(false);
	ui.X_Minus_Button->setEnabled(false);
	ui.Y_Plush_Button->setEnabled(false);
	ui.Y_Minus_Button->setEnabled(false);
	ui.X_move_distance_Input->setEnabled(false);
	ui.Y_move_distance_Input->setEnabled(false);
	ui.X_move_speed_Input->setEnabled(false);
	ui.Y_move_speed_Input->setEnabled(false);
	ui.X_Scan_Range_Input->setEnabled(false);
	ui.Y_Scan_Range_Input->setEnabled(false);
	ui.X_Scan_Precision_Input->setEnabled(false);
	ui.Y_Scan_Precision_Input->setEnabled(false);
	ui.Set_zero_point_Button->setEnabled(false);
	ui.Back_zero_point_Button->setEnabled(false);
	ui.Start_Scan_Button->setEnabled(false);
	ui.Cycle_Scan_Interval_Input->setEnabled(false);
	ui.Cycle_Scan_Interval_Times_Input->setEnabled(false);
	ui.Cycle_Scan_Button->setEnabled(false);
}

void ISEE_SLSCAN::UnLockUI()
{
	ui.X_Plush_Button->setEnabled(true);
	ui.X_Minus_Button->setEnabled(true);
	ui.Y_Plush_Button->setEnabled(true);
	ui.Y_Minus_Button->setEnabled(true);
	ui.X_move_distance_Input->setEnabled(true);
	ui.Y_move_distance_Input->setEnabled(true);
	ui.X_move_speed_Input->setEnabled(true);
	ui.Y_move_speed_Input->setEnabled(true);
	ui.X_Scan_Range_Input->setEnabled(true);
	ui.Y_Scan_Range_Input->setEnabled(true);
	ui.X_Scan_Precision_Input->setEnabled(true);
	ui.Y_Scan_Precision_Input->setEnabled(true);
	ui.Set_zero_point_Button->setEnabled(true);
	ui.Back_zero_point_Button->setEnabled(true);
	ui.Start_Scan_Button->setEnabled(true);
	ui.Cycle_Scan_Interval_Input->setEnabled(true);
	ui.Cycle_Scan_Interval_Times_Input->setEnabled(true);
	ui.Cycle_Scan_Button->setEnabled(true);
}


//////////////////////////////////////////////定点测试
//更改储存路径
void ISEE_SLSCAN::on_Savepath_CH1_Button_clicked()
{
	QString file_path = ui.Savepath_CH1_lineEdit->text();
	//QFileInfo fi;//文件路径
	file_path = QFileDialog::getSaveFileName(this, tr("Save File"), file_path,tr("ICEE (*.ICEE)"));
		//getExistingDirectory(this, tr("Open Directory"), file_path);

	if (file_path.isEmpty())
	{
		return;
	}
	else
	{
		//QFileDialog::getSaveFileName 已经包含有覆写判断，不需要再次确认
		/*if (QFileInfo::exists(file_path))
		{
			if (QMessageBox::warning(NULL, QString("Override Warning"), QString("The Data file is exist,do you want to override?"), QMessageBox::Yes, QMessageBox::Cancel) == QMessageBox::Cancel)
			{
				return;
			}
		}*/
		ui.Savepath_CH1_lineEdit->setText(file_path);
	}
}
void ISEE_SLSCAN::on_Savepath_CH2_Button_clicked()
{
	QString file_path = ui.Savepath_CH2_lineEdit->text();
	//QFileInfo fi;//文件路径
	file_path = QFileDialog::getSaveFileName(this, tr("Save File"), file_path, tr("ICEE (*.ICEE)"));
	//getExistingDirectory(this, tr("Open Directory"), file_path);

	if (file_path.isEmpty())
	{
		return;
	}
	else
	{
		ui.Savepath_CH2_lineEdit->setText(file_path);
	}
}
void ISEE_SLSCAN::on_Savepath_CH3_Button_clicked()
{
	QString file_path = ui.Savepath_CH3_lineEdit->text();
	//QFileInfo fi;//文件路径
	file_path = QFileDialog::getSaveFileName(this, tr("Save File"), file_path, tr("ICEE (*.ICEE)"));
	//getExistingDirectory(this, tr("Open Directory"), file_path);

	if (file_path.isEmpty())
	{
		return;
	}
	else
	{
		ui.Savepath_CH3_lineEdit->setText(file_path);
	}
}
void ISEE_SLSCAN::on_Savepath_CH4_Button_clicked()
{
	QString file_path = ui.Savepath_CH4_lineEdit->text();
	//QFileInfo fi;//文件路径
	file_path = QFileDialog::getSaveFileName(this, tr("Save File"), file_path, tr("ICEE (*.ICEE)"));
	//getExistingDirectory(this, tr("Open Directory"), file_path);

	if (file_path.isEmpty())
	{
		return;
	}
	else
	{
		ui.Savepath_CH4_lineEdit->setText(file_path);
	}
}

//开始记录数据
void ISEE_SLSCAN::on_Start_CH1_Button_clicked()
{
	//设置初始化参数
	int TimeInval = ui.TimeInval_CH1_Input->value();
	_CH1Para = _sonicPara;//超声参数

	_CH1Para.TranStratTime = ui.TrStrat_input->value();
	_CH1Para.TranEndTime = ui.TrEnd_input->value();

	//_CH1Para.RefStartTime = ui.ReStrat_input->value();
	//_CH1Para.RefEndTime = ui.ReEnd_input->value();

	if (_CH1Para.TranEndTime <= _CH1Para.TranStratTime)
	{
		STACH1 = 0;
		ENDCH1 = 10000;
	}
	else
	{
		STACH1 = _CH1Para.TranStratTime * _CH1Para.samplesPerSec / 1000000;
		ENDCH1 = _CH1Para.TranEndTime * _CH1Para.samplesPerSec / 1000000;
		if (STACH1 >= 10000)
		{
			STACH1 = 0;
		}
		if (ENDCH1 > 10000)
		{
			ENDCH1 = 10000;
		}
	}

	CH1Num = 0;  //循环次数标记为0
	ui.Record_CH1_label->setText(QString("Record #: %1").arg(CH1Num));
	VAGNUM = ui.Average_rate_input->value();
	//创建数据文件
	if (!CreateDataFileForCH(1))
	{
		qDebug() << "faild to create data file";
		return; //数据文件创建失败
	}

	//创建头文件02
	FileHeader02 head2;
	head2.isElectricDataOn = false;
	head2.RepeatNum = ui.RepeatNum_CH1_Input->value();
	head2.TimeInval = ui.TimeInval_CH1_Input->value();
	QString Path = ui.Savepath_CH1_lineEdit->text();
	createFileHeader02(Path, head2);


	//int i = ui.PLOT_CH1->graphCount();
	//qDebug() << i;
	//清空之前的曲线
	ui.PLOT_CH1->clearGraphs();
	//i = ui.PLOT_CH1->graphCount();
	//qDebug() << i;
	ui.PLOT_CH1->addGraph();
	//ui.PLOT_CH1->graph(0)->setData(xA, yA);
	ui.PLOT_CH1->replot();

	if (_TimerCH1.isActive())
	{
		_TimerCH1.stop();
	}
	_TimerCH1.setInterval(TimeInval*1000);
	_TimerCH1.start();
	if (_TimerCH1.isActive())
	{
		IsCH1work = true;
	}
	//qDebug() << "Start CH1";
	ui.Start_CH1_Button->setEnabled(false);

	CH1_Timeout();
}
void ISEE_SLSCAN::on_Start_CH2_Button_clicked()
{
	//设置初始化参数
	int TimeInval = ui.TimeInval_CH2_Input->value();
	_CH2Para = _sonicPara;//超声参数

	_CH2Para.TranStratTime = ui.TrStrat_input->value();
	_CH2Para.TranEndTime = ui.TrEnd_input->value();

	//_CH2Para.RefStartTime = ui.ReStrat_input->value();
	//_CH2Para.RefEndTime = ui.ReEnd_input->value();

	if (_CH2Para.TranEndTime <= _CH2Para.TranStratTime)
	{
		STACH2 = 0;
		ENDCH2 = 10000;
	}
	else
	{
		STACH2 = _CH2Para.TranStratTime * _CH2Para.samplesPerSec / 1000000;
		ENDCH2 = _CH2Para.TranEndTime * _CH2Para.samplesPerSec / 1000000;
		if (STACH2 >= 10000)
		{
			STACH2 = 0;
		}
		if (ENDCH2 > 10000)
		{
			ENDCH2 = 10000;
		}
	}

	CH2Num = 0;  //循环次数标记为0
	ui.Record_CH2_label->setText(QString("Record #: %1").arg(CH2Num));
	VAGNUM = ui.Average_rate_input->value();
	//创建数据文件
	if (!CreateDataFileForCH(2))
	{
		qDebug() << "faild to create data file";
		return; //数据文件创建失败
	}

	//创建头文件02
	FileHeader02 head2;
	head2.isElectricDataOn = false;
	head2.RepeatNum = ui.RepeatNum_CH2_Input->value();
	head2.TimeInval = ui.TimeInval_CH2_Input->value();
	QString Path = ui.Savepath_CH2_lineEdit->text();
	createFileHeader02(Path, head2);


	//int i = ui.PLOT_CH2->graphCount();
	//qDebug() << i;
	//清空之前的曲线
	ui.PLOT_CH2->clearGraphs();
	//i = ui.PLOT_CH2->graphCount();
	//qDebug() << i;
	ui.PLOT_CH2->addGraph();
	//ui.PLOT_CH2->graph(0)->setData(xA, yA);
	ui.PLOT_CH2->replot();

	if (_TimerCH2.isActive())
	{
		_TimerCH2.stop();
	}
	_TimerCH2.setInterval(TimeInval * 1000);
	_TimerCH2.start();
	if (_TimerCH2.isActive())
	{
		IsCH2work = true;
	}
	//qDebug() << "Start CH2";
	ui.Start_CH2_Button->setEnabled(false);

	CH2_Timeout();
}
void ISEE_SLSCAN::on_Start_CH3_Button_clicked()
{
	//设置初始化参数
	int TimeInval = ui.TimeInval_CH3_Input->value();
	_CH3Para = _sonicPara;//超声参数

	_CH3Para.TranStratTime = ui.TrStrat_input->value();
	_CH3Para.TranEndTime = ui.TrEnd_input->value();

	//_CH3Para.RefStartTime = ui.ReStrat_input->value();
	//_CH3Para.RefEndTime = ui.ReEnd_input->value();

	if (_CH3Para.TranEndTime <= _CH3Para.TranStratTime)
	{
		STACH3 = 0;
		ENDCH3 = 10000;
	}
	else
	{
		STACH3 = _CH3Para.TranStratTime * _CH3Para.samplesPerSec / 1000000;
		ENDCH3 = _CH3Para.TranEndTime * _CH3Para.samplesPerSec / 1000000;
		if (STACH3 >= 10000)
		{
			STACH3 = 0;
		}
		if (ENDCH3 > 10000)
		{
			ENDCH3 = 10000;
		}
	}

	CH3Num = 0;  //循环次数标记为0
	ui.Record_CH3_label->setText(QString("Record #: %1").arg(CH3Num));
	VAGNUM = ui.Average_rate_input->value();
	//创建数据文件
	if (!CreateDataFileForCH(3))
	{
		qDebug() << "faild to create data file";
		return; //数据文件创建失败
	}

	//创建头文件02
	FileHeader02 head2;
	head2.isElectricDataOn = false;
	head2.RepeatNum = ui.RepeatNum_CH3_Input->value();
	head2.TimeInval = ui.TimeInval_CH3_Input->value();
	QString Path = ui.Savepath_CH3_lineEdit->text();
	createFileHeader02(Path, head2);


	//int i = ui.PLOT_CH3->graphCount();
	//qDebug() << i;
	//清空之前的曲线
	ui.PLOT_CH3->clearGraphs();
	//i = ui.PLOT_CH3->graphCount();
	//qDebug() << i;
	ui.PLOT_CH3->addGraph();
	//ui.PLOT_CH3->graph(0)->setData(xA, yA);
	ui.PLOT_CH3->replot();

	if (_TimerCH3.isActive())
	{
		_TimerCH3.stop();
	}
	_TimerCH3.setInterval(TimeInval * 1000);
	_TimerCH3.start();
	if (_TimerCH3.isActive())
	{
		IsCH3work = true;
	}
	//qDebug() << "Start CH3";
	ui.Start_CH3_Button->setEnabled(false);

	CH3_Timeout();
}
void ISEE_SLSCAN::on_Start_CH4_Button_clicked()
{
	//设置初始化参数
	int TimeInval = ui.TimeInval_CH4_Input->value();
	_CH4Para = _sonicPara;//超声参数

	_CH4Para.TranStratTime = ui.TrStrat_input->value();
	_CH4Para.TranEndTime = ui.TrEnd_input->value();

	//_CH4Para.RefStartTime = ui.ReStrat_input->value();
	//_CH4Para.RefEndTime = ui.ReEnd_input->value();

	if (_CH4Para.TranEndTime <= _CH4Para.TranStratTime)
	{
		STACH4 = 0;
		ENDCH4 = 10000;
	}
	else
	{
		STACH4 = _CH4Para.TranStratTime * _CH4Para.samplesPerSec / 1000000;
		ENDCH4 = _CH4Para.TranEndTime * _CH4Para.samplesPerSec / 1000000;
		if (STACH4 >= 10000)
		{
			STACH4 = 0;
		}
		if (ENDCH4 > 10000)
		{
			ENDCH4 = 10000;
		}
	}

	CH4Num = 0;  //循环次数标记为0
	ui.Record_CH4_label->setText(QString("Record #: %1").arg(CH4Num));
	VAGNUM = ui.Average_rate_input->value();
	//创建数据文件
	if (!CreateDataFileForCH(4))
	{
		qDebug() << "faild to create data file";
		return; //数据文件创建失败
	}

	//创建头文件02
	FileHeader02 head2;
	head2.isElectricDataOn = false;
	head2.RepeatNum = ui.RepeatNum_CH4_Input->value();
	head2.TimeInval = ui.TimeInval_CH4_Input->value();
	QString Path = ui.Savepath_CH4_lineEdit->text();
	createFileHeader02(Path, head2);


	//int i = ui.PLOT_CH4->graphCount();
	//qDebug() << i;
	//清空之前的曲线
	ui.PLOT_CH4->clearGraphs();
	//i = ui.PLOT_CH4->graphCount();
	//qDebug() << i;
	ui.PLOT_CH4->addGraph();
	//ui.PLOT_CH4->graph(0)->setData(xA, yA);
	ui.PLOT_CH4->replot();

	if (_TimerCH4.isActive())
	{
		_TimerCH4.stop();
	}
	_TimerCH4.setInterval(TimeInval * 1000);
	_TimerCH4.start();
	if (_TimerCH4.isActive())
	{
		IsCH4work = true;
	}
	//qDebug() << "Start CH4";
	ui.Start_CH4_Button->setEnabled(false);

	CH4_Timeout();
}

//停止记录数据
void ISEE_SLSCAN::on_Stop_CH1_Button_clicked()
{
	if (_TimerCH1.isActive())
	{
		_TimerCH1.stop();
	}
	if (_TimerCH1.isActive())
	{
		qDebug() << "Channel 1 stop faild";
		return;
	}
	IsCH1work = false;
	ui.Start_CH1_Button->setEnabled(true);
}
void ISEE_SLSCAN::on_Stop_CH2_Button_clicked()
{
	if (_TimerCH2.isActive())
	{
		_TimerCH2.stop();
	}
	if (_TimerCH2.isActive())
	{
		qDebug() << "Channel 2 stop faild";
		return;
	}
	IsCH2work = false;
	ui.Start_CH2_Button->setEnabled(true);
}
void ISEE_SLSCAN::on_Stop_CH3_Button_clicked()
{
	if (_TimerCH3.isActive())
	{
		_TimerCH3.stop();
	}
	if (_TimerCH3.isActive())
	{
		qDebug() << "Channel 3 stop faild";
		return;
	}
	IsCH3work = false;
	ui.Start_CH3_Button->setEnabled(true);
}
void ISEE_SLSCAN::on_Stop_CH4_Button_clicked()
{
	if (_TimerCH4.isActive())
	{
		_TimerCH4.stop();
	}
	if (_TimerCH4.isActive())
	{
		qDebug() << "Channel 4 stop faild";
		return;
	}
	IsCH4work = false;
	ui.Start_CH4_Button->setEnabled(true);
}

//计时器触发
void ISEE_SLSCAN::CH1_Timeout()
{
	//qDebug() << "Timer run";
	/*qDebug() << "Timer run";*/
	//判断是否结束
	if (ui.RepeatNum_CH1_Input->value() >= 0 && (CH1Num >= ui.RepeatNum_CH1_Input->value()))  //循环结束
	{
		qDebug() << "CH1 test finished!";
		on_Stop_CH1_Button_clicked();
		return;
	}

	//移动X，Y到指定位置
	int X = ui.XCH1_spinBox->value();
	int Y = ui.YCH1_spinBox->value();

	if(!moveXY(X,Y))
	{
		return;
	}



	DataPacket _wavepacket;
	_ATS_Module.fetchData(&_wavepacket, VAGNUM);

	double MaxVA = 0;
	double MaxPA = STACH1 *1.0 / _CH1Para.samplesPerSec * 1000000;
	for (int i = STACH1; i < ENDCH1; i++)
	{
		if (_wavepacket.WaveA[i] > MaxVA)
		{
			MaxVA = _wavepacket.WaveA[i];
			MaxPA = i * 1.0 / _CH1Para.samplesPerSec * 1000000;
		}
	}
	
	double t = CH1Num *1.0 * ui.TimeInval_CH1_Input->value()  / 60; 
	ui.PLOT_CH1->graph(0)->addData(t, MaxVA);
	ui.PLOT_CH1->replot();
	CH1Num = CH1Num + 1;
	ui.Record_CH1_label->setText(QString("Record #: %1").arg(CH1Num));
	//保存数据
	SaveWaveData(ui.Savepath_CH1_lineEdit->text(), _wavepacket);
}
void ISEE_SLSCAN::CH2_Timeout()
{
	//qDebug() << "Timer run";
/*qDebug() << "Timer run";*/
//判断是否结束
	if (ui.RepeatNum_CH2_Input->value() >= 0 && (CH2Num >= ui.RepeatNum_CH2_Input->value()))  //循环结束
	{
		qDebug() << "CH2 test finished!";
		on_Stop_CH2_Button_clicked();
		return;
	}

	//移动X，Y到指定位置
	int X = ui.XCH2_spinBox->value();
	int Y = ui.YCH2_spinBox->value();

	if (!moveXY(X, Y))
	{
		return;
	}



	DataPacket _wavepacket;
	_ATS_Module.fetchData(&_wavepacket, VAGNUM);

	double MaxVA = 0;
	double MaxPA = STACH2 * 1.0 / _CH2Para.samplesPerSec * 1000000;
	for (int i = STACH2; i < ENDCH2; i++)
	{
		if (_wavepacket.WaveA[i] > MaxVA)
		{
			MaxVA = _wavepacket.WaveA[i];
			MaxPA = i * 1.0 / _CH2Para.samplesPerSec * 1000000;
		}
	}

	double t = CH2Num * 1.0 * ui.TimeInval_CH2_Input->value() / 60;
	ui.PLOT_CH2->graph(0)->addData(t, MaxVA);
	ui.PLOT_CH2->replot();
	CH2Num = CH2Num + 1;
	ui.Record_CH2_label->setText(QString("Record #: %1").arg(CH2Num));
	//保存数据
	SaveWaveData(ui.Savepath_CH2_lineEdit->text(), _wavepacket);
}
void ISEE_SLSCAN::CH3_Timeout()
{
	//qDebug() << "Timer run";
/*qDebug() << "Timer run";*/
//判断是否结束
	if (ui.RepeatNum_CH3_Input->value() >= 0 && (CH3Num >= ui.RepeatNum_CH3_Input->value()))  //循环结束
	{
		qDebug() << "CH3 test finished!";
		on_Stop_CH3_Button_clicked();
		return;
	}

	//移动X，Y到指定位置
	int X = ui.XCH3_spinBox->value();
	int Y = ui.YCH3_spinBox->value();

	if (!moveXY(X, Y))
	{
		return;
	}



	DataPacket _wavepacket;
	_ATS_Module.fetchData(&_wavepacket, VAGNUM);

	double MaxVA = 0;
	double MaxPA = STACH3 * 1.0 / _CH3Para.samplesPerSec * 1000000;
	for (int i = STACH3; i < ENDCH3; i++)
	{
		if (_wavepacket.WaveA[i] > MaxVA)
		{
			MaxVA = _wavepacket.WaveA[i];
			MaxPA = i * 1.0 / _CH3Para.samplesPerSec * 1000000;
		}
	}

	double t = CH3Num * 1.0 * ui.TimeInval_CH3_Input->value() / 60;
	ui.PLOT_CH3->graph(0)->addData(t, MaxVA);
	ui.PLOT_CH3->replot();
	CH3Num = CH3Num + 1;
	ui.Record_CH3_label->setText(QString("Record #: %1").arg(CH3Num));
	//保存数据
	SaveWaveData(ui.Savepath_CH3_lineEdit->text(), _wavepacket);
}
void ISEE_SLSCAN::CH4_Timeout()
{
	//qDebug() << "Timer run";
/*qDebug() << "Timer run";*/
//判断是否结束
	if (ui.RepeatNum_CH4_Input->value() >= 0 && (CH4Num >= ui.RepeatNum_CH4_Input->value()))  //循环结束
	{
		qDebug() << "CH4 test finished!";
		on_Stop_CH4_Button_clicked();
		return;
	}

	//移动X，Y到指定位置
	int X = ui.XCH4_spinBox->value();
	int Y = ui.YCH4_spinBox->value();

	if (!moveXY(X, Y))
	{
		return;
	}



	DataPacket _wavepacket;
	_ATS_Module.fetchData(&_wavepacket, VAGNUM);

	double MaxVA = 0;
	double MaxPA = STACH4 * 1.0 / _CH4Para.samplesPerSec * 1000000;
	for (int i = STACH4; i < ENDCH4; i++)
	{
		if (_wavepacket.WaveA[i] > MaxVA)
		{
			MaxVA = _wavepacket.WaveA[i];
			MaxPA = i * 1.0 / _CH4Para.samplesPerSec * 1000000;
		}
	}

	double t = CH4Num * 1.0 * ui.TimeInval_CH4_Input->value() / 60;
	ui.PLOT_CH4->graph(0)->addData(t, MaxVA);
	ui.PLOT_CH4->replot();
	CH4Num = CH4Num + 1;
	ui.Record_CH4_label->setText(QString("Record #: %1").arg(CH4Num));
	//保存数据
	SaveWaveData(ui.Savepath_CH4_lineEdit->text(), _wavepacket);
}

bool ISEE_SLSCAN::moveXY(int X, int Y)
{
	int BadErr;


	_MIDLayer.getposition();
	if (X == _MIDLayer._Para.Xposition && Y == _MIDLayer._Para.Yposition)
	{
		return true;
	}

	_MIDLayer.setXSpeed(20);
	_MIDLayer.setYSpeed(20);

	while (_MIDLayer.moveXposition(X) != 1)    //尝试发送x轴移动指令直到成功
	{
		BadErr = _MIDLayer.checkLimiterStatus();  //检测是否是由于触碰到限位开关导致轴无法移动
		if (BadErr > 0)
		{
			qDebug() << "限位开关被触碰，错误代码" << BadErr;
			///////////////////////////////////////////////////////////////////错误处理  待写
			return false;
		}

		Sleep(50);	//等待50ms
	}
	//qDebug() << "send Xmove command succeed" << endl;

	while (_MIDLayer.getXnum() == 0)   //查询模组是否开始移动
	{
		Sleep(50);  //等待50ms
	}

	qDebug() << "x start to move" << endl;

	while (_MIDLayer.checkXavailable() != 1)     //查询模组移动是否结束
	{
		Sleep(50);  //等待50ms
	}
	qDebug() << "Xmove finished" << endl;


	while (_MIDLayer.moveYposition(Y) != 1)    //尝试发送x轴移动指令直到成功
	{
		BadErr = _MIDLayer.checkLimiterStatus();  //检测是否是由于触碰到限位开关导致轴无法移动
		if (BadErr > 0)
		{
			qDebug() << "限位开关被触碰，错误代码" << BadErr;
			///////////////////////////////////////////////////////////////////错误处理  待写
			return false;
		}

		Sleep(50);	//等待50ms
	}
	//qDebug() << "send Xmove command succeed" << endl;

	while (_MIDLayer.getYnum() == 0)   //查询模组是否开始移动
	{
		Sleep(50);  //等待50ms
	}

	qDebug() << "y start to move" << endl;

	while (_MIDLayer.checkYavailable() != 1)     //查询模组移动是否结束
	{
		Sleep(50);  //等待50ms
	}
	qDebug() << "Ymove finished" << endl;


	Sleep(2500);  //停2.5秒使得信号稳定下来
	return true;
}




bool ISEE_SLSCAN::createFileHeader02(QString Path, FileHeader02& head2)
{
	QFileInfo fi(Path);
	if (!fi.isFile())
	{
		qDebug() << "Path is not exist";
		return false;
	}

	QFile file(Path);


	if (file.exists())
	{
		file.open(QIODevice::WriteOnly | QIODevice::Append);
		//qdatastream creatfileinfo(&file);
		//memcpy(FileInfoBuffer,&Info,sizeof(Info));
		//file.write((char*)& head_, sizeof(head_));
		file.write((char*)&head2, sizeof(FileHeader02));
		file.close();
	}
	else
	{
		qDebug() << "File is not exists!";
		return false;
	}

	return true;
}
bool ISEE_SLSCAN::SaveElectricData(QString Path, ElectricDataPacket& electricdatapacket)
{
	QFileInfo fi(Path);
	if (!fi.isFile())
	{
		qDebug() << "Path is not exist";
		return false;
	}

	QFile file(Path);


	if (file.exists())
	{
		file.open(QIODevice::WriteOnly | QIODevice::Append);
		//qdatastream creatfileinfo(&file);
		//memcpy(FileInfoBuffer,&Info,sizeof(Info));
		//file.write((char*)& head_, sizeof(head_));
		file.write((char*)&electricdatapacket, sizeof(ElectricDataPacket));
		file.close();
	}
	else
	{
		qDebug() << "File is not exists!";
		return false;
	}

	return true;
}
bool ISEE_SLSCAN::SaveWaveData(QString Path, DataPacket& datapacket)
{
	QFileInfo fi(Path);
	if (!fi.isFile())
	{
		qDebug() << "Path is not exist";
		return false;
	}

	QFile file(Path);


	if (file.exists())
	{
		file.open(QIODevice::WriteOnly | QIODevice::Append);
		//qdatastream creatfileinfo(&file);
		//memcpy(FileInfoBuffer,&Info,sizeof(Info));
		//file.write((char*)& head_, sizeof(head_));
		file.write((char*)&datapacket, sizeof(DataPacket));
		file.close();
	}
	else
	{
		qDebug() << "File is not exists!";
		return false;
	}

	return true;
}


void ISEE_SLSCAN::on_Test_pushButton_clicked()
{
	//DataPacket _wavepacket;

	//_ATS_Module.fetchData(&_wavepacket,8);

	//QPen graphPen;
	//QVector<double> xA(10000), yA(10000), xB(10000), yB(10000);

	//double maxA = 0, maxB = 0, minA = 0, minB = 0;
	//int MaxPA = 0, MinPA = 0, MaxPB = 0, MinPB = 0;

	//for (int i = 0; i < 10000; i++)
	//{
	//	xA[i] = i / _sonicPara.samplesPerSec * 1000000;
	//	yA[i] = _wavepacket.WaveA[i];
	//	

	//	xB[i] = i / _sonicPara.samplesPerSec * 1000000;
	//	yB[i] = _wavepacket.WaveB[i];
	//}
	////FFZ更新
	////ui.TrFFZ_label->setText(QString("PPV: %1 mV").arg((maxA - minA) * 1000));
	////ui.ReFFZ_label->setText(QString("PPV: %1 mV").arg((maxB - minB) * 1000));

	//graphPen.setColor(Qt::blue);

	//ui.PLOT_CH1->graph(0)->setPen(graphPen);
	//ui.PLOT_CH1->graph(0)->setData(xA, yA);
	//ui.PLOT_CH1->replot();

	//ui.PLOT_CH2->graph(0)->setPen(graphPen);
	//ui.PLOT_CH2->graph(0)->setData(xB, yB);
	//ui.PLOT_CH2->replot();

	QMutexLocker m_lock(&m_mutexChannel);//进程互斥锁
	qDebug()<<99;
}



void ISEE_SLSCAN::My_qsleep(unsigned int delay)
{
	QDateTime End_time = QDateTime::currentDateTime().addMSecs(delay);
	while (QDateTime::currentDateTime() <= End_time)
	{
		qApp->processEvents();//防止程序阻塞
	}

}

