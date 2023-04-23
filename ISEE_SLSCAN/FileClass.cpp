#include "FileClass.h"


FileClass::FileClass()
{
	
	head_.DataVersion = 1.0;
	head_.DataMode = 'a';

	//head_.StartYear;
	//head_.StartMonth;
	//head_.StartHour;
	//head_.StartMin;
	//head_.StartSec;
	//head_.EndYear;
	//head_.EndMonth;
	//head_.EndHour;
	//head_.EndMin;
	//head_.EndSec;


	head_.StartTime;
	//head_.EndTime;

	head_.Xposition;
	head_.Yposition;
	head_.Xrange;
	head_.Yrange;
	head_.Xprecision;
	head_.Yprecision;
	head_.Xspeed;
	head_.Yspeed;

	head_.EmitVoltage;
	head_.RepeatPeriod;
	head_.PulseWidth;
	head_.SamplingFrequency;
	head_.SamplingNum;

	head_.TimePeriod;

	
}

FileClass::~FileClass()
{

}

void FileClass::Test()
{
	SetStartTime();
	//SetEndTime();
	qDebug()<<sizeof(head_);
}


void FileClass::SetDir(QString Dir)
{
	FileDir_ = Dir;
}

void FileClass::SetName(QString Name)
{
	Name_ = Name;
}

bool FileClass::CreateDataFile()
{
	//QFileInfo fileinfo(FileDir_);
	SetStartTime();

	QDir path;
	if (!path.exists(FileDir_))
	{
		path.mkpath(FileDir_);
	}

	//QString FileLoc = FileDir_ + "\\"+ Name_ + ".ISEE";
	QString FileLoc;
	if (head_.DataMode == 'a')
	{
		if (FileDir_.endsWith("/"))
		{
			FileLoc = FileDir_ + Name_ + QString(".ISEE");
		}
		else
		{
			FileLoc = FileDir_ + QString("/") + Name_ + QString(".ISEE");
		}
	}
	else if (head_.DataMode == 'b')
	{
		if (FileDir_.endsWith("/"))
		{
			FileLoc = FileDir_ + Name_ + QString(".ICEE");
		}
		else
		{
			FileLoc = FileDir_ + QString("/") + Name_ + QString(".ICEE");
		}
	}



	qDebug() << "FileLoc = "<< FileLoc;


	QFile file(FileLoc);

	file.open(QIODevice::WriteOnly | QIODevice::Truncate);
	if (file.exists())
	{
		//qdatastream creatfileinfo(&file);
		//memcpy(FileInfoBuffer,&Info,sizeof(Info));
		file.write((char*)& head_, sizeof(head_));
		file.close();
	}
	else
	{
		qDebug() << "dataFile creat failed";
		return false;
	}
	return true;
}

bool FileClass::SetStartTime()
{
	head_.StartTime = QDateTime::currentDateTime();
	qDebug() << "Start Time:" << head_.StartTime.toString("MM-dd-yyyy  hh:mm:ss");
	return true;
}

//bool FileClass::SetEndTime()
//{
//	head_.EndTime = QDateTime::currentDateTime();
//	return true;
//}

bool FileClass::SetLineNumMark(int Num)
{
	QDir path;

	if (!path.exists(FileDir_))
	{
		qDebug() << "File path is not exists!";
		return false;
	}

	//QString FileLoc = FileDir_ + "\\" + Name_ + ".ISEE";
	QString FileLoc;

	if (FileDir_.endsWith("/"))
	{
		FileLoc = FileDir_ + Name_ + QString(".ISEE");
	}
	else
	{
		FileLoc = FileDir_ + QString("/") + Name_ + QString(".ISEE");
	}



	//qDebug() << "FileLoc = " << FileLoc;


	QFile file(FileLoc);


	if (file.exists())
	{
		file.open(QIODevice::WriteOnly | QIODevice::Append);
		//qdatastream creatfileinfo(&file);
		//memcpy(FileInfoBuffer,&Info,sizeof(Info));
		//file.write((char*)& head_, sizeof(head_));
		file.write((char*)& Num, sizeof(int));
		file.close();
	}
	else
	{
		qDebug() << "File is not exists!";
		return false;
	}
	return true;
}


bool FileClass::SaveData(DataPacket &datapacket)
{
	QDir path;

	if (!path.exists(FileDir_))
	{
		qDebug() << "File path is not exists!";
		return false;
	}

	//QString FileLoc = FileDir_ + "\\" + Name_ + ".ISEE";
	QString FileLoc;

	if (FileDir_.endsWith("/"))
	{
		FileLoc = FileDir_ + Name_ + QString(".ISEE");
	}
	else
	{
		FileLoc = FileDir_ + QString("/") + Name_ + QString(".ISEE");
	}


	//qDebug() << "FileLoc = " << FileLoc;


	QFile file(FileLoc);


	if (file.exists())
	{
		file.open(QIODevice::WriteOnly | QIODevice::Append);
		//qdatastream creatfileinfo(&file);
		//memcpy(FileInfoBuffer,&Info,sizeof(Info));
		//file.write((char*)& head_, sizeof(head_));
		file.write((char*)& datapacket, sizeof(DataPacket));
		file.close();
	}
	else
	{
		qDebug() << "File is not exists!";
		return false;
	}
	return true;
}




void FileClass::SaveLine()
{

}

void FileClass::SavePic()
{

}