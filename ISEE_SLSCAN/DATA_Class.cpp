#include "DATA_Class.h"



DATA_Class::DATA_Class():_dataSocket(nullptr),_dataSource(nullptr), _emitTimer(nullptr), _reciveTimer(nullptr), _periodTimer(nullptr)
{
	_Ppackage.NumCH1 = 0;
	_Ppackage.NumCH2 = 0;
	_Ppackage.err = 0;
	is_Recode_on = false;
}


DATA_Class::~DATA_Class()
{
	stopData();
}

void DATA_Class::TryToConnectWithIP(QString IPaddress)  //尝试同设备进行连接
{
	//qDebug() << "From  DATA_Class thread: " << QThread::currentThreadId();
	_dataSocket = new QTcpSocket();
	_dataSocket->connectToHost(IPaddress, 2201);

	connect(_dataSocket, &QTcpSocket::connected, this, &DATA_Class::Connected);
	connect(_dataSocket, &QTcpSocket::disconnected, this, &DATA_Class::Disconnected);
	_timeoutTimer = new QTimer();
	_timeoutTimer->setSingleShot(true);
	_timeoutTimer->start(10000);
	connect(_timeoutTimer, &QTimer::timeout, this, &DATA_Class::ConnectTimeout);
}


void DATA_Class::Connected()    //连接成功
{
	qDebug() << "DATA_Class Connected";
	qDebug() << "Connect State"<< _dataSocket->state();
	if (_dataSocket->state() == QAbstractSocket::ConnectedState)
	{
		_timeoutTimer->stop();
		_dataSource = new MTLDQTcpSocketReadWrite(_dataSocket);
		_dataSource->begin();

		emit connectStatus(1);
	}
}

void DATA_Class::Disconnected()  //连接失败
{
	_dataSocket->close();
	_timeoutTimer->stop();
	emit connectStatus(0);
}

void DATA_Class::ConnectTimeout()//连接超时
{
	_dataSocket->abort();
	emit connectStatus(-1);
}

void DATA_Class::dataFlush()
{
	_dataSocket->flush();
}

void DATA_Class::startData()
{
	//qDebug() << "From  DATA_Class thread startData function: " << QThread::currentThreadId();
	_reciveTimer = new QTimer();
	_reciveTimer->start();       //不间断的请求数据
	connect(_reciveTimer, SIGNAL(timeout()), this, SLOT(reciveTimerEvent()));


	_emitTimer = new QTimer();
	_emitTimer->start(250);       //开始每隔0.25s向主界面发出一次数据更新的信号
	connect(_emitTimer, SIGNAL(timeout()), this, SLOT(emittimerEvent()));
}

void DATA_Class::stopData()
{
	if (_periodTimer)
	{
		_periodTimer->stop();
		delete _periodTimer;
		_periodTimer = nullptr;
	}

	is_Recode_on = false;
	_Ppackage.NumCH1 = 0;
	_Ppackage.NumCH2 = 0;

	if (_emitTimer)
	{
		_emitTimer->stop();
		delete _emitTimer;
		_emitTimer = nullptr;
	}

	if (_reciveTimer)
	{
		_reciveTimer->stop();
		delete _reciveTimer;
		_reciveTimer = nullptr;
	}

	if (_dataSource) {
		_dataSource->end();
		delete _dataSource;
		_dataSource = nullptr;
	}

	if (_dataSocket)
	{
		_dataSocket->close();
		delete _dataSocket;
		_dataSocket = nullptr;
	}


	//updata_on = false;
}

void DATA_Class::reciveTimerEvent()
{
	//qDebug() << "From  DATA_Class thread reciveTimerEvent: " << QThread::currentThreadId();
	//if(updata_on==true)
		DataUpdate();
}


void DATA_Class::DataUpdate()
{
	//	qDebug() << "DataUpdate in QThread: " << QThread::currentThreadId();
	//  QMutexLocker m_lock(&m_mutex);
	MTLDPacket package;
	X22_DataHeader *header;

	if (_dataSource) {
		auto error = _dataSource->read(package);

		if (error == ME_SUCCESS) {
			header = (X22_DataHeader *)package.get_data();
			if (header->_device == DATA_Class::_pe2_device_number ||
				header->_device == DATA_Class::_pe8_device_number)
			{ // data from PE device
				if (package.get_type() == QString("awavepe")) {
					if (header->_channel >= 1 && header->_channel <= _max_nb_pe_channesl) {
						int index = header->_channel - 1;
						if(index==0||index==1)
						{ 
							memcpy(&_peDevicesAWave[index], package.get_data() + sizeof(X22_DataHeader), sizeof(X22_Waveform));
						}
						
						if(is_Recode_on)
						{
							QMutexLocker locker(&mutex);
							if(index==0)
							{
								
								if (_Ppackage.NumCH1 < 20000)   //判断是否溢出
								{
									_Ppackage.DataCH1[_Ppackage.NumCH1] = _peDevicesAWave[0].amp0;
									_Ppackage.NumCH1 = _Ppackage.NumCH1 + 1;
									//qDebug() << "_Ppackage.NumCH1 "<<_Ppackage.NumCH1;
									//qDebug() << "编码器计数:" << "编码器 1 正向计数器:" << _peDevicesAWave[index].enc[1].fwd << "编码器 1 反向计数器:" << _peDevicesAWave[index].enc[1].rvs << "编码器 2 正向计数器:" << _peDevicesAWave[index].enc[2].fwd << "编码器 2 反向计数器:" << _peDevicesAWave[index].enc[2].rvs;

								}
								else
								{
									_Ppackage.err = 1;
									qDebug() << "_Ppackage.NumCH1 overflowed";
								}
								
							}else if(index == 1)
							{
								
								if (_Ppackage.NumCH2 < 20000)
								{
									_Ppackage.DataCH2[_Ppackage.NumCH2] = _peDevicesAWave[1].amp0;
									_Ppackage.NumCH2 = _Ppackage.NumCH2 + 1;
								}
								else
								{
									_Ppackage.err = 1;
								}

							}					 
						}
						//
						//_pe_averagers[number2Index(header->_channel)]->setData(_peDevicesAWave[index].waveP);

					}
				}
			}
		}
		else if (error == ME_ERROR) {
		}
	}
}

void DATA_Class::emittimerEvent()
{
	QMutexLocker locker(&mutex);
	//qDebug() << "From  DATA_Class thread reciveTimerEvent: " << QThread::currentThreadId();
	memcpy(_wavePack4emit.WavePack, _peDevicesAWave, sizeof(X22_Waveform) * 2);
	//qDebug() << "Emit  dataemit";
	emit  dataemit(_wavePack4emit);
}

X22_Waveform* DATA_Class::getPEChannelsAWave(int channel_number)
{
	QMutexLocker locker(&mutex);
	if (channel_number >= 1 && channel_number <= _max_nb_pe_channesl)
		return &_peDevicesAWave[channel_number-1];
	return nullptr;
}

void DATA_Class::StartRecording()   //开启数据记录
{
	qDebug() << "Start Record";
	QMutexLocker locker(&mutex);
	_Ppackage.NumCH1 = 0;
	_Ppackage.NumCH2 = 0;
	_Ppackage.err = 0;

	is_Recode_on = true;
}


void DATA_Class::StopRecording()    //停止数据记录
{
	qDebug() << "Stop Record";
	QMutexLocker locker(&mutex);
	is_Recode_on = false;
	_Ppackage.NumCH1 = 0;
	_Ppackage.NumCH2 = 0;
	_Ppackage.err = 0;
	//emit scandataemit(_Ppackage);
}

void DATA_Class::StopRecordingandEmit()    //停止数据记录并发送相应的数据包
{
	qDebug() << "Stop Record and Emit";
	QMutexLocker locker(&mutex);
	is_Recode_on = false;

	emit scandataemit(_Ppackage);  
}

void DATA_Class::ClearBuffer()  //清空数据缓存
{
	qDebug() << "Clear Buffer";
	QMutexLocker locker(&mutex);
	_dataSocket->readAll(); // clear receive buffer.
}