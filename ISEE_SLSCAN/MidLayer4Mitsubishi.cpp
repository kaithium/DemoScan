#include "MidLayer4Mitsubishi.h"

midlayermitsubishi::midlayermitsubishi():_MitusbishiSocket(nullptr)
{}

midlayermitsubishi::~midlayermitsubishi()
{
	if (_MitusbishiSocket)
	{
		_MitusbishiSocket->close();
		delete _MitusbishiSocket;
		_MitusbishiSocket = nullptr;
	}
}


void midlayermitsubishi::TryToConnectWithIP(QString IPaddress)  //尝试同设备进行连接
{
	//qDebug() << "From  DATA_Class thread: " << QThread::currentThreadId();
	_MitusbishiSocket = new QTcpSocket();
	_MitusbishiSocket->connectToHost(IPaddress, 2000);

	connect(_MitusbishiSocket, &QTcpSocket::connected, this, &midlayermitsubishi::Connected);
	connect(_MitusbishiSocket, &QTcpSocket::disconnected, this, &midlayermitsubishi::Disconnected);
	_timeoutTimer = new QTimer();
	_timeoutTimer->setSingleShot(true);
	_timeoutTimer->start(10000);
	connect(_timeoutTimer, &QTimer::timeout, this, &midlayermitsubishi::ConnectTimeout);
}


void midlayermitsubishi::Connected()    //连接成功
{
	if (_MitusbishiSocket->state() == QAbstractSocket::ConnectedState)
	{
		_timeoutTimer->stop();

		
		_BTLayer.startWithSocket(_MitusbishiSocket);//网络通道转交给底层

		//InitMitsubishi();  //底层初始化
		emit connectStatus(1);
	}
}

void midlayermitsubishi::Disconnected()  //连接失败
{
	_MitusbishiSocket->close();
	_timeoutTimer->stop();
	emit connectStatus(0);
}

void midlayermitsubishi::ConnectTimeout()//连接超时
{
	_MitusbishiSocket->abort();
	emit connectStatus(-1);
}



int  midlayermitsubishi::InitMitsubishi()
{
	
	backOrigin();

	return 1;
}

int midlayermitsubishi::setXSpeed(int speed)
{
	_Para.Xspeed = speed;
	if (checkXavailable()==1)
	{
		_BTLayer.WriteData((char *)XspeedCode, _Para.Xspeed);
		return 1;
	}
	return 0;
}


int midlayermitsubishi::moveX(double distance)
{
	if (checkXavailable()==1)           //x轴已经准备好了
	{
		_BTLayer.ReadData((char *)XpositionCode, _Para.Xposition);

		//if (_Para.Xposition + distance * 10 < 0)
		//	return -3; // 如果移动距离超出范围

		_Para.Xposition = _Para.Xposition + distance * 10;
		//_Para.Xposition = distance * 10;
	//	if (_Para.Xorigin)
	//		return -2; //需要初始化
		if(_BTLayer.WriteData((char *)XaxisCode, _Para.Xposition) == 1 && _BTLayer.WriteData((char *)XstartCode, 1) == 1)
			return 1;  //开始移动
	}
	return 0; // 系统还未准备好
}

int midlayermitsubishi::moveXposition(int xpos)
{
	if (checkXavailable() == 1)           //x轴已经准备好了
	{
		if (_BTLayer.WriteData((char *)XaxisCode, xpos) == 1 && _BTLayer.WriteData((char *)XstartCode, 1) == 1)
			return 1;
	}
	return 0;
}


int midlayermitsubishi::checkXavailable()
{
	int data;
	if (_BTLayer.ReadData((char *)XavailableCode, data) == 1)
		return data;
	
	return -1;//读取失败
}

int midlayermitsubishi::checkXorigin()
{
	int data;
	if (_BTLayer.ReadData((char *)XoriginCode, data) == 1)
		return data;

	return -1;//读取失败
}

int midlayermitsubishi::getXposition()
{
	int data;
	if (_BTLayer.ReadData((char*)XpositionCode, data) == 1)
	{
		_Para.Xposition = data;
		return data;

	}

	return -1;//读取失败
}

int midlayermitsubishi::getXnum()
{
	int Num = 0;

	if (_BTLayer.ReadData((char *)XnumCode, Num) != 1)
		Num = -1;

	return Num;
}

int midlayermitsubishi::setXnum(int Num)
{
	return _BTLayer.WriteData((char *)XnumCode, Num);
}

int midlayermitsubishi::setYSpeed(int speed)
{
	_Para.Yspeed = speed;
	if (checkYavailable()==1)
	{
		_BTLayer.WriteData((char *)YspeedCode, _Para.Yspeed);
		return 1;
	}
	return 0;
}


int midlayermitsubishi::moveY(double distance)
{
	if (checkYavailable()==1)           //y轴已经准备好了
	{
		_BTLayer.ReadData((char *)YpositionCode,_Para.Yposition);
		
		//if (_Para.Yposition + distance * 10 < 0)
		//	return -3; // 如果移动距离超出范围

		_Para.Yposition = _Para.Yposition + distance * 10;

	//	if (_Para.Yorigin)
	//		return -2; //需要初始化

		if (_BTLayer.WriteData((char *)YaxisCode, _Para.Yposition) == 1 && _BTLayer.WriteData((char *)YstartCode, 1) == 1)
			return 1;  //开始移动
	}
	return 0; // 系统还未准备好
}


int midlayermitsubishi::moveYposition(int ypos)
{
	if (checkYavailable() == 1)           //y轴已经准备好了
	{
		if (_BTLayer.WriteData((char *)YaxisCode, ypos) == 1 && _BTLayer.WriteData((char *)YstartCode, 1) == 1)
			return 1;
	}
	return 0;
}

int midlayermitsubishi::checkYavailable()
{
	int data = 0;
	if (_BTLayer.ReadData((char *)YavailableCode, data) == 1)
		return data;

	return -1;//读取失败
}

int midlayermitsubishi::checkYorigin()
{
	int data = 0 ;
	if (_BTLayer.ReadData((char *)YoriginCode, data) == 1)
		return data;

	return -1;//读取失败
}

int midlayermitsubishi::getYposition()
{
	int data;
	if (_BTLayer.ReadData((char*)YpositionCode, data) == 1)
	{
		_Para.Yposition = data;
		return data;
	}
		

	return -1;//读取失败
}

int midlayermitsubishi::getYnum()
{
	int Num = 0;

	if (_BTLayer.ReadData((char *)YnumCode, Num) != 1)
		Num = -1;

	return Num;
}

int midlayermitsubishi::setYnum(int Num)
{
	return _BTLayer.WriteData((char *)YnumCode, Num);
}

int midlayermitsubishi::getposition()
{
	int data;
	int getted = 1;  //用来返回是否获取成功    1成功，-1失败

	if (_BTLayer.ReadData((char *)XpositionCode, data) == 1)
	{
		_Para.Xposition = data;
	}
	else
	{
		getted = -1;
	}
		

	if (_BTLayer.ReadData((char *)YpositionCode, data) == 1)
	{
		_Para.Yposition = data;
	}
	else
	{
		getted = -1;
	}

	return getted;

}



int midlayermitsubishi::checkavailable()
{
	int Xav = 0;
	int Yav = 0;

	int getted = 1;

	if (_BTLayer.ReadData((char *)XavailableCode, Xav) != 1)
		getted = -1;

	if (_BTLayer.ReadData((char *)YavailableCode, Yav) != 1)
		getted = -1;

	if (getted)
		return Xav&&Yav;
	return getted;


}


int midlayermitsubishi::backOrigin()     //回原点
{

	return _BTLayer.WriteData((char *)AxisResetCode, 1);
}

int midlayermitsubishi::forceStop()       //强制停止
{

	return _BTLayer.WriteData((char *)BreakDownCode, 1);
}

int midlayermitsubishi::checkLimiterStatus()                    //查询模组限制状态
{
	int status = 0;

	if (_BTLayer.ReadData((char *)LimiterStatusCode, status) != 1)
		status = -1;

	qDebug() << "checkLimiterStatus:" << status << endl;

	return status;

}