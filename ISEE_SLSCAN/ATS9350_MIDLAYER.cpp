#include "ATS9350_MIDLAYER.h"


ATS9350_MIDLAYER::ATS9350_MIDLAYER()
{
	_basicTimer = new QTimer(this);
	samplesPerSec = 250000000.0;
	Sample_rates = SAMPLE_RATE_250MSPS;
	////////////////////////////////////
	Transmission_inputrange = INPUT_RANGE_PM_4_V;
	Reflection_inputrange = INPUT_RANGE_PM_4_V;
	////////////////////////////////////


	postTriggerSamples = 10016;
	connect(_basicTimer,SIGNAL(timeout()),this,SLOT(BasicTimerTimeOut()));

	//connect(_basicTimer, SIGNAL(OSCSIGNAL(double[5024])), this, SIGNAL(OSCSIGNAL(double[5024])));
}


ATS9350_MIDLAYER::~ATS9350_MIDLAYER()
{
	_basicTimer->stop();
		
	if (NULL!=Newesrbuffer)
	{
		free(Newesrbuffer);
	}

	foreach(U16 * w, DataLine)
	{
		if (NULL != w) {
			free(w);
			w = NULL;
		}
	}
	DataLine.clear();
	//_DataThread.quit();
	//_DataThread.wait();
}

void ATS9350_MIDLAYER::SetInitPara(int SampleRateIndex, int TrRangeIndex, int ReRangeIndex) //设置用于初始化的参数
{
	switch (SampleRateIndex)
	{
	case 0:
		samplesPerSec = 500000000.0;  //500MHz
		Sample_rates = SAMPLE_RATE_500MSPS;
		break;
	case 1:
		samplesPerSec = 250000000.0;  //250MHz
		Sample_rates = SAMPLE_RATE_250MSPS;
		break;
	case 2:
		samplesPerSec = 100000000.0;  //100MHz
		Sample_rates = SAMPLE_RATE_100MSPS;
		break;
	case 3:
		samplesPerSec = 50000000.0;  //50MHz
		Sample_rates = SAMPLE_RATE_50MSPS;
		break;
	case 4:
		samplesPerSec = 20000000.0;  //20MHz
		Sample_rates = SAMPLE_RATE_20MSPS;
		break;
	case 5:
		samplesPerSec = 10000000.0;  //10MHz
		Sample_rates = SAMPLE_RATE_10MSPS;
		break;
	default:
		break;
	}

	switch (TrRangeIndex)
	{
	case 0:
		Transmission_inputrange = INPUT_RANGE_PM_40_MV;
		break;
	case 1:
		Transmission_inputrange = INPUT_RANGE_PM_100_MV;
		break;
	case 2:
		Transmission_inputrange = INPUT_RANGE_PM_200_MV;
		break;
	case 3:
		Transmission_inputrange = INPUT_RANGE_PM_400_MV;
		break;
	case 4:
		Transmission_inputrange = INPUT_RANGE_PM_1_V;
		break;
	case 5:
		Transmission_inputrange = INPUT_RANGE_PM_2_V;
		break;
	case 6:
		Transmission_inputrange = INPUT_RANGE_PM_4_V;
		break;
	default:
		break;
	}

	switch (ReRangeIndex)
	{
	case 0:
		Reflection_inputrange = INPUT_RANGE_PM_40_MV;
		break;
	case 1:
		Reflection_inputrange = INPUT_RANGE_PM_100_MV;
		break;
	case 2:
		Reflection_inputrange = INPUT_RANGE_PM_200_MV;
		break;
	case 3:
		Reflection_inputrange = INPUT_RANGE_PM_400_MV;
		break;
	case 4:
		Reflection_inputrange = INPUT_RANGE_PM_1_V;
		break;
	case 5:
		Reflection_inputrange = INPUT_RANGE_PM_2_V;
		break;
	case 6:
		Reflection_inputrange = INPUT_RANGE_PM_4_V;
		break;
	default:
		break;
	}
	int o;
}



//设置透射电压范围
void  ATS9350_MIDLAYER::setTransmission_SamplingVoltageRange(int RangeIndex)
{
	RETURN_CODE retCode;  //返回信息

	switch (RangeIndex)
	{
	case 0:
		Transmission_inputrange = INPUT_RANGE_PM_40_MV;
		break;
	case 1:
		Transmission_inputrange = INPUT_RANGE_PM_100_MV;
		break;
	case 2:
		Transmission_inputrange = INPUT_RANGE_PM_200_MV;
		break;
	case 3:
		Transmission_inputrange = INPUT_RANGE_PM_400_MV;
		break;
	case 4:
		Transmission_inputrange = INPUT_RANGE_PM_1_V;
		break;
	case 5:
		Transmission_inputrange = INPUT_RANGE_PM_2_V;
		break;
	case 6:
		Transmission_inputrange = INPUT_RANGE_PM_4_V;
		break;
	default:
		break;
	}

	//输入参数A设置
	retCode = AlazarInputControlEx(boardHandle,
		CHANNEL_A,
		DC_COUPLING,
		Transmission_inputrange,				//INPUT_RANGE_PM_4_V,
		IMPEDANCE_50_OHM);

	if (retCode != ApiSuccess)
	{
		qDebug() << "Error:A AlazarInputControlEx failed --" << AlazarErrorToText(retCode);
	}
}

//设置反射电压范围
void ATS9350_MIDLAYER::setReflection_SamplingVoltageRange(int RangeIndex)
{
	RETURN_CODE retCode;  //返回信息

	switch (RangeIndex)
	{
	case 0:
		Reflection_inputrange = INPUT_RANGE_PM_40_MV;
		break;
	case 1:
		Reflection_inputrange = INPUT_RANGE_PM_100_MV;
		break;
	case 2:
		Reflection_inputrange = INPUT_RANGE_PM_200_MV;
		break;
	case 3:
		Reflection_inputrange = INPUT_RANGE_PM_400_MV;
		break;
	case 4:
		Reflection_inputrange = INPUT_RANGE_PM_1_V;
		break;
	case 5:
		Reflection_inputrange = INPUT_RANGE_PM_2_V;
		break;
	case 6:
		Reflection_inputrange = INPUT_RANGE_PM_4_V;
		break;
	default:
		break;
	}

	//输入参数B设置
	retCode = AlazarInputControlEx(boardHandle,
		CHANNEL_B,
		DC_COUPLING,
		Reflection_inputrange,				//INPUT_RANGE_PM_4_V,
		IMPEDANCE_50_OHM);

	if (retCode != ApiSuccess)
	{
		qDebug() << "Error:B AlazarInputControlEx failed --" << AlazarErrorToText(retCode);
	}
}

//采样数设置
int ATS9350_MIDLAYER::setSamples(int SampleNum)
{
	RETURN_CODE retCode;  //返回信息

	switch (SampleNum)
	{
	case 0:
		if (samplesPerSec != 500000000.0)
		{
			samplesPerSec = 500000000.0;  //500MHz
			Sample_rates = SAMPLE_RATE_500MSPS;
			retCode = AlazarSetCaptureClock(
				boardHandle,						// HANDLE -- board handle
				INTERNAL_CLOCK,						// U32 -- clock source Id
				Sample_rates,				// U32 -- sample rate Id or value
				CLOCK_EDGE_RISING,					// U32 -- clock edge Id
				0									// U32 -- decimation
			);
			setDelay();
		}

		break;
	case 1:
		if (samplesPerSec != 250000000.0)
		{
			samplesPerSec = 250000000.0;  //250MHz
			Sample_rates = SAMPLE_RATE_250MSPS;
			retCode = AlazarSetCaptureClock(
				boardHandle,						// HANDLE -- board handle
				INTERNAL_CLOCK,						// U32 -- clock source Id
				Sample_rates,				// U32 -- sample rate Id or value
				CLOCK_EDGE_RISING,					// U32 -- clock edge Id
				0									// U32 -- decimation
			);
			setDelay();
		}
		break;
	case 2:
		if (samplesPerSec != 100000000.0)
		{
			samplesPerSec = 100000000.0;  //100MHz
			Sample_rates = SAMPLE_RATE_100MSPS;
			retCode = AlazarSetCaptureClock(
				boardHandle,						// HANDLE -- board handle
				INTERNAL_CLOCK,						// U32 -- clock source Id
				Sample_rates,				// U32 -- sample rate Id or value
				CLOCK_EDGE_RISING,					// U32 -- clock edge Id
				0									// U32 -- decimation
			);
			setDelay();
		}
		break;
	case 3:
		if (samplesPerSec != 50000000.0)
		{
			samplesPerSec = 50000000.0;  //50MHz
			Sample_rates = SAMPLE_RATE_50MSPS;
			retCode = AlazarSetCaptureClock(
				boardHandle,						// HANDLE -- board handle
				INTERNAL_CLOCK,						// U32 -- clock source Id
				Sample_rates,				// U32 -- sample rate Id or value
				CLOCK_EDGE_RISING,					// U32 -- clock edge Id
				0									// U32 -- decimation
			);
			setDelay();
		}
		break;
	case 4:
		if (samplesPerSec != 20000000.0)
		{
			samplesPerSec = 20000000.0;  //20MHz
			Sample_rates = SAMPLE_RATE_20MSPS;
			retCode = AlazarSetCaptureClock(
				boardHandle,						// HANDLE -- board handle
				INTERNAL_CLOCK,						// U32 -- clock source Id
				Sample_rates,				// U32 -- sample rate Id or value
				CLOCK_EDGE_RISING,					// U32 -- clock edge Id
				0									// U32 -- decimation
			);
			setDelay();
		}
		break;
	case 5:
		if (samplesPerSec != 10000000.0)
		{
			samplesPerSec = 10000000.0;  //10MHz
			Sample_rates = SAMPLE_RATE_10MSPS;
			retCode = AlazarSetCaptureClock(
				boardHandle,						// HANDLE -- board handle
				INTERNAL_CLOCK,						// U32 -- clock source Id
				Sample_rates,				// U32 -- sample rate Id or value
				CLOCK_EDGE_RISING,					// U32 -- clock edge Id
				0									// U32 -- decimation
			);
			setDelay();
		}
		break;
	default:
		break;
	}



	qDebug() << "setSamples" << AlazarErrorToText(retCode);
	return retCode;
}

//延迟设置
int ATS9350_MIDLAYER::setDelay()
{
	RETURN_CODE retCode;
	//延迟设置
	double triggerDelay_sec = 0;
	U32 triggerDelay_samples = (U32)(triggerDelay_sec * samplesPerSec + 0.5);
	retCode = AlazarSetTriggerDelay(boardHandle, triggerDelay_samples);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarSetTriggerDelay failed --" << AlazarErrorToText(retCode);
		return 0;
	}
	qDebug() << "BoardConfigure Succeed";
	return 1;
}


//安装采集卡
int ATS9350_MIDLAYER::Boardinstall()
{
	systemId = 1;
	boardId = 1;
	boardHandle = AlazarGetBoardBySystemID(systemId, boardId);
	if (boardHandle == NULL)
	{
		printf("Error: Unable to open board system Id %u board Id %u\n", systemId, boardId);
		return 0;
	}
	qDebug() << "Boardinstall Succeed";
	return 1;
}

//设置采集卡参数
int ATS9350_MIDLAYER::BoardConfigure()
{
	RETURN_CODE retCode;  //返回信息

	//samplesPerSec = 250000000.0;
	//设置采样时钟
	retCode = AlazarSetCaptureClock(
		boardHandle,						// HANDLE -- board handle
		INTERNAL_CLOCK,						// U32 -- clock source Id
		Sample_rates,				// U32 -- sample rate Id or value
		CLOCK_EDGE_RISING,					// U32 -- clock edge Id
		0									// U32 -- decimation
	);

	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarSetCaptureClock failed -- " << AlazarErrorToText(retCode);
		return 0;
	}


	//输入参数A设置
	retCode = AlazarInputControlEx(boardHandle,
		CHANNEL_A,
		DC_COUPLING,
		Transmission_inputrange,				//INPUT_RANGE_PM_4_V,
		IMPEDANCE_50_OHM);

	if (retCode != ApiSuccess)
	{
		qDebug() <<"Error:A AlazarInputControlEx failed --" << AlazarErrorToText(retCode);
		return 0;
	}

	//输入参数B设置
	retCode = AlazarInputControlEx(boardHandle,
		CHANNEL_B,
		DC_COUPLING,
		Reflection_inputrange,				//INPUT_RANGE_PM_4_V,
		IMPEDANCE_50_OHM);

	if (retCode != ApiSuccess)
	{
		qDebug() << "Error:B AlazarInputControlEx failed --" << AlazarErrorToText(retCode);
		return 0;
	}


	//设置20MHz低通滤波器
	retCode = AlazarSetBWLimit(
		boardHandle,				//采集卡句柄
		CHANNEL_A,   //CHANNEL_A,					//对应通道
		0);                         // 0 关闭, 1 开启
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error:A AlazarSetBWLimit failed --" << AlazarErrorToText(retCode);
		return 0;
	}

	//设置20MHz低通滤波器
	retCode = AlazarSetBWLimit(
		boardHandle,				//采集卡句柄
		CHANNEL_B,   //CHANNEL_B,					//对应通道
		0);                         // 0 关闭, 1 开启
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error:B AlazarSetBWLimit failed --" << AlazarErrorToText(retCode);
		return 0;
	}

	//触发设置
	//触发器设置
	retCode = AlazarSetTriggerOperation(
		boardHandle,			 //采集卡句柄
		TRIG_ENGINE_OP_J,		// 设定两个独立的触发器J K如何工作。
		TRIG_ENGINE_J,			//设置第一个触发器
		TRIG_EXTERNAL,			//设置第一个触发器对应信号源          TRIG_EXTERNAL表示外触发源
		TRIGGER_SLOPE_POSITIVE, //设置第一个触发器触发方式            TRIGGER_SLOPE_POSITIVE上升延触发   TRIGGER_SLOPE_NEGATIVE下降延触发
		153,					//第一个触发器的触发电压 取(0 255)表示（最小到最大电压）128 = 0V  
		TRIG_ENGINE_K,			//设置第二个触发器
		TRIG_DISABLE,			//设置第二个触发器对应信号源
		TRIGGER_SLOPE_POSITIVE,//设置第二个触发器触发方式
		128);					//第二个触发器的触发电压 


	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarSetTriggerOperation failed --" << AlazarErrorToText(retCode);
		return 0;
	}

	//触发信号设置
	retCode = AlazarSetExternalTrigger(boardHandle,
		DC_COUPLING,    //触发信号耦合方式     DC_COUPLING 直流耦合 AC_COUPLING 交流耦合
		ETR_5V);		//触发信号电压范围  ATS9350只支持5V 或TTL

	//触发电压值计算方式:  TriggerLevelCode = 128 + 127 * TriggerLevelVolts / InputRangeVolts.

	//触发超时设置   在此时间内未检测到触发信号会自动进行触发
	double triggerTimeout_sec = 0;
	//U32 triggerTimeout_clocks = (U32)(triggerTimeout_sec / 10.e-6 + 0.5);

	U32 triggerTimeout_clocks = 0;


	retCode = AlazarSetTriggerTimeOut(boardHandle,
										triggerTimeout_clocks);   //此参数设置为0表示禁用超时触发功能   

	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarSetTriggerTimeOut failed --" << AlazarErrorToText(retCode);
		return 0;
	}

	//延迟设置
	double triggerDelay_sec = 0;
	U32 triggerDelay_samples = (U32)(triggerDelay_sec * samplesPerSec + 0.5);
	retCode = AlazarSetTriggerDelay(boardHandle, triggerDelay_samples);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarSetTriggerDelay failed --" << AlazarErrorToText(retCode);
		return 0;
	}
	qDebug() << "BoardConfigure Succeed"; 
	return 1;

}



BOOL  ATS9350_MIDLAYER::DataAcquiring()    //数据获取
{
	RETURN_CODE retCode;  //返回信息

	// 触发前采样数  NPT模式下不存在触发前采样数
	preTriggerSamples = 0;

	// 触发后采样数 
	postTriggerSamples = 10016;

	// 每个DMA缓冲包含的记录数
	recordsPerBuffer = 1;


	// 总共需要捕捉的缓冲数
	buffersPerAcquisition = 1;

	// 需要抓取的通道
	channelMask = CHANNEL_A| CHANNEL_B;

	//计算抓取的通道数         
	channelCount = 0;
	int channelsPerBoard = 2;
	for (int channel = 0; channel < channelsPerBoard; channel++)
	{
		U32 channelId = 1U << channel;
		if (channelMask & channelId)
			channelCount++;
	}

	//获取每个采样的位数（单位bits） 和采集卡内存对应每通道采样数

	U32 maxSamplesPerChannel;  //每通道对应最大采样数
	retCode = AlazarGetChannelInfo(boardHandle, &maxSamplesPerChannel, &bitsPerSample);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarGetChannelInfo failed --" << AlazarErrorToText(retCode);
		return FALSE;
	}

	//计算每个DMA buffer的大小（单位bytes）
	bytesPerSample = (float)((bitsPerSample + 7) / 8);                   //整数相除直接截断 因此 8bit时 （8+7）/8=1  （12+7）/8=2 （16+7）/8=2
	U32 samplesPerRecord = preTriggerSamples + postTriggerSamples;
	U32 bytesPerRecord = (U32)(bytesPerSample * samplesPerRecord +
							0.5); // 由浮点转换为整形的过程加0.5相当于四舍五入
	U32 bytesPerBuffer = bytesPerRecord * recordsPerBuffer * channelCount;


	// 给DMA buffers分配内存
	BOOL success = TRUE;

	U32 bufferIndex;
	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		// Allocate page aligned memory
		BufferArray[bufferIndex] =
			(U16 *)AlazarAllocBufferU16(boardHandle, bytesPerBuffer);
		if (BufferArray[bufferIndex] == NULL)
		{
			qDebug() << "Error: Alloc " << bytesPerBuffer << " bytes failed\n";
			success = FALSE;
		}
	}

	//设置记录大小
	if (success)
	{
		retCode = AlazarSetRecordSize(boardHandle, preTriggerSamples, postTriggerSamples);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarSetRecordSize failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//设置采集卡NPT AutoDMA 采集
	if (success)
	{
		U32 recordsPerAcquisition = recordsPerBuffer * buffersPerAcquisition ;
		//U32 recordsPerAcquisition = 0x7FFFFFFF; //表示一直抓取

		U32 admaFlags = ADMA_EXTERNAL_STARTCAPTURE | ADMA_NPT;

		retCode = AlazarBeforeAsyncRead(boardHandle, channelMask, -(long)preTriggerSamples,
			samplesPerRecord, recordsPerBuffer, recordsPerAcquisition,
			admaFlags);

		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarBeforeAsyncRead failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 将缓冲区域表添加给采集卡

	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		U16 *pBuffer = BufferArray[bufferIndex];
		retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarPostAsyncBuffer " << bufferIndex << " failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 命令采集卡开始等待触发来采集
	if (success)
	{
		retCode = AlazarStartCapture(boardHandle);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarStartCapture failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//
	// 等待每个缓冲区被填满, 处理缓存数据, 将处理后的缓存区重新提交给采集卡
	if (success)
	{
		//printf("Capturing %d buffers ... press any key to abort\n", buffersPerAcquisition);

		U32 startTickCount = GetTickCount();
		U32 buffersCompleted = 0;
		INT64 bytesTransferred = 0;

		//while (buffersCompleted < buffersPerAcquisition)
		while (buffersCompleted < buffersPerAcquisition) //如果采集标志存在，反复进行采集
		{
			//QMutexLocker m_lock(&m_mutex);//进程互斥锁

			// TODO: Set a buffer timeout that is longer than the time
			//       required to capture all the records in one buffer.
			U32 timeout_ms = 5000;    //采集等待超时设置

			// Wait for the buffer at the head of the list of available buffers
			// to be filled by the board.
			bufferIndex = buffersCompleted % BUFFER_COUNT;
			U16 *pBuffer = BufferArray[bufferIndex];

			retCode = AlazarWaitAsyncBufferComplete(boardHandle, pBuffer, timeout_ms);
			if (retCode != ApiSuccess)
			{
				qDebug() << "Error: AlazarWaitAsyncBufferComplete failed -- " << AlazarErrorToText(retCode);
				success = FALSE;
			}

			if (success)
			{
				// The buffer is full and has been removed from the list
				// of buffers available for the board


				////////////////////////////////////////////////////////////////////////////////////////////////////////
				//BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;//
				BufferSize = 20000;
				////////////////////////////////////////////////////////////////////////////////////////////////////////
				//BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;


				if (Newesrbuffer == NULL)
				{
					//	qDebug() << "free(Newesrbuffer);";
						//free(Newesrbuffer);

					//Newesrbuffer = (U16 *)malloc(bytesPerBuffer);

					////////////////////////////////////////////////////////
					Newesrbuffer = (U16*)malloc(sizeof(U16)*BufferSize);
					////////////////////////////////////////////////////////

				}

				if (Newesrbuffer != NULL)
				{
					//将最新最新缓存区重缓存区内复制出来
					if (pBuffer != NULL)
					{
						memmove(Newesrbuffer, pBuffer, sizeof(U16)* BufferSize);

						//memmove(Newesrbuffer, BufferArray[(buffersCompleted) % BUFFER_COUNT], sizeof(U16)* BufferSize);
					}

					buffersCompleted ++;
					bytesTransferred += bytesPerBuffer;
					// TODO: Process sample data in this buffer.
					//此处的buffer采集完成,采集卡在自动填充下一个buffer
					//可以在此处添加一些数据处理的算法，复杂度不宜太高
				}
				else
				{
					success = FALSE;
					qDebug() << QString::fromLocal8Bit("Newesrbuffer初始化失败");
				}
			}

			// Add the buffer to the end of the list of available buffers.
			if (success)
			{
				retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
				if (retCode != ApiSuccess)
				{
					qDebug() << "Error: AlazarPostAsyncBuffer failed -- " << AlazarErrorToText(retCode);
					success = FALSE;
				}
			}

			// If the acquisition failed, exit the acquisition loop
			if (!success)
				break;

			//	qDebug() << "Completed buffers" << buffersCompleted;
		}
	}

	//终止采集
	retCode = AlazarAbortAsyncRead(boardHandle);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarAbortAsyncRead failed after aq -- " << AlazarErrorToText(retCode);
		success = FALSE;
	}

	// Free all memory allocated
	for (bufferIndex = 0; bufferIndex < BUFFER_COUNT; bufferIndex++)
	{
		if (BufferArray[bufferIndex] != NULL)
		{
			AlazarFreeBufferU16(boardHandle, BufferArray[bufferIndex]);

		}
	}
	return success;
}


BOOL ATS9350_MIDLAYER::DataAcquiring(int AVGNum)    //数据获取 多次平均模式
{
	QMutexLocker m_lock(&m_mutex);//进程互斥锁
	RETURN_CODE retCode;  //返回信息

	// 触发前采样数  NPT模式下不存在触发前采样数
	preTriggerSamples = 0;

	// 触发后采样数 
	postTriggerSamples = 10016;

	// 每个DMA缓冲包含的记录数
	recordsPerBuffer = AVGNum;


	// 总共需要捕捉的缓冲数
	buffersPerAcquisition = 1;

	// 需要抓取的通道
	channelMask = CHANNEL_A | CHANNEL_B;

	//计算抓取的通道数         
	channelCount = 0;
	int channelsPerBoard = 2;
	for (int channel = 0; channel < channelsPerBoard; channel++)
	{
		U32 channelId = 1U << channel;
		if (channelMask & channelId)
			channelCount++;
	}

	//获取每个采样的位数（单位bits） 和采集卡内存对应每通道采样数

	U32 maxSamplesPerChannel;  //每通道对应最大采样数
	retCode = AlazarGetChannelInfo(boardHandle, &maxSamplesPerChannel, &bitsPerSample);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarGetChannelInfo failed --" << AlazarErrorToText(retCode);
		return FALSE;
	}

	//计算每个DMA buffer的大小（单位bytes）
	bytesPerSample = (float)((bitsPerSample + 7) / 8);                   //整数相除直接截断 因此 8bit时 （8+7）/8=1  （12+7）/8=2 （16+7）/8=2
	U32 samplesPerRecord = preTriggerSamples + postTriggerSamples;
	U32 bytesPerRecord = (U32)(bytesPerSample * samplesPerRecord +
		0.5); // 由浮点转换为整形的过程加0.5相当于四舍五入
	U32 bytesPerBuffer = bytesPerRecord * recordsPerBuffer * channelCount;


	// 给DMA buffers分配内存
	BOOL success = TRUE;

	U32 bufferIndex;
	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		// Allocate page aligned memory
		BufferArray[bufferIndex] =
			(U16*)AlazarAllocBufferU16(boardHandle, bytesPerBuffer);
		if (BufferArray[bufferIndex] == NULL)
		{
			qDebug() << "Error: Alloc " << bytesPerBuffer << " bytes failed\n";
			success = FALSE;
		}
	}

	//设置记录大小
	if (success)
	{
		retCode = AlazarSetRecordSize(boardHandle, preTriggerSamples, postTriggerSamples);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarSetRecordSize failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//设置采集卡NPT AutoDMA 采集
	if (success)
	{
		U32 recordsPerAcquisition = recordsPerBuffer * buffersPerAcquisition;
		//U32 recordsPerAcquisition = 0x7FFFFFFF; //表示一直抓取

		U32 admaFlags = ADMA_EXTERNAL_STARTCAPTURE | ADMA_NPT;

		retCode = AlazarBeforeAsyncRead(boardHandle, channelMask, -(long)preTriggerSamples,
			samplesPerRecord, recordsPerBuffer, recordsPerAcquisition,
			admaFlags);

		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarBeforeAsyncRead failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 将缓冲区域表添加给采集卡

	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		U16* pBuffer = BufferArray[bufferIndex];
		retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarPostAsyncBuffer " << bufferIndex << " failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 命令采集卡开始等待触发来采集
	if (success)
	{
		retCode = AlazarStartCapture(boardHandle);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarStartCapture failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//
	// 等待每个缓冲区被填满, 处理缓存数据, 将处理后的缓存区重新提交给采集卡
	if (success)
	{
		//printf("Capturing %d buffers ... press any key to abort\n", buffersPerAcquisition);

		U32 startTickCount = GetTickCount();
		U32 buffersCompleted = 0;
		INT64 bytesTransferred = 0;

		//while (buffersCompleted < buffersPerAcquisition)
		while (buffersCompleted < buffersPerAcquisition) //如果采集标志存在，反复进行采集
		{
			//QMutexLocker m_lock(&m_mutex);//进程互斥锁

			// TODO: Set a buffer timeout that is longer than the time
			//       required to capture all the records in one buffer.
			U32 timeout_ms = 5000;    //采集等待超时设置

			// Wait for the buffer at the head of the list of available buffers
			// to be filled by the board.
			bufferIndex = buffersCompleted % BUFFER_COUNT;
			U16* pBuffer = BufferArray[bufferIndex];

			retCode = AlazarWaitAsyncBufferComplete(boardHandle, pBuffer, timeout_ms);
			if (retCode != ApiSuccess)
			{
				qDebug() << "Error: AlazarWaitAsyncBufferComplete failed -- " << AlazarErrorToText(retCode);
				success = FALSE;
			}

			if (success)
			{
				// The buffer is full and has been removed from the list
				// of buffers available for the board


				////////////////////////////////////////////////////////////////////////////////////////////////////////
				BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;//
				//BufferSize = 20000;
				////////////////////////////////////////////////////////////////////////////////////////////////////////
				//BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;


				if (Newesrbuffer == NULL)
				{
					//	qDebug() << "free(Newesrbuffer);";
						//free(Newesrbuffer);

					//Newesrbuffer = (U16 *)malloc(bytesPerBuffer);

					////////////////////////////////////////////////////////
					Newesrbuffer = (U16*)malloc(sizeof(U16) * BufferSize);
					////////////////////////////////////////////////////////

				}

				if (Newesrbuffer != NULL)
				{
					//将最新最新缓存区重缓存区内复制出来
					if (pBuffer != NULL)
					{
						memmove(Newesrbuffer, pBuffer, sizeof(U16) * BufferSize);

						//memmove(Newesrbuffer, BufferArray[(buffersCompleted) % BUFFER_COUNT], sizeof(U16)* BufferSize);
					}

					buffersCompleted++;
					bytesTransferred += bytesPerBuffer;
					// TODO: Process sample data in this buffer.
					//此处的buffer采集完成,采集卡在自动填充下一个buffer
					//可以在此处添加一些数据处理的算法，复杂度不宜太高
				}
				else
				{
					success = FALSE;
					qDebug() << QString::fromLocal8Bit("Newesrbuffer初始化失败");
				}
			}

			// Add the buffer to the end of the list of available buffers.
			if (success)
			{
				retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
				if (retCode != ApiSuccess)
				{
					qDebug() << "Error: AlazarPostAsyncBuffer failed -- " << AlazarErrorToText(retCode);
					success = FALSE;
				}
			}

			// If the acquisition failed, exit the acquisition loop
			if (!success)
				break;

			//	qDebug() << "Completed buffers" << buffersCompleted;
		}
	}

	//终止采集
	retCode = AlazarAbortAsyncRead(boardHandle);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarAbortAsyncRead failed after aq -- " << AlazarErrorToText(retCode);
		success = FALSE;
	}

	// Free all memory allocated
	for (bufferIndex = 0; bufferIndex < BUFFER_COUNT; bufferIndex++)
	{
		if (BufferArray[bufferIndex] != NULL)
		{
			AlazarFreeBufferU16(boardHandle, BufferArray[bufferIndex]);

		}
	}
	return success;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void ATS9350_MIDLAYER::ScanLine()
{
	qDebug() << "Start ScanLine";

	RETURN_CODE retCode;  //返回信息

	LineScanning = false;

	_basicTimer->stop();   //停止内触发下的数据采集定时


	// 触发前采样数  NPT模式下不存在触发前采样数
	preTriggerSamples = 0;

	// 触发后采样数 
	postTriggerSamples = 10016;

	// 每个DMA缓冲包含的记录数
	recordsPerBuffer = 1;


	// 总共需要捕捉的缓冲数
	buffersPerAcquisition = 1;

	// 需要抓取的通道
	channelMask = CHANNEL_A | CHANNEL_B;

	//计算抓取的通道数         
	channelCount = 2;
	int channelsPerBoard = 2;
	//for (int channel = 0; channel < channelsPerBoard; channel++)
	//{
	//	U32 channelId = 1U << channel;
	//	if (channelMask & channelId)
	//		channelCount++;
	//}

	//获取每个采样的位数（单位bits） 和采集卡内存对应每通道采样数

	U32 maxSamplesPerChannel;  //每通道对应最大采样数
	retCode = AlazarGetChannelInfo(boardHandle, &maxSamplesPerChannel, &bitsPerSample);
	//qDebug() << "ScanLine maxSamplesPerChannel = " << maxSamplesPerChannel;
	//qDebug() << "ScanLine bitsPerSample = " << bitsPerSample;

	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarGetChannelInfo failed --" << AlazarErrorToText(retCode);

	}

	//计算每个DMA buffer的大小（单位bytes）
	bytesPerSample = (float)((bitsPerSample + 7) / 8);                   //整数相除直接截断 因此 8bit时 （8+7）/8=1  （12+7）/8=2 （16+7）/8=2
	U32 samplesPerRecord = preTriggerSamples + postTriggerSamples;
	U32 bytesPerRecord = (U32)(bytesPerSample * samplesPerRecord +
		0.5); // 由浮点转换为整形的过程加0.5相当于四舍五入
	U32 bytesPerBuffer = bytesPerRecord * recordsPerBuffer * channelCount;


	// 给DMA buffers分配内存
	BOOL success = TRUE;
	U32 bufferIndex;
	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		// Allocate page aligned memory
		BufferArray[bufferIndex] =
			(U16*)AlazarAllocBufferU16(boardHandle, bytesPerBuffer);
		if (BufferArray[bufferIndex] == NULL)
		{
			qDebug() << "Error: Alloc " << bytesPerBuffer << " bytes failed\n";
			success = FALSE;
		}
	}


	//设置记录大小
	if (success)
	{
		retCode = AlazarSetRecordSize(boardHandle, preTriggerSamples, postTriggerSamples);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarSetRecordSize failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//设置采集卡NPT AutoDMA 采集
	if (success)
	{
		//U32 recordsPerAcquisition = recordsPerBuffer * buffersPerAcquisition;
		U32 recordsPerAcquisition = 0x7FFFFFFF; //表示一直抓取
		U32 admaFlags = ADMA_EXTERNAL_STARTCAPTURE | ADMA_NPT;
		//U32 admaFlags = ADMA_EXTERNAL_STARTCAPTURE | ADMA_TRADITIONAL_MODE;

		retCode = AlazarBeforeAsyncRead(boardHandle, channelMask, -(long)preTriggerSamples,
			samplesPerRecord, recordsPerBuffer, recordsPerAcquisition,
			admaFlags);

		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarBeforeAsyncRead failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 将缓冲区域表添加给采集卡

	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		U16* pBuffer = BufferArray[bufferIndex];
		retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarPostAsyncBuffer " << bufferIndex << " failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 命令采集卡开始等待触发来采集
	if (success)
	{
		retCode = AlazarStartCapture(boardHandle);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarStartCapture failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	U32	buffersCompleted = 0;
	// 等待每个缓冲区被填满, 处理缓存数据, 将处理后的缓存区重新提交给采集卡
	if (success)
	{
		//printf("Capturing %d buffers ... press any key to abort\n", buffersPerAcquisition);

	//	U32 startTickCount = GetTickCount();
		INT64 bytesTransferred = 0;

		BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;
		qDebug() << "BufferSize:"<<BufferSize;
		bool Scanning = true;
		bool Allreaded = false;
		LineScanning = true;
		//while (buffersCompleted < buffersPerAcquisition)
		while (Scanning) //如果采集标志存在，反复进行采集
		{
			// TODO: Set a buffer timeout that is longer than the time
			//       required to capture all the records in one buffer.
			U32 timeout_ms = 200;    //采集等待超时设置

			// Wait for the buffer at the head of the list of available buffers
			// to be filled by the board.
			bufferIndex = buffersCompleted % BUFFER_COUNT;
			U16* pBuffer = BufferArray[bufferIndex];

			retCode = AlazarWaitAsyncBufferComplete(boardHandle, pBuffer, timeout_ms);
			if (retCode != ApiSuccess)
			{
				//qDebug() << "Error: AlazarWaitAsyncBufferComplete failed -- " << AlazarErrorToText(retCode);
				success = FALSE;
				Allreaded = true;
			}
			else
			{
				buffersCompleted++;
			//	qDebug() << "BuffersCompleted num:" << buffersCompleted;

				Allreaded = false;
			}

			// TODO: Process sample data in this buffer.
			if (success)
			{

				U16* tempBuff = (U16*)malloc(sizeof(U16) * BufferSize);
				memcpy(tempBuff, pBuffer, sizeof(U16)* BufferSize);

				////////////////////////////////////////////////////////
				//memmove(tempBuff, pBuffer, sizeof(U16)* BufferSize);
				////////////////////////////////////////////////////////

				DataLine.append(tempBuff);        
			}
			


			// Add the buffer to the end of the list of available buffers.
			if (success)
			{
				retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
				if (retCode != ApiSuccess)
				{
					qDebug() << "Error: AlazarPostAsyncBuffer failed -- " << AlazarErrorToText(retCode);
					success = FALSE;
				}
			}

			//判断while是否停止
			if (Allreaded)
			{
				QMutexLocker m_lock(&m_mutex);//进程互斥锁
				if (!LineScanning)
				{
					Scanning = false;
				}
			}
			//	qDebug() << "Completed buffers" << buffersCompleted;
		}
	}


	//终止采集
	retCode = AlazarAbortAsyncRead(boardHandle);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarAbortAsyncRead failed after aq -- " << AlazarErrorToText(retCode);
		success = FALSE;
	}

	// Free all memory allocated
	for (bufferIndex = 0; bufferIndex < BUFFER_COUNT; bufferIndex++)
	{
		if (BufferArray[bufferIndex] != NULL)
		{
			AlazarFreeBufferU16(boardHandle, BufferArray[bufferIndex]);

		}
	}

	qDebug() <<"Final BuffersCompleted num:"<< buffersCompleted;
	emit LineScanFinished();
	
}


BOOL ATS9350_MIDLAYER::StopScanLine()
{
	QMutexLocker m_lock(&m_mutex);//进程互斥锁
	LineScanning = false;
	return true;
}



BOOL  ATS9350_MIDLAYER::Buffer2AVGVolte()
{
	// 输入电压范围
	double Transmission_inputRange_volts = Transmission_InputRangeIdToVolts();
	double Reflection_inputrange_volts = Reflection_InputRangeIdToVolts();

	// AlazarTech boards are calibrated as follows
	double codeZero = (1 << (bitsPerSample - 1)) - 0.5;
	double codeRange = (1 << (bitsPerSample - 1)) - 0.5;

	U32 samplesPerRecord = (preTriggerSamples + postTriggerSamples);
	_wavepacket.samplesPerSec = samplesPerSec;


	for (U32 sample = 0;
		(sample < 10000); sample++)             //samplesPerRecord实际采集为10016但数据包设定为10000
	{
		// Convert code to volts
		_wavepacket.WaveA[sample] = 0.;
		_wavepacket.WaveB[sample] = 0.;

		int sampleBitShift =
			(int)(8 * bytesPerSample - bitsPerSample + 0.5);

		if(NULL != Newesrbuffer)
		{ 
			if (false)
			{
				//平均
				for (U32 record = 0; (record < recordsPerBuffer); record++)
				{
					// samplesPerRecord* recordsPerBuffer
					//U16 sampleValue = ((U16*)Newesrbuffer)[ recordsPerBuffer * samplesPerRecord + record * samplesPerRecord + sample];
					//数据排列规则很特殊。如果Buffer有8record组数据，前4组为A,后4组为B
					U16 sampleAValue = Newesrbuffer[record * samplesPerRecord + sample];                    //
					U16 sampleACode = sampleAValue >> sampleBitShift;

					U16 sampleBValue = Newesrbuffer[recordsPerBuffer * samplesPerRecord + record * samplesPerRecord + sample]; //
					U16 sampleBCode = sampleBValue >> sampleBitShift;

					_wavepacket.WaveA[sample] = _wavepacket.WaveA[sample] + Transmission_inputRange_volts *
						((double)(sampleACode - codeZero) / codeRange);

					_wavepacket.WaveB[sample] = _wavepacket.WaveB[sample] + Reflection_inputrange_volts *
						((double)(sampleBCode - codeZero) / codeRange);
				}
				_wavepacket.WaveA[sample] = _wavepacket.WaveA[sample] / recordsPerBuffer;
				_wavepacket.WaveB[sample] = _wavepacket.WaveB[sample] / recordsPerBuffer;
			}
			else
			{
				//不做平均
				U16 sampleAValue = Newesrbuffer[sample];
				U16 sampleACode = sampleAValue >> sampleBitShift;

				U16 sampleBValue = Newesrbuffer[sample+ samplesPerRecord];
				U16 sampleBCode = sampleBValue >> sampleBitShift;

				_wavepacket.WaveA[sample] = Transmission_inputRange_volts * ((double)(sampleACode - codeZero) / codeRange);
				_wavepacket.WaveB[sample] = Reflection_inputrange_volts * ((double)(sampleBCode - codeZero) / codeRange);

			}
		}
	}
	//free(Newesrbuffer);
	//Newesrbuffer = NULL;
	//emit OSCSIGNAL(_wavepacket);
	return TRUE;

}

double ATS9350_MIDLAYER::Transmission_InputRangeIdToVolts()
{
	double inputRange_volts;

	switch (Transmission_inputrange)
	{
	case INPUT_RANGE_PM_20_MV:
		inputRange_volts = 20.e-3;
		break;
	case INPUT_RANGE_PM_40_MV:
		inputRange_volts = 40.e-3;
		break;
	case INPUT_RANGE_PM_50_MV:
		inputRange_volts = 50.e-3;
		break;
	case INPUT_RANGE_PM_80_MV:
		inputRange_volts = 80.e-3;
		break;
	case INPUT_RANGE_PM_100_MV:
		inputRange_volts = 100.e-3;
		break;
	case INPUT_RANGE_PM_200_MV:
		inputRange_volts = 200.e-3;
		break;
	case INPUT_RANGE_PM_400_MV:
		inputRange_volts = 400.e-3;
		break;
	case INPUT_RANGE_PM_500_MV:
		inputRange_volts = 500.e-3;
		break;
	case INPUT_RANGE_PM_800_MV:
		inputRange_volts = 800.e-3;
		break;
	case INPUT_RANGE_PM_1_V:
		inputRange_volts = 1.;
		break;
	case INPUT_RANGE_PM_2_V:
		inputRange_volts = 2.;
		break;
	case INPUT_RANGE_PM_4_V:
		inputRange_volts = 4.;
		break;
	case INPUT_RANGE_PM_5_V:
		inputRange_volts = 5.;
		break;
	case INPUT_RANGE_PM_8_V:
		inputRange_volts = 8.;
		break;
	case INPUT_RANGE_PM_10_V:
		inputRange_volts = 10.;
		break;
	case INPUT_RANGE_PM_20_V:
		inputRange_volts = 20.;
		break;
	case INPUT_RANGE_PM_40_V:
		inputRange_volts = 40.;
		break;
	case INPUT_RANGE_PM_16_V:
		inputRange_volts = 16.;
		break;
	case INPUT_RANGE_HIFI:
		inputRange_volts = 0.525;
		break;
	default:
		qDebug() << "Error: Invalid input range " << Transmission_inputrange;
		inputRange_volts = -1.;
		break;
	}

	return inputRange_volts;
}

double ATS9350_MIDLAYER::Reflection_InputRangeIdToVolts()
{
	double inputRange_volts;

	switch (Reflection_inputrange)
	{
	case INPUT_RANGE_PM_20_MV:
		inputRange_volts = 20.e-3;
		break;
	case INPUT_RANGE_PM_40_MV:
		inputRange_volts = 40.e-3;
		break;
	case INPUT_RANGE_PM_50_MV:
		inputRange_volts = 50.e-3;
		break;
	case INPUT_RANGE_PM_80_MV:
		inputRange_volts = 80.e-3;
		break;
	case INPUT_RANGE_PM_100_MV:
		inputRange_volts = 100.e-3;
		break;
	case INPUT_RANGE_PM_200_MV:
		inputRange_volts = 200.e-3;
		break;
	case INPUT_RANGE_PM_400_MV:
		inputRange_volts = 400.e-3;
		break;
	case INPUT_RANGE_PM_500_MV:
		inputRange_volts = 500.e-3;
		break;
	case INPUT_RANGE_PM_800_MV:
		inputRange_volts = 800.e-3;
		break;
	case INPUT_RANGE_PM_1_V:
		inputRange_volts = 1.;
		break;
	case INPUT_RANGE_PM_2_V:
		inputRange_volts = 2.;
		break;
	case INPUT_RANGE_PM_4_V:
		inputRange_volts = 4.;
		break;
	case INPUT_RANGE_PM_5_V:
		inputRange_volts = 5.;
		break;
	case INPUT_RANGE_PM_8_V:
		inputRange_volts = 8.;
		break;
	case INPUT_RANGE_PM_10_V:
		inputRange_volts = 10.;
		break;
	case INPUT_RANGE_PM_20_V:
		inputRange_volts = 20.;
		break;
	case INPUT_RANGE_PM_40_V:
		inputRange_volts = 40.;
		break;
	case INPUT_RANGE_PM_16_V:
		inputRange_volts = 16.;
		break;
	case INPUT_RANGE_HIFI:
		inputRange_volts = 0.525;
		break;
	default:
		qDebug() << "Error: Invalid input range " << Transmission_inputrange;
		inputRange_volts = -1.;
		break;
	}

	return inputRange_volts;
}



//开发测试用临时函数
int ATS9350_MIDLAYER::ATS_Start()
{
	qDebug() << "StartTest";
	qDebug() << "StartTest thread:" << QThread::currentThreadId();

	Boardinstall();
	BoardConfigure();
	//_DataThread.AcquireDataSetting(boardHandle);
	//_DataThread.start();

	return 1;
}

//开始为模拟示波器抓取数据
void ATS9350_MIDLAYER::StartBasicTimer()
{
	qDebug() << "StartBasicTimer in thread:" << QThread::currentThreadId();
	_basicTimer->start(500);

}

void ATS9350_MIDLAYER::StopBasicTimer()
{
	_basicTimer->stop();
}



//用于模拟示波器的数据抓取
void ATS9350_MIDLAYER::BasicTimerTimeOut()
{

	DataPacket packet_;
	fetchData(&_wavepacket, 1);
	memcpy(&packet_, &_wavepacket, sizeof(DataPacket));
	emit OSCSIGNAL(packet_);
}

//主动抽取数据
void ATS9350_MIDLAYER::fetchData(DataPacket *packet, int AVGNum)
{
	QMutexLocker m_lock(&m_mutex);//进程互斥锁
	RETURN_CODE retCode;  //返回信息

		// 触发前采样数  NPT模式下不存在触发前采样数
	preTriggerSamples = 0;

	// 触发后采样数 
	postTriggerSamples = 10016;

	// 每个DMA缓冲包含的记录数
	recordsPerBuffer = AVGNum;


	// 总共需要捕捉的缓冲数
	buffersPerAcquisition = 2;

	// 需要抓取的通道
	channelMask = CHANNEL_A | CHANNEL_B;

	//计算抓取的通道数         
	channelCount = 2;
	int channelsPerBoard = 2;
	//for (int channel = 0; channel < channelsPerBoard; channel++)
	//{
	//	U32 channelId = 1U << channel;
	//	if (channelMask & channelId)
	//		channelCount++;
	//}

	//获取每个采样的位数（单位bits） 和采集卡内存对应每通道采样数

	U32 maxSamplesPerChannel;  //每通道对应最大采样数
	retCode = AlazarGetChannelInfo(boardHandle, &maxSamplesPerChannel, &bitsPerSample);

	//qDebug() << "maxSamplesPerChannel = "<< maxSamplesPerChannel;
	//qDebug() << "bitsPerSample = " << bitsPerSample;
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarGetChannelInfo failed --" << AlazarErrorToText(retCode);
	}

	//计算每个DMA buffer的大小（单位bytes）
	bytesPerSample = (float)((bitsPerSample + 7) / 8);                   //整数相除直接截断 因此 8bit时 （8+7）/8=1  （12+7）/8=2 （16+7）/8=2
	U32 samplesPerRecord = preTriggerSamples + postTriggerSamples;
	U32 bytesPerRecord = (U32)(bytesPerSample * samplesPerRecord +
		0.5); // 由浮点转换为整形的过程加0.5相当于四舍五入
	U32 bytesPerBuffer = bytesPerRecord * recordsPerBuffer * channelCount;


	// 给DMA buffers分配内存
	BOOL success = TRUE;

	U32 bufferIndex;
	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		// Allocate page aligned memory
		BufferArray[bufferIndex] =
			(U16*)AlazarAllocBufferU16(boardHandle, bytesPerBuffer);
		if (BufferArray[bufferIndex] == NULL)
		{
			qDebug() << "Error: Alloc " << bytesPerBuffer << " bytes failed\n";
			success = FALSE;
		}
	}

	//设置记录大小
	if (success)
	{
		retCode = AlazarSetRecordSize(boardHandle, preTriggerSamples, postTriggerSamples);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarSetRecordSize failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//设置采集卡NPT AutoDMA 采集
	if (success)
	{
		U32 recordsPerAcquisition = recordsPerBuffer * buffersPerAcquisition;
		//U32 recordsPerAcquisition = 0x7FFFFFFF; //表示一直抓取

		U32 admaFlags = ADMA_EXTERNAL_STARTCAPTURE | ADMA_NPT;

		retCode = AlazarBeforeAsyncRead(boardHandle, channelMask, -(long)preTriggerSamples,
			samplesPerRecord, recordsPerBuffer, recordsPerAcquisition,
			admaFlags);

		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarBeforeAsyncRead failed --" << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 将缓冲区域表添加给采集卡

	for (bufferIndex = 0; (bufferIndex < BUFFER_COUNT) && success; bufferIndex++)
	{
		U16* pBuffer = BufferArray[bufferIndex];
		retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarPostAsyncBuffer " << bufferIndex << " failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	// 命令采集卡开始等待触发来采集
	if (success)
	{
		retCode = AlazarStartCapture(boardHandle);
		if (retCode != ApiSuccess)
		{
			qDebug() << "Error: AlazarStartCapture failed -- " << AlazarErrorToText(retCode);
			success = FALSE;
		}
	}

	//
	// 等待每个缓冲区被填满, 处理缓存数据, 将处理后的缓存区重新提交给采集卡
	if (success)
	{
		//printf("Capturing %d buffers ... press any key to abort\n", buffersPerAcquisition);

		U32 startTickCount = GetTickCount();
		U32 buffersCompleted = 0;
		INT64 bytesTransferred = 0;

		//while (buffersCompleted < buffersPerAcquisition)
		while (buffersCompleted < buffersPerAcquisition) //如果采集标志存在，反复进行采集
		{
			//QMutexLocker m_lock(&m_mutex);//进程互斥锁

			// TODO: Set a buffer timeout that is longer than the time
			//       required to capture all the records in one buffer.
			U32 timeout_ms = 500;    //采集等待超时设置

			// Wait for the buffer at the head of the list of available buffers
			// to be filled by the board.
			bufferIndex = buffersCompleted % BUFFER_COUNT;
			U16* pBuffer = BufferArray[bufferIndex];

			retCode = AlazarWaitAsyncBufferComplete(boardHandle, pBuffer, timeout_ms);
			if (retCode != ApiSuccess)
			{
				qDebug() << "Error: AlazarWaitAsyncBufferComplete failed -- " << AlazarErrorToText(retCode);
				success = FALSE;
			}

			if (success)
			{
				// The buffer is full and has been removed from the list
				// of buffers available for the board


				////////////////////////////////////////////////////////////////////////////////////////////////////////
				BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;//
				qDebug() << "BufferSize:" << BufferSize;
				//BufferSize = 20000;
				////////////////////////////////////////////////////////////////////////////////////////////////////////
				//BufferSize = (preTriggerSamples + postTriggerSamples) * recordsPerBuffer * channelCount;


				if (Newesrbuffer == NULL)
				{
					//	qDebug() << "free(Newesrbuffer);";
						//free(Newesrbuffer);

					//Newesrbuffer = (U16 *)malloc(bytesPerBuffer);

					////////////////////////////////////////////////////////
					Newesrbuffer = (U16*)malloc(sizeof(U16) * BufferSize);
					////////////////////////////////////////////////////////

				}

				if (Newesrbuffer != NULL)
				{
					//将最新最新缓存区重缓存区内复制出来
					if (pBuffer != NULL)
					{
						memmove(Newesrbuffer, pBuffer, sizeof(U16) * BufferSize);

						//memmove(Newesrbuffer, BufferArray[(buffersCompleted) % BUFFER_COUNT], sizeof(U16)* BufferSize);
					}

					buffersCompleted++;
					bytesTransferred += bytesPerBuffer;
					// TODO: Process sample data in this buffer.
					//此处的buffer采集完成,采集卡在自动填充下一个buffer
					//可以在此处添加一些数据处理的算法，复杂度不宜太高
				}
				else
				{
					success = FALSE;
					qDebug() << QString::fromLocal8Bit("Newesrbuffer初始化失败");
				}
			}

			// Add the buffer to the end of the list of available buffers.
			if (success)
			{
				retCode = AlazarPostAsyncBuffer(boardHandle, pBuffer, bytesPerBuffer);
				if (retCode != ApiSuccess)
				{
					qDebug() << "Error: AlazarPostAsyncBuffer failed -- " << AlazarErrorToText(retCode);
					success = FALSE;
				}
			}

			// If the acquisition failed, exit the acquisition loop
			if (!success)
				break;

			//	qDebug() << "Completed buffers" << buffersCompleted;
		}
	}

	//终止采集
	retCode = AlazarAbortAsyncRead(boardHandle);
	if (retCode != ApiSuccess)
	{
		qDebug() << "Error: AlazarAbortAsyncRead failed after aq -- " << AlazarErrorToText(retCode);
		success = FALSE;
	}

	// Free all memory allocated
	for (bufferIndex = 0; bufferIndex < BUFFER_COUNT; bufferIndex++)
	{
		if (BufferArray[bufferIndex] != NULL)
		{
			AlazarFreeBufferU16(boardHandle, BufferArray[bufferIndex]);

		}
	}


	// 输入电压范围
	double Transmission_inputRange_volts = Transmission_InputRangeIdToVolts();
	double Reflection_inputrange_volts = Reflection_InputRangeIdToVolts();

	// AlazarTech boards are calibrated as follows
	double codeZero = (1 << (bitsPerSample - 1)) - 0.5;
	double codeRange = (1 << (bitsPerSample - 1)) - 0.5;

	//U32 samplesPerRecord = (preTriggerSamples + postTriggerSamples);

	packet->samplesPerSec = samplesPerSec;
	if (NULL != Newesrbuffer)
	{
		for (U32 sample = 0;
			(sample < 10000); sample++)
		{
			// Convert code to volts
			packet->WaveA[sample] = 0.;
			packet->WaveB[sample] = 0.;

			int sampleBitShift =
				(int)(8 * bytesPerSample - bitsPerSample + 0.5);


			if (avg)
			{
				//平均
				for (U32 record = 0; (record < recordsPerBuffer); record++)
				{
					// samplesPerRecord* recordsPerBuffer
					//U16 sampleValue = ((U16*)Newesrbuffer)[ recordsPerBuffer * samplesPerRecord + record * samplesPerRecord + sample];
					//数据排列规则很特殊。如果Buffer有8record组数据，前4组为A,后4组为B
					U16 sampleAValue = Newesrbuffer[record * samplesPerRecord + sample];                    //
					U16 sampleACode = sampleAValue >> sampleBitShift;

					U16 sampleBValue = Newesrbuffer[ recordsPerBuffer * samplesPerRecord + record * samplesPerRecord + sample]; //
					U16 sampleBCode = sampleBValue >> sampleBitShift;

					packet->WaveA[sample] = packet->WaveA[sample] + Transmission_inputRange_volts *
						((double)(sampleACode - codeZero) / codeRange);

					packet->WaveB[sample] = packet->WaveB[sample] + Reflection_inputrange_volts *
						((double)(sampleBCode - codeZero) / codeRange);
				}
				packet->WaveA[sample] = packet->WaveA[sample] / recordsPerBuffer; //
				packet->WaveB[sample] = packet->WaveB[sample] / recordsPerBuffer; //
			}
			else
			{
				//不做平均
				U16 sampleAValue = Newesrbuffer[sample];
				U16 sampleACode = sampleAValue >> sampleBitShift;

				U16 sampleBValue = Newesrbuffer[sample + samplesPerRecord];
				U16 sampleBCode = sampleBValue >> sampleBitShift;

				packet->WaveA[sample] = Transmission_inputRange_volts * ((double)(sampleACode - codeZero) / codeRange);
				packet->WaveB[sample] = Reflection_inputrange_volts * ((double)(sampleBCode - codeZero) / codeRange);

			}
		}

		free(Newesrbuffer);
		Newesrbuffer = NULL;
	}
	else
	{
		qDebug() << "NULL != Newesrbuffer";
	}


}



void ATS9350_MIDLAYER::setAvg(bool AVG)
{
	avg = AVG;
}


void ATS9350_MIDLAYER::stopAcquire()
{
	_basicTimer->stop();
	//_DataThread.stopAcquire();
}