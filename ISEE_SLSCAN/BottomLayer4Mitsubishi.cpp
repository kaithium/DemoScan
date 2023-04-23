#include "BottomLayer4Mitsubishi.h"

bottomlayermitsubishi::bottomlayermitsubishi()
{
	memset(buffer, 0, 200 * sizeof(char));
}

bottomlayermitsubishi::~bottomlayermitsubishi()
{

}


void bottomlayermitsubishi::startWithSocket(QTcpSocket* MitusbishiSocket)
{
	if (_MitusbishiSocket == MitusbishiSocket)
		return;
	_MitusbishiSocket = MitusbishiSocket;
}

int bottomlayermitsubishi::ReadData(char Commandcode[6], int &data)
{
	MitusbishiCommand Command;
	MitusbishiAnswer Answer;

	char RequestLenth[4] = { '0','0','1','8' };              //请求数据长度
	char AnswerLenth[4] = { '0','0','0','8' };              //应答数据长度
	memcpy(Command.DataNumber, Commandcode,6);
	memcpy(Command.Instruction, ReadCode,4);
	memcpy(Command.Head.RequestDataLenth, RequestLenth, 4);
	memcpy(Answer.Head.RequestDataLenth, AnswerLenth, 4);
	Answer.Head.ViceFrameHead[0] = 'D';


	if (_MitusbishiSocket&&_MitusbishiSocket->state() == QAbstractSocket::ConnectedState)
	{
		_MitusbishiSocket->readAll();        //清除所有在缓存信息
		_MitusbishiSocket->write((char *)&Command,sizeof(MitusbishiCommand));
		_MitusbishiSocket->flush();

		// wait for response.
		int datanum = 0;
		int readed = 0;
		while (_MitusbishiSocket->waitForReadyRead(5000))
		{
			if (!_MitusbishiSocket->isReadable()) {
				//socket不可读
				return -2;
			}

			readed = (size_t)_MitusbishiSocket->read(buffer + datanum, 50);

			if (readed>0)
				datanum = datanum + readed;

			if (datanum >= 200)
			{
				//溢出
				return -3;
			}

			if (datanum >= 26 && readed > 0)
			{
				if (IsMatch(buffer+datanum - 26, (char *)&Answer, 22))
				{
					if (ASC2Int16(data, buffer+datanum - 4 ))
					{
						return 1;   //数据读取成功
					}
					else
					{
						return -1;   //数据格式有误
					}
				}
			}


		}
		return -4;  //超时
	}
	return -5;//连接不存在
}

int bottomlayermitsubishi::WriteData(char Commandcode[6], int data)
{
	MitusbishiCommand Command;
	MitusbishiAnswer Answer;
	char RequestLenth[4] = { '0','0','1','C' };              //请求数据长度
	char AnswerLenth[4] = { '0','0','0','4' };              //应答数据长度
	char chardata[4];
	memcpy(Command.DataNumber, Commandcode, 6);
	memcpy(Command.Instruction, WriteCode, 4);
	memcpy(Command.Head.RequestDataLenth, RequestLenth, 4);
	memcpy(Answer.Head.RequestDataLenth, AnswerLenth, 4);
	Answer.Head.ViceFrameHead[0] = 'D';

	if (_MitusbishiSocket&&_MitusbishiSocket->state() == QAbstractSocket::ConnectedState)
	{
		if (!Int2ASC16(data, chardata))
			return -1;     //数据格式有误

		_MitusbishiSocket->readAll();        //清除所有在缓存信息
		_MitusbishiSocket->write((char *)&Command, sizeof(MitusbishiCommand));
		_MitusbishiSocket->write(chardata,4);
		_MitusbishiSocket->flush();

		// wait for response.
		int datanum = 0;
		int readed = 0;
		while (_MitusbishiSocket->waitForReadyRead(5000))
		{
			if (!_MitusbishiSocket->isReadable()) {
				//socket不可读
				return -2;
			}

			readed = (size_t)_MitusbishiSocket->read(buffer+datanum, 50);

			if (readed>0)
				datanum = datanum + readed;
			if (datanum >= 200)
			{
				//溢出
				return -3;
			}

			if (datanum >= 22 && readed > 0)
			{
				if (IsMatch(buffer+datanum - 22, (char *)&Answer, 22))
				{
					return 1;   //数据写入成功
				}
			}
		}
		return -4;  //超时
	}
	return -5;   //连接不存在
}


int bottomlayermitsubishi::Char2Int16(char src)
{
	if ('0' <= src && '9' >= src)
	{
		return src - '0';
	}
	else if ('A' <= src && 'F' >= src)
	{
		return src - 'A' + 10;
	}
	else if ('a' <= src && 'f' >= src)
	{
		return src - 'a' + 10;
	}
	return 0;
}

char bottomlayermitsubishi::Int2Char16(int src)
{
	if (0 <= src && 9 >= src)
	{
		return src + '0';
	}
	else if (10 <= src && 15 >= src)
	{
		return src + 'A' - 10;
	}
	return -1;
}


int bottomlayermitsubishi::Int2ASC16(int &Num, char Num16[4])
{
	if (Num < 0 || Num>65535)
	{
		return -1;
	}

	Num16[3] = Int2Char16(Num % 16);
	Num16[2] = Int2Char16(Num/16 % 16);
	Num16[1] = Int2Char16(Num / 16 / 16 % 16);
	Num16[0] = Int2Char16(Num / 16 / 16 / 16);
	return 1;
}


int bottomlayermitsubishi::ASC2Int16(int &Num, char Num16[4])
{
	Num = Char2Int16(Num16[0]) * 16 * 16 * 16 + Char2Int16(Num16[1]) * 16 * 16 + Char2Int16(Num16[2]) * 16 + Char2Int16(Num16[3]);
	return 1;
}

int bottomlayermitsubishi::IsMatch(char A[], char B[], int Num)
{
	for (int i = 0; i < Num; i++)
	{
		if (A[i]!= B[i])
			return 0;
	}
	return 1;
}