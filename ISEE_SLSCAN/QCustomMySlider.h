#pragma once

#include <QtWidgets/QWidget>
#include <QPainter> 
#include <QDebug>
#include <QEvent> 
#include <QMouseEvent>

class QCustomMySlider : public QWidget
{
	Q_OBJECT

public:
	QCustomMySlider(QWidget *parent = Q_NULLPTR);

	enum State { Slider_A_Handle, Slider_B_Handle, None };

	void InitSlider();

public slots:
	void set_Slider_A_Value(int);
	void set_Slider_B_Value(int);
	int get_Slider_A_Value();
	int get_Slider_B_Value();

	void set_Style(int);
private:
	int MaxNum_;	 //最大值
	int MinNum_;     //最小值
	int Style_;      //样式

	int Slider_A_;  //滑块A的值
	int Slider_B_;	//滑块B的值
	int Slider_A_Pos; //滑块A的位置
	int Slider_B_Pos; //滑块B的位置

	QPainterPath path_A;	//滑块A绘制路径
	QPainterPath path_B;	//滑块B绘制路径

	QRect Slider_A_HandleRegion;  //滑块A的触发区域
	QRect Slider_B_HandleRegion;  //滑块B的触发区域

	State Mouse_State;			//鼠标状态
	int Cursor_Origin_X;		//光标初始位置X
	int Cursor_Origin_Y;		//光标初始位置Y
	int Slider_A_Origin;		//滑块A初始值
	int Slider_B_Origin;		//滑块B初始值

	QRect _CanvasRect;//画布区域
	QImage _CanvasImage;//画布
	QImage _ChangingBandImage;  //色标条画布

	QRect _ChangingBandRect;



	void InitChangingBandImage();
	void InitSliderPath();

	void PaintSlider();
signals:
	void Slider_A_ValueChanged(int);
	void Slider_B_ValueChanged(int);


protected:
	void paintEvent(QPaintEvent *);
	void mousePressEvent(QMouseEvent* event);
	void mouseMoveEvent(QMouseEvent* event);
	//void keyPressEvent(QKeyEvent *event);
	void leaveEvent(QEvent* event);


};
