#include "QCustomMySlider.h"

//为了能使用中文
#pragma execution_character_set("utf-8")

QCustomMySlider::QCustomMySlider(QWidget *parent)
	: QWidget(parent)
{
	MaxNum_ = 1000;	            //最大值
	MinNum_ = 0;	                //最小值
	Slider_A_ = MaxNum_;        //滑块A位置
	Slider_B_ = MinNum_;	    //滑块B位置
	Slider_A_Origin = Slider_A_;		//滑块A初始值
	Slider_B_Origin = Slider_B_;		//滑块B初始值

	Style_ = 2;
}

void QCustomMySlider::set_Style(int val)
{
	Style_ = val;
}

void QCustomMySlider::InitSlider()
{
	//初始化画布
	_CanvasRect = frameGeometry();//获取画布的大小
	_CanvasImage = QImage(_CanvasRect.width(), _CanvasRect.height(), QImage::Format_RGB32);

	//绘制背景色
	QColor backColor = qRgb(255, 255, 255);
	_CanvasImage.fill(backColor);
	//qDebug() << _CanvasRect.width() << _CanvasRect.height();

	//绘制外边框
	QPainter painter(&_CanvasImage);
	painter.setPen(QColor(Qt::black));
	painter.drawRect(1,1,_CanvasRect.width()-3, _CanvasRect.height()-3);

	//初始化刻度条
	_ChangingBandRect.setSize(QSize(_CanvasRect.width() - 24, _CanvasRect.height() - 24));
	InitChangingBandImage();

	//将刻度条绘制于画布上
	painter.drawImage(11, 11, _ChangingBandImage);

	//初始化A、B滑块位置
	Slider_A_Pos = (_ChangingBandRect.height() - Slider_A_ * 1.0 / 1000 * _ChangingBandRect.height()) + 11;
	Slider_B_Pos = (_ChangingBandRect.height() - Slider_B_ * 1.0 / 1000 * _ChangingBandRect.height()) + 11;
	//初始化A、B滑块触发区域
	Slider_A_HandleRegion = QRect(0, Slider_A_Pos - 12, _CanvasRect.width(), Slider_A_Pos);
	Slider_B_HandleRegion = QRect(0, Slider_B_Pos, _CanvasRect.width(), Slider_B_Pos + 12);
	//初始化滑块图案
	InitSliderPath();
}

void QCustomMySlider::InitChangingBandImage()
{
	_ChangingBandImage = QImage(_ChangingBandRect.size(), QImage::Format_RGB32);
	QColor color;
	QPainter painter(&_ChangingBandImage);

	if (Style_ == 1)
	{
		for (int i = 0; i < _ChangingBandRect.height(); i++)
		{
			color.setHsv(i*1.0 / _ChangingBandRect.height() * 240, 255, 255, 255);
			painter.fillRect(0, i, _ChangingBandRect.width(), i, QBrush(color));
		}
	}
	else if (Style_ == 2)
	{
		QPainterPath ScalePath;
		ScalePath.moveTo(_ChangingBandRect.width()/2 ,0);
		ScalePath.lineTo(_ChangingBandRect.width() / 2, _ChangingBandRect.height()-1);
		for(int i = 0; i<=10 ; i++)
		{ 
			ScalePath.moveTo(_ChangingBandRect.width() / 2 - 10, i*_ChangingBandRect.height() / 10);
			ScalePath.lineTo(_ChangingBandRect.width() / 2 + 10, i*_ChangingBandRect.height() / 10);
		}
		_ChangingBandImage.fill(QColor(220,220,220));
		QPen pen;
		pen.setColor(Qt::black);
		pen.setWidth(3);
		pen.setCapStyle(Qt::RoundCap);
		painter.setPen(pen);
		painter.drawPath(ScalePath);

		QPainterPath SubScalePath;
		for (int i = 0; i <= 50; i++)
		{
			SubScalePath.moveTo(_ChangingBandRect.width() / 2 - 7, i*_ChangingBandRect.height() / 50);
			SubScalePath.lineTo(_ChangingBandRect.width() / 2 + 7, i*_ChangingBandRect.height() / 50);
		}
		pen.setColor(Qt::black);
		pen.setWidth(1);
		pen.setCapStyle(Qt::FlatCap);
		painter.setPen(pen);
		painter.drawPath(SubScalePath);
	}
}

void QCustomMySlider::InitSliderPath()
{
	path_A.moveTo(4,0);
	path_A.lineTo(4,7);
	path_A.lineTo(_CanvasRect.width()-5,7);
	path_A.lineTo(_CanvasRect.width() - 5,0);
	path_A.lineTo(_CanvasRect.width() - 7,0);
	path_A.lineTo(_CanvasRect.width() - 13, 5);
	path_A.lineTo(12, 5);
	path_A.lineTo(6, 0);
	path_A.closeSubpath();
	path_A.setFillRule(Qt::WindingFill);

	path_B.moveTo(4,0);
	path_B.lineTo(_CanvasRect.width() - 5,0);
	path_B.lineTo(_CanvasRect.width() - 5, 7);
	path_B.lineTo(_CanvasRect.width() - 7, 7);
	path_B.lineTo(_CanvasRect.width() - 13, 2);
	path_B.lineTo(12, 2);
	path_B.lineTo(6, 7);
	path_B.lineTo(4, 7);
	path_B.closeSubpath();
	path_B.setFillRule(Qt::WindingFill);
}

void QCustomMySlider::PaintSlider()
{
	QPainter painter(this);
	painter.setPen(QColor(Qt::black));
	painter.setBrush(QColor(Qt::gray));
	painter.drawPath(path_A.translated(0, Slider_A_Pos - 8));
	painter.drawPath(path_B.translated(0, Slider_B_Pos));
}

void QCustomMySlider::set_Slider_A_Value(int val)
{
	Slider_A_ = val;
	Slider_A_Pos = (_ChangingBandRect.height() - Slider_A_ * 1.0 / 1000 * _ChangingBandRect.height()) + 11;
	Slider_A_HandleRegion = QRect(0, Slider_A_Pos - 10, _CanvasRect.width(), Slider_A_Pos);
	qDebug() << "滑块A值改变" << Slider_A_ << Slider_A_Pos;

}

void QCustomMySlider::set_Slider_B_Value(int val)
{
	Slider_B_ = val;
	Slider_B_Pos = (_ChangingBandRect.height() - Slider_B_ * 1.0 / 1000 * _ChangingBandRect.height()) + 11;
	Slider_B_HandleRegion = QRect(0, Slider_B_Pos, _CanvasRect.width(), Slider_B_Pos + 10);
	qDebug() << "滑块B值改变" << Slider_B_ << Slider_B_Pos;
}

int QCustomMySlider::get_Slider_A_Value()
{
	return Slider_A_;
}
int QCustomMySlider::get_Slider_B_Value()
{
	return Slider_B_;
}


void QCustomMySlider::leaveEvent(QEvent* event)				//鼠标离开事件
{
	QWidget::leaveEvent(event);
	Mouse_State = None;
	repaint();
}

void QCustomMySlider::mousePressEvent(QMouseEvent* event)            //鼠标按下事件
{

	if (Slider_A_HandleRegion.contains(event->pos())) {             //鼠标按下所在区域处于滑块A的触发区域内
		Mouse_State = Slider_A_Handle;
		Cursor_Origin_X = event->x();
		Cursor_Origin_Y = event->y();
		Slider_A_Origin = Slider_A_;		//滑块A初始值
	}
	else if (Slider_B_HandleRegion.contains(event->pos())) {		//鼠标按下所在区域处于滑块B的触发区域内
		Mouse_State = Slider_B_Handle;
		Cursor_Origin_X = event->x();
		Cursor_Origin_Y = event->y();
		Slider_B_Origin = Slider_B_;		//滑块B初始值
	}
	else {
		Mouse_State = None;
	}
	update();
}


void QCustomMySlider::mouseMoveEvent(QMouseEvent* event)         //鼠标移动事件
{
	if (event->buttons() & Qt::LeftButton) {
		int move = (Cursor_Origin_Y - event->y()) * (MaxNum_ - MinNum_) * 1.0 / _ChangingBandRect.height();
		int val;
		switch (Mouse_State) {
		case Slider_A_Handle: {
			if (Slider_A_Origin + move >= MaxNum_)
			{
				val = MaxNum_;
			}
			else if (Slider_B_ < Slider_A_Origin + move && Slider_A_Origin + move < MaxNum_)
			{
				val = Slider_A_Origin + move;
			}
			else if (Slider_B_ >= Slider_A_Origin + move)
			{
				val = Slider_B_ + 1;
			}
			set_Slider_A_Value(val); 
			break;
		}
		case Slider_B_Handle: {
			if (Slider_B_Origin + move <= MinNum_)
			{
				val = MinNum_;
			}
			else if (Slider_A_ > Slider_B_Origin + move && Slider_B_ + move > MinNum_)
			{
				val = Slider_B_Origin + move;
			}
			else if (Slider_A_ <= Slider_B_Origin + move)
			{
				val = Slider_A_ - 1;
			}
			set_Slider_B_Value(val);
			break;
		}
		case None:default: break;

		}
		repaint();
	}

}


void QCustomMySlider::paintEvent(QPaintEvent *e)
{
	QPainter painter(this);
	painter.drawImage(0, 0, _CanvasImage);
	PaintSlider();
}