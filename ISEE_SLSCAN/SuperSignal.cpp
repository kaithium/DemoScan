#include "SuperSignal.h"

SuperSignal::SuperSignal(): BaudRate(9600)
{
	initFrame();
}

SuperSignal::~SuperSignal()
{
	if (SignalPort != NULL)
	{
		if (SignalPort->isOpen())
		{
			/* 串口已经打开，现在来关闭串口 */
			SignalPort->clear();
			SignalPort->close();
		}
	}


}

//初始化各数据帧
void SuperSignal::initFrame()
{
	//上位机问询帧
	QuerySetting_frame = { 0x01,0x03,0x90,0x00,0x00,0x03,0x28,0xCB };

	//超声板问询应答帧
	//ParaRev_frame;

	//上位机设置帧             //默认00 0A=周期为10ms ，01 F4 = 脉宽为100ns ，00 1E = 驱动电压为30V
	ParaSet_frame = { 0x01,0x10,0x90,0x00,0x00,0x03,0x06,0x00,0x0A,0x01,0xF4,0x00,0x1E,0x43,0x85 };

	//超声板设置应答帧
	ParaSetResponse_frame = {0x01,0x10,0x90,0x00,0x00,0x03,0xAD,0x08 };

	//上位机启动超声发射帧
	StartSignal_frame = { 0x01,0x08,0x30,0x00,0x00,0x01,0x2E,0xCB }; //01 08 30 00 00 01 2E CB

	//上位机停止超声发射帧
	StopSignal_frame = { 0x01,0x09,0x30,0x00,0x00,0x01,0x13,0x0B };//01 09 30 00 00 01 13 0B

	//上位机启动超声发射应答帧
	Startresponse_frame = { 0x01,0x08,0x02,0x00,0x00,0xBA,0x60 };

	//上位机停止超声发射应答帧
	Stopresponse_frame = { 0x01,0x09,0x02,0x00,0x00,0xBB,0x9C };

	//外触发开启帧
	Startextrig_frame = { 0x01,0x05,0x30,0x00,0x00,0x01,0x03,0x0A };

	//外触发关闭帧
	Stopextrig_frame = { 0x01,0x06,0x30,0x00,0x00,0x01,0x47,0x0A };

	//外触发开启应答帧
	Startextrigrespons_frame = { 0x01,0x05,0x02,0x00,0x00,0xB8,0xCC };

	//外触发关闭应答帧
	Stopextrigrespons_frame = { 0x01,0x06,0x02,0x00,0x00,0xB8,0x88 };

	//反射增益发开启帧
	StartRefgain_frame = { 0x01,0x01,0x30,0x00,0x00,0x01,0xF2,0xCA };

	//反射增益发关闭帧
	StopRefgain_frame = { 0x01,0x02,0x30,0x00,0x00,0x01,0xB6,0xCA };

	//反射增益发开启应答帧
	StartRefgainrespons_frame = { 0x01,0x01,0x02,0x00,0x00,0xB9,0xFC };

	//反射增益发关闭应答帧
	StopRefgainrespons_frame = { 0x01,0x02,0x02,0x00,0x00,0xB9,0xB8 };

	//透射增益发开启帧
	StartTragain_frame = { 0x01,0x0A,0x30,0x00,0x00,0x01,0x57,0x0B };

	//透射增益发关闭帧
	StopTragain_frame = { 0x01,0x0B,0x30,0x00,0x00,0x01,0x6A,0xCB };

	//透射增益发开启应答帧
	StartTragainrespons_frame = { 0x01,0x0A,0x02,0x00,0x00,0xBB,0xD8 };

	//透射增益发关闭应答帧
	StopTragainrespons_frame = { 0x01,0x0B,0x02,0x00,0x00,0xBA,0x24 };
}


void SuperSignal::scanport()
{
	{    /* 新建串口类 */
		SignalPort = new QSerialPort();
		if (SignalPort != NULL)
		{        /* 查找可用串口 */
			foreach(const QSerialPortInfo &info, QSerialPortInfo::availablePorts())
			{
				QSerialPort serial;
				serial.setPort(info);
				qDebug() << serial.portName();
				/* 判断端口是否能打开 */
				if (serial.open(QIODevice::ReadWrite))
				{
					qDebug() << serial.portName()<<"Can be opened";
					serial.close();
				}
			}

		}
		else {        /* 串口没有初始化成功，先不处理异常 */
					  // 警告对话框        
		//QMessageBox::warning(NULL,tr("警告"),tr("串口没有初始化成功"),QMessageBox::Ok);    
			qDebug() << "Seriesport init failed";
		}
	}
}



void SuperSignal::openport()
{
	/* 先来判断对象是不是为空 */    
	if (SignalPort == NULL)
	{        
		/* 新建串口对象 */       
		SignalPort = new QSerialPort();
	}    
	
	/* 判断是要打开串口，还是关闭串口 */   
	if (SignalPort->isOpen())
	{        
		/* 串口已经打开，现在来关闭串口 */    
		qDebug() << SignalPort->portName() << "is already opened";
		SignalPort->clear();
		SignalPort->close();
	}
	else 
	{        
		/* 判断是否有可用串口 */        
		if (1)//ui->MainSerialPortNumber->count() != 0) 
		{            
			/* 串口已经关闭，现在来打开串口 */            
			/* 设置串口名称 */            
			SignalPort->setPortName("COM3");
			/* 设置波特率 */            
			SignalPort->setBaudRate(BaudRate);
			/* 设置数据位数 */            
			SignalPort->setDataBits(QSerialPort::Data8);
			/* 设置奇偶校验 */           
			SignalPort->setParity(QSerialPort::NoParity);
			/* 设置停止位 */            
			SignalPort->setStopBits(QSerialPort::OneStop);
			/* 设置流控制 */            
			SignalPort->setFlowControl(QSerialPort::NoFlowControl);
			/* 打开串口 */            
			SignalPort->open(QIODevice::ReadWrite);
			/* 设置串口缓冲区大小*/            
			SignalPort->setReadBufferSize(128);

			/* 注册回调函数 */   
			//QObject::connect(SignalPort, &QSerialPort::readyRead, this, &MainWindow::MainSerialRecvMsgEvent);
			//qDebug() << "串口在关闭状态，现在打开了" + ui->MainSerialPortNumber->currentText();             
			//qDebug() << "Port opened"; 
		}
		else {
			qDebug() << QString::fromLocal8Bit("没有可用串口，请重新尝试扫描串口");
			//QMessageBox::warning(NULL,tr("警告"),tr("没有可用串口，请重新尝试扫描串口！"),QMessageBox::Ok);       
		}   
	}
}



bool SuperSignal::startEmit()//开始发射
{
	if (SignalPort == NULL)
	{
		qDebug() << QString::fromLocal8Bit("串口不存在");
		return false;
	}
	else if(!SignalPort->isOpen())
	{
		qDebug() << QString::fromLocal8Bit("串口未打开");
		return false;
	}


	//qDebug() << sizeof(StartSignal_frame);				//十六位输出内存值，测试用			
	//QByteArray ba;
	//ba.resize(sizeof(StartSignal_frame));
	//memcpy(ba.data(), &StartSignal_frame, sizeof(StartSignal_frame));
	//QString test = ba.toHex();
	//qDebug() << test;




	SignalPort->write((char *)&StartSignal_frame,sizeof(StartSignal_frame));
	int readData = 0;
	int readNum = 0;
	//QByteArray testdata;                 //十六位输出内存值，测试用
	//SignalPort->waitForReadyRead(500);
	//testdata = SignalPort->readAll();
	//
	//QString test = testdata.toHex();
	//qDebug() << test;

	//QByteArray testdata2;              //十六位输出内存值，测试用
	//SignalPort->waitForReadyRead(500);

	//testdata2 = SignalPort->readAll();

	//QString test2 = testdata2.toHex();
	//qDebug() << test2;

	SignalPort->waitForReadyRead(500);
	readNum = SignalPort->read(buffer,128);
	readData = readData + readNum;
	while (readNum>0)
	{
		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer+readNum, 128);
		readData = readData + readNum;
	}

	qDebug() <<"readData = "<<readData;        //十六位输出内存值，测试用
	//QByteArray ba;
	//ba.resize(readData);
	//memcpy(ba.data(), &buffer, readData);
	//QString test = ba.toHex();
	//qDebug() << test;


	for(int i = 0 ; i<= readData - sizeof(Startresponse_frame) ;i++)
	{
		if (!memcmp(buffer, &Startresponse_frame,sizeof(Startresponse_frame)))
		{
			qDebug() << "start emit";
			return true;
		}
	}

	//QMessageBox::warning(NULL, tr("警告"), tr("发射开启失败"), QMessageBox::Ok);
	qDebug() << "Emit false";
	return false;
}

bool SuperSignal::stopEmit()//停止发射
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	SignalPort->write((char *)&StopSignal_frame, sizeof(StopSignal_frame));
	int readData = 0;
	int readNum = 0;

	SignalPort->waitForReadyRead(500);
	readNum = SignalPort->read(buffer, 128);
	readData = readData + readNum;
	while (readNum > 0)         //反复读取串口直到读不出任何数据
	{
		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer + readNum, 128);
		readData = readData + readNum;
	}

	for (int i = 0; i <= readData - sizeof(Stopresponse_frame); i++)
	{
		if (!memcmp(buffer, &Stopresponse_frame, sizeof(Stopresponse_frame)))
		{
			qDebug() << "stop emit";
			return true;
		}
	}

	QMessageBox::warning(NULL, tr("警告"), tr("发射停止失败"), QMessageBox::Ok);
	return false;
}

bool SuperSignal::setVotage(int Voltage) //设置发射电压
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	//0x00 0x00 0xFF 0x00 ->8
	//0x00 0x00 0x00 0xFF
	//位移操作
	ParaSet_frame.voltage_H = (Voltage & 0x0000FF00)>>8;
	ParaSet_frame.voltage_L = Voltage & 0x000000FF;
	CRC = crc16((uint8_t *)&ParaSet_frame, sizeof(ParaSet_frame) - 2);
	ParaSet_frame.CRC_code_H = (CRC & 0xFF00) >> 8;
	ParaSet_frame.CRC_code_L = CRC & 0x00FF;

	

	//HTONL(Voltage);
	//Voltage = HTONL(Voltage);
	//qDebug() <<"Voltage= "<< Voltage;        //十六位输出内存值，测试用
	//qDebug() << "tempVoltage= " << tempVoltage;

	QByteArray ba;
	ba.resize(sizeof(ParaSet_frame));
	memcpy(ba.data(), &ParaSet_frame, sizeof(ParaSet_frame));
	//memcpy(ba.data(), &Voltage, 4);
	QString test = ba.toHex();
	qDebug() << test;


	SignalPort->write((char *)&ParaSet_frame, sizeof(ParaSet_frame));
	int readData = 0;
	int readNum = 0;

	SignalPort->waitForReadyRead(500);
	readNum = SignalPort->read(buffer, 128);
	readData = readData + readNum;
	while (readNum > 0)         //反复读取串口直到读不出任何数据
	{
		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer + readNum, 128);
		readData = readData + readNum;
	}

	for (int i = 0; i <= readData - sizeof(ParaSetResponse_frame); i++)
	{
		if (!memcmp(buffer, &ParaSetResponse_frame, sizeof(ParaSetResponse_frame)))
		{
			qDebug() << "Voltage Setting Succeed !";
			return true;
		}
	}

	qDebug() << "Voltage Setting failed !";
	return false;
}

bool SuperSignal::setEmitPeriod(int Period)//设置发射周期
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	//位移操作
	ParaSet_frame.period_H = (Period & 0x0000FF00) >> 8;
	ParaSet_frame.period_L = Period & 0x000000FF;
	CRC = crc16((uint8_t *)&ParaSet_frame, sizeof(ParaSet_frame) - 2);
	ParaSet_frame.CRC_code_H = (CRC & 0xFF00) >> 8;
	ParaSet_frame.CRC_code_L = CRC & 0x00FF;

	//QByteArray ba;
	//ba.resize(sizeof(ParaSet_frame));
	//memcpy(ba.data(), &ParaSet_frame, sizeof(ParaSet_frame));
	//QString test = ba.toHex();
	//qDebug() << test;


	SignalPort->write((char *)&ParaSet_frame, sizeof(ParaSet_frame));
	int readData = 0;
	int readNum = 0;

	SignalPort->waitForReadyRead(500);
	readNum = SignalPort->read(buffer, 128);
	readData = readData + readNum;
	while (readNum > 0)         //反复读取串口直到读不出任何数据
	{
		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer + readNum, 128);
		readData = readData + readNum;
	}

	for (int i = 0; i <= readData - sizeof(ParaSetResponse_frame); i++)
	{
		if (!memcmp(buffer, &ParaSetResponse_frame, sizeof(ParaSetResponse_frame)))
		{
			qDebug() << "EmitPeriod Setting Succeed !";
			return true;
		}
	}

	qDebug() << "EmitPeriod Setting failed !";
	return false;
}

bool SuperSignal::setPulseWidth(int Width)//设置脉冲宽度
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	//位移操作
	ParaSet_frame.pulsewidth_H = (Width & 0x0000FF00) >> 8;
	ParaSet_frame.pulsewidth_L = Width & 0x000000FF;
	CRC = crc16((uint8_t *)&ParaSet_frame, sizeof(ParaSet_frame) - 2);
	ParaSet_frame.CRC_code_H = (CRC & 0xFF00) >> 8;
	ParaSet_frame.CRC_code_L = CRC & 0x00FF;

	//QByteArray ba;
	//ba.resize(sizeof(ParaSet_frame));
	//memcpy(ba.data(), &ParaSet_frame, sizeof(ParaSet_frame));
	//QString test = ba.toHex();
	//qDebug() << test;


	SignalPort->write((char *)&ParaSet_frame, sizeof(ParaSet_frame));
	int readData = 0;
	int readNum = 0;

	SignalPort->waitForReadyRead(500);
	readNum = SignalPort->read(buffer, 128);
	readData = readData + readNum;
	while (readNum > 0)         //反复读取串口直到读不出任何数据
	{
		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer + readNum, 128);
		readData = readData + readNum;
	}

	for (int i = 0; i <= readData - sizeof(ParaSetResponse_frame); i++)
	{
		if (!memcmp(buffer, &ParaSetResponse_frame, sizeof(ParaSetResponse_frame)))
		{
			qDebug() << "PulseWidth Setting Succeed !";
			return true;
		}
	}

	qDebug() << "PulseWidth Setting failed !";
	return false;
}

bool SuperSignal::setAll(int Voltage, int Period, int Width)	//一次性设置三项参数
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	//位移操作
	ParaSet_frame.voltage_H = (Voltage & 0x0000FF00) >> 8;
	ParaSet_frame.voltage_L = Voltage & 0x000000FF;

	//位移操作
	ParaSet_frame.period_H = (Period & 0x0000FF00) >> 8;
	ParaSet_frame.period_L = Period & 0x000000FF;

	//位移操作
	ParaSet_frame.pulsewidth_H = (Width & 0x0000FF00) >> 8;
	ParaSet_frame.pulsewidth_L = Width & 0x000000FF;

	//合成校验码
	CRC = crc16((uint8_t *)&ParaSet_frame, sizeof(ParaSet_frame) - 2);
	ParaSet_frame.CRC_code_H = (CRC & 0xFF00) >> 8;
	ParaSet_frame.CRC_code_L = CRC & 0x00FF;

	//QByteArray ba;
	//ba.resize(sizeof(ParaSet_frame));
	//memcpy(ba.data(), &ParaSet_frame, sizeof(ParaSet_frame));
	//QString test = ba.toHex();
	//qDebug() << test;


	SignalPort->write((char *)&ParaSet_frame, sizeof(ParaSet_frame));
	int readData = 0;
	int readNum = 0;

	SignalPort->waitForReadyRead(500);
	readNum = SignalPort->read(buffer, 128);
	readData = readData + readNum;
	while (readNum > 0)         //反复读取串口直到读不出任何数据
	{
		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer + readNum, 128);
		readData = readData + readNum;
	}

	for (int i = 0; i <= readData - sizeof(ParaSetResponse_frame); i++)
	{
		if (!memcmp(buffer, &ParaSetResponse_frame, sizeof(ParaSetResponse_frame)))
		{
			qDebug() << "Setting Succeed !";
			return true;
		}
	}

	qDebug() << "setAll Setting failed !";
	return false;
}

bool SuperSignal::setExtTrig(bool ExTrig)
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	if (ExTrig)
	{
		SignalPort->write((char*)& Startextrig_frame, sizeof(Startextrig_frame));
		int readData = 0;
		int readNum = 0;

		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer, 128);
		readData = readData + readNum;
		while (readNum > 0)         //反复读取串口直到读不出任何数据
		{
			SignalPort->waitForReadyRead(500);
			readNum = SignalPort->read(buffer + readNum, 128);
			readData = readData + readNum;
		}

		for (int i = 0; i <= readData - sizeof(Startextrigrespons_frame); i++)
		{
			if (!memcmp(buffer, &Startextrigrespons_frame, sizeof(Startextrigrespons_frame)))
			{
				qDebug() << "StartExtrig";
				return true;
			}
		}
		qDebug() << "StartExtrig failed";

	}
	else
	{
		SignalPort->write((char*)& Stopextrig_frame, sizeof(Stopextrig_frame));
		int readData = 0;
		int readNum = 0;

		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer, 128);
		readData = readData + readNum;
		while (readNum > 0)         //反复读取串口直到读不出任何数据
		{
			SignalPort->waitForReadyRead(500);
			readNum = SignalPort->read(buffer + readNum, 128);
			readData = readData + readNum;
		}

		for (int i = 0; i <= readData - sizeof(Stopextrigrespons_frame); i++)
		{
			if (!memcmp(buffer, &Stopextrigrespons_frame, sizeof(Stopextrigrespons_frame)))
			{
				qDebug() << "StopExtrig";
				return true;
			}
		}
		qDebug() << "StopExtrig failed";
		
	}
	return false;
}

//设置增益
bool SuperSignal::setRefGain(int Gain)
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	if (Gain)
	{
		SignalPort->write((char*)& StartRefgain_frame, sizeof(StartRefgain_frame));
		int readData = 0;
		int readNum = 0;

		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer, 128);
		readData = readData + readNum;
		while (readNum > 0)         //反复读取串口直到读不出任何数据
		{
			SignalPort->waitForReadyRead(500);
			readNum = SignalPort->read(buffer + readNum, 128);
			readData = readData + readNum;
		}

		for (int i = 0; i <= readData - sizeof(StartRefgainrespons_frame); i++)
		{
			if (!memcmp(buffer, &StartRefgainrespons_frame, sizeof(StartRefgainrespons_frame)))
			{
				qDebug() << "Start Gain";
				return true;
			}
		}
		qDebug() << "Start Gain failed";

	}
	else
	{
		SignalPort->write((char*)& StopRefgain_frame, sizeof(StopRefgain_frame));
		int readData = 0;
		int readNum = 0;

		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer, 128);
		readData = readData + readNum;
		while (readNum > 0)         //反复读取串口直到读不出任何数据
		{
			SignalPort->waitForReadyRead(500);
			readNum = SignalPort->read(buffer + readNum, 128);
			readData = readData + readNum;
		}

		for (int i = 0; i <= readData - sizeof(StopRefgainrespons_frame); i++)
		{
			if (!memcmp(buffer, &StopRefgainrespons_frame, sizeof(StopRefgainrespons_frame)))
			{
				qDebug() << "Stop Gain";
				return true;
			}
		}	
		qDebug() << "Stop Gain failed";

	}
	return false;
}

bool SuperSignal::setTraGain(int Gain)
{
	if (SignalPort == NULL)
	{
		qDebug() << "串口不存在";
		return false;
	}
	else if (!SignalPort->isOpen())
	{
		qDebug() << "串口未打开";
		return false;
	}

	if (Gain)
	{
		SignalPort->write((char*)& StartTragain_frame, sizeof(StartTragain_frame));
		int readData = 0;
		int readNum = 0;

		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer, 128);
		readData = readData + readNum;
		while (readNum > 0)         //反复读取串口直到读不出任何数据
		{
			SignalPort->waitForReadyRead(500);
			readNum = SignalPort->read(buffer + readNum, 128);
			readData = readData + readNum;
		}

		for (int i = 0; i <= readData - sizeof(StartTragainrespons_frame); i++)
		{
			if (!memcmp(buffer, &StartTragainrespons_frame, sizeof(StartTragainrespons_frame)))
			{
				qDebug() << "Start Gain";
				return true;
			}
		}
		qDebug() << "Start Gain failed";

	}
	else
	{
		SignalPort->write((char*)& StopTragain_frame, sizeof(StopTragain_frame));
		int readData = 0;
		int readNum = 0;

		SignalPort->waitForReadyRead(500);
		readNum = SignalPort->read(buffer, 128);
		readData = readData + readNum;
		while (readNum > 0)         //反复读取串口直到读不出任何数据
		{
			SignalPort->waitForReadyRead(500);
			readNum = SignalPort->read(buffer + readNum, 128);
			readData = readData + readNum;
		}

		for (int i = 0; i <= readData - sizeof(StopTragainrespons_frame); i++)
		{
			if (!memcmp(buffer, &StopTragainrespons_frame, sizeof(StopTragainrespons_frame)))
			{
				qDebug() << "Stop Gain";
				return true;
			}
		}
		qDebug() << "Stop Gain failed";

	}
	return false;
}


void SuperSignal::My_qsleep(unsigned int delay)
{
	QDateTime End_time = QDateTime::currentDateTime().addMSecs(delay);
	while (QDateTime::currentDateTime() <= End_time)
	{

	}
}



//CRC校验
const unsigned char auchCRCHi[] = {
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81,
0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
0x40
};

/* Table of CRC values for low-order unsigned char    */
const unsigned char auchCRCLo[] = {
0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4,
0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD,
0x1D, 0x1C, 0xDC, 0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7,
0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE,
0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2,
0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB,
0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0, 0x50, 0x90, 0x91,
0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88,
0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80,
0x40
};
uint16_t SuperSignal::crc16(uint8_t* puchMsg, uint16_t usDataLen)
{
	unsigned char uchCRCHi = 0xFF;
	unsigned char uchCRCLo = 0xFF;
	unsigned int  uIndex;
	while (usDataLen--) {
		uIndex = uchCRCHi ^ *puchMsg++;
		uchCRCHi = uchCRCLo ^ auchCRCHi[uIndex];
		uchCRCLo = auchCRCLo[uIndex];
	}
	return (((unsigned int)(uchCRCHi) << 8) | uchCRCLo);
}

