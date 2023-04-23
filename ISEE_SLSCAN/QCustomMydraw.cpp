#include "QCustomMydraw.h"

QCustomMyDraw::QCustomMyDraw(QWidget *parent, Qt::WindowFlags f ) :QWidget(parent, f)
{
	//给界面一个初始值
	_scanPara.Xposition = 0;
	_scanPara.Xprecision = 10;
	_scanPara.Xrange = 500;
	_scanPara.Xspeed = 0;
	_scanPara.Yposition = 0;
	_scanPara.Yprecision = 10;
	_scanPara.Yrange = 500;
	_scanPara.Yspeed = 0;

	////数据范围
	//DataMax = 1000;
	//DataMin = 0;
	////颜色范围
	//ColorMax = 1000;
	//ColorMin = 0;
	
	//MapNeedReNew = true;
}


//设置画布参数
void QCustomMyDraw::SetPara(ScanPara para)
{
	_scanPara = para;
}

//初始化画布
void QCustomMyDraw::InitDraw()
{
	_CanvasRect = frameGeometry();

	//坐标轴上x y的刻度范围  单位cm （向上取整）
	_xScaleRange = ceil(_scanPara.Xrange / 100.0);
	_yScaleRange = ceil(_scanPara.Yrange / 100.0);

	//x y轴总步进数
	_xstepNum = _scanPara.Xrange * 1.0 / _scanPara.Xprecision + 0.5;
	_ystepNum = _scanPara.Yrange * 1.0 / _scanPara.Yprecision + 0.5;

	//画布尺寸
	int width = _CanvasRect.width();
	int height = _CanvasRect.height();

	//数据作图区的起始位置和大小
	xstart = 30;
	ystart = 30;
	pwidth = width - 45;
	pheight = height - 45;

	//每厘米刻度对应像素点数量   制作坐标轴用  由x y 轴的最小值决定
	_PixSizeCM = qMin(pwidth*1.0 / _xScaleRange, pheight*1.0 / _yScaleRange);

	//每个步进对应像素点数
	_pixX = (_PixSizeCM / 10) * (_scanPara.Xrange / 10) / _xstepNum;
		
	_pixY = (_PixSizeCM / 10) * (_scanPara.Yrange / 10) / _ystepNum;

	//画布初始化
	QColor backColor = qRgb(255, 255, 255);
	_CanvasImage = QImage(_CanvasRect.width(), _CanvasRect.height(), QImage::Format_RGB32);
	_CanvasImage.fill(backColor);


	//数据作图区，原始图层初和处理图层始化，为增加图片的分变率，尺寸放大5倍
	_DrawImageOrignLayer = QImage(pwidth * 5 , pheight * 5 , QImage::Format_RGB32);
	_DrawImageProcessedLayer = QImage(pwidth * 5, pheight * 5, QImage::Format_RGB32);
	_DrawImageOrignLayer.fill(backColor);
	_DrawImageProcessedLayer.fill(backColor);

	PaintScale();
}


void QCustomMyDraw::paintEvent(QPaintEvent *e)
{
	QPainter painter(this);

	painter.drawImage(0, 0, _CanvasImage);  //坐标系等外部信息

	//_DrawImageProcessedLayer_Small = _DrawImageOrignLayer.scaled(QSize(pwidth, pheight), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

	//PicProcess();  //图像处理
	_DrawImageProcessedLayer_Small = _DrawImageOrignLayer.scaled(QSize(pwidth, pheight));

	painter.drawImage(xstart, ystart, _DrawImageProcessedLayer_Small);  //处理后的数据图片
}

void QCustomMyDraw::PicProcess()    //图像处理函数
{
//可以在此处添加一些不复杂的算法
}


//绘制刻度线
void QCustomMyDraw::PaintScale()
{
	QRect DrawRect = QRect(xstart - 1, ystart - 1, pwidth + 1, pheight + 1);

	//虚线画笔
	QPen DashedLinePen;
	DashedLinePen.setBrush(QBrush(Qt::gray));
	DashedLinePen.setWidth(5);
	QVector <qreal> dashes;
	qreal space = 5;
	dashes << 12 << space << 12 << space;
	DashedLinePen.setDashPattern(dashes);
	//实线画笔
	QPen SolidLinePen;
	SolidLinePen.setBrush(QBrush(Qt::black));

	QPainter CanvasImage_painter(&_CanvasImage);//新建画布用画笔
	QPainter DrawImageOrignLayer_painter(&_DrawImageOrignLayer);//新建数据区域用画笔

	//绘制面内虚线与刻度
	//x轴   竖线
	for (int i = 0; i*_PixSizeCM <=pwidth; i++)
	{
		//绘制面内虚线
		DrawImageOrignLayer_painter.setPen(DashedLinePen);
		DrawImageOrignLayer_painter.drawLine(i * _PixSizeCM * 5, 0, i * _PixSizeCM * 5, pheight * 5);   //后台5倍画布
		//绘制刻度值
		CanvasImage_painter.setPen(SolidLinePen);
		CanvasImage_painter.drawText(xstart + i * _PixSizeCM -2, ystart  -10, QString::number(i));
		//绘制刻度
		CanvasImage_painter.drawLine(xstart + i * _PixSizeCM, ystart , xstart + i * _PixSizeCM, ystart -5);
		for (int k = 1; k <= 4; k++)
		{
			if((i+1)*_PixSizeCM <= pwidth)
				CanvasImage_painter.drawLine(xstart + i * _PixSizeCM + k* _PixSizeCM/5, ystart, xstart + i * _PixSizeCM+k* _PixSizeCM / 5, ystart - 3);
		}
	}
	//y轴
	for (int i = 0; i*_PixSizeCM <= pheight; i++)
	{
		//绘制面内虚线
		DrawImageOrignLayer_painter.setPen(DashedLinePen);
		DrawImageOrignLayer_painter.drawLine(0, (pheight - i * _PixSizeCM) * 5, pwidth * 5, (pheight - i * _PixSizeCM) * 5);
		//绘制刻度值
		CanvasImage_painter.setPen(SolidLinePen);
		CanvasImage_painter.drawText(xstart - 20, ystart + i * _PixSizeCM - 2, QString::number(i));
		//绘制刻度
		CanvasImage_painter.drawLine(xstart, pheight + ystart - i * _PixSizeCM, xstart-5, pheight + ystart - i * _PixSizeCM);
		for (int k = 1; k <= 4; k++)
		{
			if ( _PixSizeCM * (i + 1) <= pheight)
				CanvasImage_painter.drawLine(xstart, pheight + ystart - i * _PixSizeCM - k * _PixSizeCM / 5, xstart - 3, pheight + ystart - i * _PixSizeCM - k * _PixSizeCM / 5);
		}

	}

	//绘制外边框
	CanvasImage_painter.setPen(SolidLinePen);
	CanvasImage_painter.drawRect(DrawRect);
	
}

void QCustomMyDraw::PaintLine( QList <double> &FFZ, double MaxV, int LineNum)
{
	int datanum = FFZ.count();
	double stepdatanum = datanum*1.0 /_ystepNum ;


	QPen PaintPen;
	QColor color;
	QPainter painter(&_DrawImageOrignLayer);
	QRect paint_rect;

	for (int i = 0;i< _ystepNum;i++)
	{
		double tempFFZ = 0;
		for(int j = i* stepdatanum+0.5;j< (i+1) * stepdatanum+0.5;j++)
		{
			tempFFZ = tempFFZ + FFZ[j];
		}
		tempFFZ = tempFFZ / ((int)((i + 1) * stepdatanum + 0.5) - (int)(i * stepdatanum)+0.5);

		color.setHsvF((1 - tempFFZ / MaxV) / 360*240, 1.0, 1.0, 1.0);

		if (LineNum % 2 == 0)
		{
			paint_rect.setCoords(_pixX * 5 * LineNum, _pixY * 5 * i - 1, _pixX * 5 * (LineNum + 1), _pixY * 5 * (i + 1) - 1);   //后台5倍画布 所以乘以五
		}
		else
		{
			paint_rect.setCoords(_pixX * 5 * LineNum, _pixY * 5 * (_ystepNum - 1 - i) - 1, _pixX * 5 * (LineNum + 1), _pixY * 5 * (_ystepNum - i) - 1);
		}

		painter.fillRect(paint_rect, QBrush(color));
	}
}

void QCustomMyDraw::PaintLineSimple(QList <double>& FFZ, double MaxV, int LineNum)
{
	int datanum = FFZ.count();
	double stepdatanum = datanum * 1.0 / _ystepNum ;


	QPen PaintPen;
	QColor color;
	QPainter painter(&_DrawImageOrignLayer);
	QRect paint_rect;

	int k;
	for (int i = 0; i < _ystepNum; i++)
	{
		if (rangeindex == 0)
		{
			color.setHsvF((1 - FFZ[i] / MaxV) / 360 * 240, 1.0, 1.0, 1.0);
		}
		else
		{
			if (240 * (1 - FFZ[i] / MaxV) - floor(240 * (1 - FFZ[i] / MaxV)) >= 0.5)
				k = floor(240 * (1 - FFZ[i] / MaxV)) + 1;
			else
				k = floor(240 * (1 - FFZ[i] / MaxV));

			if (rangeindex == 1)
			{
				color.setHsvF(jet[k][1], jet[k][2], jet[k][3], 1.0);
			}
			else if (rangeindex == 2)
			{
				color.setHsvF(parula[k][1], parula[k][2], parula[k][3], 1.0);
			}
			else if (rangeindex == 3)
			{
				color.setHsvF(winter[k][1], winter[k][2], winter[k][3], 1.0);
			}
				
		}

		if (LineNum % 2 == 0)
		{
			paint_rect.setCoords(_pixX * 5 * LineNum, _pixY * 5 * i - 1, _pixX * 5 * (LineNum + 1), _pixY * 5 * (i + 1) - 1);   //后台5倍画布 所以乘以五
		}
		else
		{
			paint_rect.setCoords(_pixX * 5 * LineNum, _pixY * 5 * (_ystepNum - 1 - i) - 1, _pixX * 5 * (LineNum + 1), _pixY * 5 * (_ystepNum - i) - 1);
		}

		painter.fillRect(paint_rect, QBrush(color));
	}
}



void QCustomMyDraw::ClearCanvas()    //清空画布
{
	QColor backColor = qRgb(255, 255, 255);

	_CanvasImage = QImage(_CanvasRect.width(), _CanvasRect.height(), QImage::Format_RGB32);
	_CanvasImage.fill(backColor);
	
	_DrawImageOrignLayer = QImage(pwidth * 5, pheight * 5, QImage::Format_RGB32);
	_DrawImageProcessedLayer = QImage(pwidth * 5, pheight * 5, QImage::Format_RGB32);
	_DrawImageOrignLayer.fill(backColor);
	_DrawImageProcessedLayer.fill(backColor);
}

void  QCustomMyDraw::SaveCanvas()
{
	_DrawImageOrignLayer.save(QString("Test.PNG"),"PNG");
}

void  QCustomMyDraw::SaveCanvas(QString Dir)
{
	_DrawImageOrignLayer.save(Dir, "PNG");
}

void  QCustomMyDraw::resizeEvent(QResizeEvent *event)
{
	InitDraw();
}


void QCustomMyDraw::colorrange(int index)
{
	//int rows, columns;
	//QVector<QVector<int> > a3(241, QVector<int>(3)); 
	rangeindex = index;

}