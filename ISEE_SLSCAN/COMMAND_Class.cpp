#include "COMMAND_Class.h"



COMMAND_Class::COMMAND_Class(QObject* parent):_commandSocket(nullptr)
{
	connect(&_commandSocket, &QTcpSocket::connected, this, &COMMAND_Class::Connected);
	connect(&_commandSocket, &QTcpSocket::disconnected, this, &COMMAND_Class::Disconnected);
	connect(&_timeoutTimer, &QTimer::timeout, this, &COMMAND_Class::ConnectTimeout);
}


COMMAND_Class::~COMMAND_Class()
{
		sendCommand(QString("Set close_dev"));
		_commandSocket.close();
		//delete(_commandSocket);

}

void COMMAND_Class::TryToConnectWithIP(QString IPaddress)  //尝试同设备进行连接
{
	//_commandSocket=new QTcpSocket();
	_commandSocket.connectToHost(IPaddress, 2202);
	_timeoutTimer.setSingleShot(true);
	_timeoutTimer.start(10000);
}


void COMMAND_Class::Connected()    //连接成功
{
	if (_commandSocket.state() == QAbstractSocket::ConnectedState)
	{
		_timeoutTimer.stop();
		emit connectStatus(1);
	}
}
void COMMAND_Class::Disconnected()  //连接失败
{
	_commandSocket.close();
	_timeoutTimer.stop();
	emit connectStatus(0);
}

void COMMAND_Class::ConnectTimeout()//连接超时
{
	_commandSocket.abort();
	emit connectStatus(-1);
}

void COMMAND_Class::sendCommand(QString commandString)    //命令发送函数
{
	if (_commandSocket.state() == QAbstractSocket::ConnectedState) {

		_commandSocket.readAll(); // clear receive buffer.
		_commandSocket.write((commandString + "\r\n\r\n").toLatin1());
		_commandSocket.flush();

		// wait for response.
		QString rcvData;
		while (_commandSocket.waitForReadyRead(5000)) {
			rcvData.append(_commandSocket.readAll());
			if (rcvData.right(4) == "\r\n\r\n") {
				QStringList lst = rcvData.split("\r\n\r\n", QString::SkipEmptyParts);
				if (lst.size() > 1) {
					qDebug() << "error multiple response.";
				}
				if (lst.size() == 1) {
					auto smp = lst[0].simplified();
					qDebug() << lst[0];
					emit responseGot(lst[0]);
					return;
				}
				break;
			}
		}
		emit responseGot("timeout");
		qDebug() << "no response";
	}
}


void COMMAND_Class::sendCommandSync(QString commandString, QString& response)  //命令发送函数（带同步反馈）
{

	if (_commandSocket.state() == QAbstractSocket::ConnectedState) {
		_commandSocket.readAll(); // clear receive buffer.
		_commandSocket.write((commandString + "\r\n\r\n").toLatin1());
		_commandSocket.flush();

		// wait for response.
		QString rcvData;
		while (_commandSocket.waitForReadyRead(5000)) {
			rcvData.append(_commandSocket.readAll());
			if (rcvData.right(4) == "\r\n\r\n") {
				QStringList lst = rcvData.split("\r\n\r\n", QString::SkipEmptyParts);
				if (lst.size() > 1) {
					qDebug() << "error multiple response.";
				}
				if (lst.size() == 1) {
					auto smp = lst[0].simplified();
					qDebug() << lst[0];
					response = lst[0];
					return;
				}
				break;
			}
		}
		response = "no response";
	}
}

int  COMMAND_Class::getPEDeviceNumber()
{
	//QMutexLocker m_lock(&m_mutex);
	QString response;
	sendCommandSync("get fe_info", response);

	qDebug() << response;

	QStringList pe_info_list = response.split("\r\n");

	for (auto &pe_info : pe_info_list) {
		QRegularExpression re("FE(\\d+)\\s+(\\d+)\\s+(\\d+)\\s+(\\d+)");
		QRegularExpressionMatch match = re.match(pe_info);
		if (match.hasMatch()) {
			if (match.captured(2).toInt() == 8) {
				return COMMAND_Class::_pe8_device_number;
			}
			else if (match.captured(2).toInt() == 1) {
				return COMMAND_Class::_pe2_device_number;
			}
		}
	}
	return COMMAND_Class::_pe_invalidate_device;
}
