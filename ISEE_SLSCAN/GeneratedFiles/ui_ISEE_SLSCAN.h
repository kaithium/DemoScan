/********************************************************************************
** Form generated from reading UI file 'ISEE_SLSCAN.ui'
**
** Created by: Qt User Interface Compiler version 5.13.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ISEE_SLSCAN_H
#define UI_ISEE_SLSCAN_H

#include <QCustomMyDraw.h>
#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_ISEE_SLSCANClass
{
public:
    QWidget *centralWidget;
    QCustomPlot *Transmission_Wave_Plot_Canvas;
    QWidget *widget;
    QWidget *gridLayoutWidget_9;
    QGridLayout *gridLayout_9;
    QLabel *X_Scan_Precision_label;
    QDoubleSpinBox *X_move_distance_Input;
    QLabel *Y_Scan_Range_label;
    QLabel *X_Scan_Range_label;
    QLabel *Y_move_distance_label;
    QDoubleSpinBox *Y_Scan_Precision_Input;
    QDoubleSpinBox *X_Scan_Precision_Input;
    QLabel *X_move_distance_label;
    QPushButton *Y_Minus_Button;
    QPushButton *Module_Connect_Button;
    QDoubleSpinBox *Y_move_distance_Input;
    QSpinBox *X_move_speed_Input;
    QLabel *Y_Scan_Precision_label;
    QPushButton *Start_Scan_Button;
    QPushButton *Y_Plush_Button;
    QPushButton *Module_Init_Button;
    QDoubleSpinBox *X_Scan_Range_Input;
    QLabel *CurrentCycleNum_label;
    QPushButton *Force_Stop_Button;
    QLabel *Module_Connect_Status_label;
    QPushButton *X_Plush_Button;
    QPushButton *Back_origin_point_Button;
    QLabel *Y_move_speed_label;
    QSpinBox *Y_move_speed_Input;
    QPushButton *Set_zero_point_Button;
    QPushButton *Back_zero_point_Button;
    QLabel *Cycle_Scan_Interval_Times_label;
    QPushButton *Cycle_Scan_Button;
    QSpinBox *Cycle_Scan_Interval_Times_Input;
    QPushButton *X_Minus_Button;
    QDoubleSpinBox *Y_Scan_Range_Input;
    QLabel *Cycle_Scan_Interval_label;
    QLabel *X_move_speed_label;
    QSpinBox *Cycle_Scan_Interval_Input;
    QComboBox *ProgramMode_comboBox;
    QHBoxLayout *horizontalLayout_8;
    QLabel *Y_0_label;
    QSpinBox *Y_0_spinBox;
    QHBoxLayout *horizontalLayout_2;
    QHBoxLayout *horizontalLayout_7;
    QLabel *X_0_label;
    QSpinBox *X_0_spinBox;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *ATS_connect_button;
    QLabel *ATS_connect_status_label;
    QPushButton *Save_Image_Button;
    QCustomPlot *Reflaction_Wave_Plot_Canvas;
    QLabel *TransmissionWave_label;
    QLabel *ReflectionWave_label;
    QLineEdit *SavePos_lineEdit;
    QPushButton *SavePos_Button;
    QPushButton *Save_Image_Button_2;
    QPushButton *Save_Image_Button_3;
    QLineEdit *FileName_lineEdit;
    QCheckBox *SavePicOnly_checkBox;
    QWidget *widget_2;
    QWidget *gridLayoutWidget_5;
    QGridLayout *gridLayout_5;
    QDoubleSpinBox *TrEnd_input;
    QLabel *EmitVoltage_label;
    QSpinBox *PulseWidth_spinBox;
    QCheckBox *ReflectionGain_checkBox;
    QLabel *pe_setting_gate_a_width_label_1;
    QDoubleSpinBox *ReStrat_input;
    QLabel *pe_setting_average_rate_label_1;
    QSpinBox *RepeatPeriod_spinBox;
    QComboBox *Transmission_Sampling_voltageRange_comboBox;
    QLabel *Reflection_Sampling_voltageRange_label;
    QLineEdit *tranLimitV_lineEdit;
    QLabel *pe_setting_gate_b_label_1;
    QComboBox *Reflection_Sampling_voltageRange_comboBox;
    QLabel *label;
    QSpinBox *Average_rate_input;
    QDoubleSpinBox *ReEnd_input;
    QDoubleSpinBox *TrStrat_input;
    QLabel *RepeatPeriod_label;
    QLCDNumber *EmitFrequency_lcdNumber;
    QLabel *pe_setting_gate_b_pos_label_1;
    QLineEdit *reflLimitV_lineEdit;
    QLabel *pe_setting_gate_b_width_label_1;
    QLabel *EmitFrequency_label;
    QCheckBox *TransmissionGain_checkBox;
    QLabel *label_2;
    QComboBox *SamplingFrq_comboBox;
    QLabel *pe_setting_gate_a_label_1;
    QLabel *pe_setting_delay_label_1;
    QLabel *pe_setting_gate_a_pos_label_1;
    QLabel *PulseWidth_label;
    QLabel *Transmission_Sampling_voltageRange_label;
    QDoubleSpinBox *Delay_time_input;
    QSpinBox *EmitVoltage_spinBox;
    QCheckBox *TransmissionTrace_checkBox;
    QCheckBox *ReflectionTrace_checkBox;
    QLabel *SamplingFrq_label;
    QLabel *ScanTimer_label;
    QLabel *ReFFZ_label;
    QLabel *TrFFZ_label;
    QStackedWidget *ProgramMode_stackedWidget;
    QWidget *page;
    QTabWidget *tabWidget;
    QWidget *tab;
    QCustomMyDraw *MyCustomDraw;
    QWidget *tab_2;
    QCustomMyDraw *MyCustomDraw_2;
    QWidget *page_2;
    QWidget *widget_3;
    QCustomPlot *PLOT_CH1;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout;
    QLabel *label_4;
    QSpinBox *XCH1_spinBox;
    QSpinBox *YCH1_spinBox;
    QLabel *label_3;
    QWidget *gridLayoutWidget_2;
    QGridLayout *gridLayout_2;
    QLabel *Cycle_Scan_Interval_label_2;
    QSpinBox *TimeInval_CH1_Input;
    QLabel *Cycle_Scan_Interval_Times_label_2;
    QSpinBox *RepeatNum_CH1_Input;
    QPushButton *Stop_CH1_Button;
    QPushButton *Start_CH1_Button;
    QLabel *label_5;
    QLineEdit *Savepath_CH1_lineEdit;
    QPushButton *Savepath_CH1_Button;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_3;
    QLabel *pe_setting_gate_a_pos_label_2;
    QDoubleSpinBox *TrStratCH1_input;
    QLabel *pe_setting_gate_a_width_label_2;
    QDoubleSpinBox *TrEndCH1_input;
    QLabel *Record_CH1_label;
    QWidget *widget_4;
    QCustomPlot *PLOT_CH2;
    QWidget *gridLayoutWidget_6;
    QGridLayout *gridLayout_6;
    QLabel *label_9;
    QSpinBox *XCH2_spinBox;
    QSpinBox *YCH2_spinBox;
    QLabel *label_10;
    QWidget *gridLayoutWidget_7;
    QGridLayout *gridLayout_7;
    QLabel *Cycle_Scan_Interval_label_4;
    QSpinBox *TimeInval_CH2_Input;
    QLabel *Cycle_Scan_Interval_Times_label_4;
    QSpinBox *RepeatNum_CH2_Input;
    QPushButton *Stop_CH2_Button;
    QPushButton *Start_CH2_Button;
    QLabel *label_11;
    QLineEdit *Savepath_CH2_lineEdit;
    QPushButton *Savepath_CH2_Button;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout_4;
    QLabel *pe_setting_gate_a_pos_label_4;
    QDoubleSpinBox *TrStratCH2_input;
    QLabel *pe_setting_gate_a_width_label_4;
    QDoubleSpinBox *TrEndCH2_input;
    QLabel *Record_CH2_label;
    QWidget *widget_6;
    QCustomPlot *PLOT_CH4;
    QWidget *gridLayoutWidget_11;
    QGridLayout *gridLayout_11;
    QLabel *label_15;
    QSpinBox *XCH4_spinBox;
    QSpinBox *YCH4_spinBox;
    QLabel *label_16;
    QWidget *gridLayoutWidget_12;
    QGridLayout *gridLayout_12;
    QLabel *Cycle_Scan_Interval_label_6;
    QSpinBox *TimeInval_CH4_Input;
    QLabel *Cycle_Scan_Interval_Times_label_6;
    QSpinBox *RepeatNum_CH4_Input;
    QPushButton *Stop_CH4_Button;
    QPushButton *Start_CH4_Button;
    QLabel *label_17;
    QLineEdit *Savepath_CH4_lineEdit;
    QPushButton *Savepath_CH4_Button;
    QWidget *layoutWidget_3;
    QHBoxLayout *horizontalLayout_6;
    QLabel *pe_setting_gate_a_pos_label_6;
    QDoubleSpinBox *TrStratCH4_input;
    QLabel *pe_setting_gate_a_width_label_6;
    QDoubleSpinBox *TrEndCH4_input;
    QLabel *Record_CH4_label;
    QWidget *widget_5;
    QCustomPlot *PLOT_CH3;
    QWidget *gridLayoutWidget_8;
    QGridLayout *gridLayout_8;
    QLabel *label_12;
    QSpinBox *XCH3_spinBox;
    QSpinBox *YCH3_spinBox;
    QLabel *label_13;
    QWidget *gridLayoutWidget_10;
    QGridLayout *gridLayout_10;
    QLabel *Cycle_Scan_Interval_label_5;
    QSpinBox *TimeInval_CH3_Input;
    QLabel *Cycle_Scan_Interval_Times_label_5;
    QSpinBox *RepeatNum_CH3_Input;
    QPushButton *Stop_CH3_Button;
    QPushButton *Start_CH3_Button;
    QLabel *label_14;
    QLineEdit *Savepath_CH3_lineEdit;
    QPushButton *Savepath_CH3_Button;
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout_5;
    QLabel *pe_setting_gate_a_pos_label_5;
    QDoubleSpinBox *TrStratCH3_input;
    QLabel *pe_setting_gate_a_width_label_5;
    QDoubleSpinBox *TrEndCH3_input;
    QLabel *Record_CH3_label;
    QComboBox *FunctionMode_comboBox;
    QMenuBar *menuBar;
    QMenu *menuInfo;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *ISEE_SLSCANClass)
    {
        if (ISEE_SLSCANClass->objectName().isEmpty())
            ISEE_SLSCANClass->setObjectName(QString::fromUtf8("ISEE_SLSCANClass"));
        ISEE_SLSCANClass->resize(1745, 1000);
        centralWidget = new QWidget(ISEE_SLSCANClass);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        Transmission_Wave_Plot_Canvas = new QCustomPlot(centralWidget);
        Transmission_Wave_Plot_Canvas->setObjectName(QString::fromUtf8("Transmission_Wave_Plot_Canvas"));
        Transmission_Wave_Plot_Canvas->setGeometry(QRect(10, 350, 861, 281));
        widget = new QWidget(centralWidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 0, 431, 321));
        QFont font;
        font.setFamily(QString::fromUtf8("Arial"));
        font.setPointSize(10);
        font.setBold(false);
        font.setWeight(50);
        widget->setFont(font);
        widget->setAutoFillBackground(true);
        gridLayoutWidget_9 = new QWidget(widget);
        gridLayoutWidget_9->setObjectName(QString::fromUtf8("gridLayoutWidget_9"));
        gridLayoutWidget_9->setGeometry(QRect(10, 10, 411, 301));
        gridLayout_9 = new QGridLayout(gridLayoutWidget_9);
        gridLayout_9->setSpacing(6);
        gridLayout_9->setContentsMargins(11, 11, 11, 11);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        gridLayout_9->setContentsMargins(0, 0, 0, 0);
        X_Scan_Precision_label = new QLabel(gridLayoutWidget_9);
        X_Scan_Precision_label->setObjectName(QString::fromUtf8("X_Scan_Precision_label"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Arial"));
        font1.setPointSize(9);
        X_Scan_Precision_label->setFont(font1);

        gridLayout_9->addWidget(X_Scan_Precision_label, 9, 0, 1, 1);

        X_move_distance_Input = new QDoubleSpinBox(gridLayoutWidget_9);
        X_move_distance_Input->setObjectName(QString::fromUtf8("X_move_distance_Input"));
        X_move_distance_Input->setDecimals(1);
        X_move_distance_Input->setMaximum(450.000000000000000);
        X_move_distance_Input->setValue(5.000000000000000);

        gridLayout_9->addWidget(X_move_distance_Input, 4, 1, 1, 1);

        Y_Scan_Range_label = new QLabel(gridLayoutWidget_9);
        Y_Scan_Range_label->setObjectName(QString::fromUtf8("Y_Scan_Range_label"));
        Y_Scan_Range_label->setFont(font1);
        Y_Scan_Range_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(Y_Scan_Range_label, 8, 2, 1, 1);

        X_Scan_Range_label = new QLabel(gridLayoutWidget_9);
        X_Scan_Range_label->setObjectName(QString::fromUtf8("X_Scan_Range_label"));
        X_Scan_Range_label->setFont(font1);

        gridLayout_9->addWidget(X_Scan_Range_label, 8, 0, 1, 1);

        Y_move_distance_label = new QLabel(gridLayoutWidget_9);
        Y_move_distance_label->setObjectName(QString::fromUtf8("Y_move_distance_label"));
        Y_move_distance_label->setFont(font1);
        Y_move_distance_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(Y_move_distance_label, 4, 2, 1, 1);

        Y_Scan_Precision_Input = new QDoubleSpinBox(gridLayoutWidget_9);
        Y_Scan_Precision_Input->setObjectName(QString::fromUtf8("Y_Scan_Precision_Input"));
        Y_Scan_Precision_Input->setDecimals(1);
        Y_Scan_Precision_Input->setMinimum(0.200000000000000);
        Y_Scan_Precision_Input->setSingleStep(0.200000000000000);
        Y_Scan_Precision_Input->setValue(1.000000000000000);

        gridLayout_9->addWidget(Y_Scan_Precision_Input, 9, 3, 1, 1);

        X_Scan_Precision_Input = new QDoubleSpinBox(gridLayoutWidget_9);
        X_Scan_Precision_Input->setObjectName(QString::fromUtf8("X_Scan_Precision_Input"));
        X_Scan_Precision_Input->setDecimals(1);
        X_Scan_Precision_Input->setMinimum(0.200000000000000);
        X_Scan_Precision_Input->setSingleStep(0.200000000000000);
        X_Scan_Precision_Input->setValue(1.000000000000000);

        gridLayout_9->addWidget(X_Scan_Precision_Input, 9, 1, 1, 1);

        X_move_distance_label = new QLabel(gridLayoutWidget_9);
        X_move_distance_label->setObjectName(QString::fromUtf8("X_move_distance_label"));
        X_move_distance_label->setFont(font1);
        X_move_distance_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(X_move_distance_label, 4, 0, 1, 1);

        Y_Minus_Button = new QPushButton(gridLayoutWidget_9);
        Y_Minus_Button->setObjectName(QString::fromUtf8("Y_Minus_Button"));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Arial"));
        font2.setPointSize(12);
        font2.setBold(false);
        font2.setWeight(50);
        Y_Minus_Button->setFont(font2);

        gridLayout_9->addWidget(Y_Minus_Button, 3, 3, 1, 1);

        Module_Connect_Button = new QPushButton(gridLayoutWidget_9);
        Module_Connect_Button->setObjectName(QString::fromUtf8("Module_Connect_Button"));
        QFont font3;
        font3.setFamily(QString::fromUtf8("Arial"));
        font3.setBold(true);
        font3.setWeight(75);
        Module_Connect_Button->setFont(font3);

        gridLayout_9->addWidget(Module_Connect_Button, 1, 0, 1, 2);

        Y_move_distance_Input = new QDoubleSpinBox(gridLayoutWidget_9);
        Y_move_distance_Input->setObjectName(QString::fromUtf8("Y_move_distance_Input"));
        Y_move_distance_Input->setDecimals(1);
        Y_move_distance_Input->setMaximum(300.000000000000000);
        Y_move_distance_Input->setValue(5.000000000000000);

        gridLayout_9->addWidget(Y_move_distance_Input, 4, 3, 1, 1);

        X_move_speed_Input = new QSpinBox(gridLayoutWidget_9);
        X_move_speed_Input->setObjectName(QString::fromUtf8("X_move_speed_Input"));
        X_move_speed_Input->setMaximum(200);
        X_move_speed_Input->setValue(20);

        gridLayout_9->addWidget(X_move_speed_Input, 7, 1, 1, 1);

        Y_Scan_Precision_label = new QLabel(gridLayoutWidget_9);
        Y_Scan_Precision_label->setObjectName(QString::fromUtf8("Y_Scan_Precision_label"));
        Y_Scan_Precision_label->setFont(font1);
        Y_Scan_Precision_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(Y_Scan_Precision_label, 9, 2, 1, 1);

        Start_Scan_Button = new QPushButton(gridLayoutWidget_9);
        Start_Scan_Button->setObjectName(QString::fromUtf8("Start_Scan_Button"));
        QFont font4;
        font4.setFamily(QString::fromUtf8("Arial"));
        font4.setPointSize(10);
        font4.setBold(true);
        font4.setWeight(75);
        Start_Scan_Button->setFont(font4);
        Start_Scan_Button->setIconSize(QSize(16, 16));

        gridLayout_9->addWidget(Start_Scan_Button, 11, 0, 1, 1);

        Y_Plush_Button = new QPushButton(gridLayoutWidget_9);
        Y_Plush_Button->setObjectName(QString::fromUtf8("Y_Plush_Button"));
        Y_Plush_Button->setFont(font2);

        gridLayout_9->addWidget(Y_Plush_Button, 3, 2, 1, 1);

        Module_Init_Button = new QPushButton(gridLayoutWidget_9);
        Module_Init_Button->setObjectName(QString::fromUtf8("Module_Init_Button"));
        Module_Init_Button->setFont(font3);

        gridLayout_9->addWidget(Module_Init_Button, 1, 2, 1, 2);

        X_Scan_Range_Input = new QDoubleSpinBox(gridLayoutWidget_9);
        X_Scan_Range_Input->setObjectName(QString::fromUtf8("X_Scan_Range_Input"));
        X_Scan_Range_Input->setDecimals(1);
        X_Scan_Range_Input->setMinimum(1.000000000000000);
        X_Scan_Range_Input->setMaximum(450.000000000000000);

        gridLayout_9->addWidget(X_Scan_Range_Input, 8, 1, 1, 1);

        CurrentCycleNum_label = new QLabel(gridLayoutWidget_9);
        CurrentCycleNum_label->setObjectName(QString::fromUtf8("CurrentCycleNum_label"));

        gridLayout_9->addWidget(CurrentCycleNum_label, 13, 1, 1, 1);

        Force_Stop_Button = new QPushButton(gridLayoutWidget_9);
        Force_Stop_Button->setObjectName(QString::fromUtf8("Force_Stop_Button"));
        Force_Stop_Button->setFont(font4);

        gridLayout_9->addWidget(Force_Stop_Button, 11, 1, 1, 1);

        Module_Connect_Status_label = new QLabel(gridLayoutWidget_9);
        Module_Connect_Status_label->setObjectName(QString::fromUtf8("Module_Connect_Status_label"));

        gridLayout_9->addWidget(Module_Connect_Status_label, 0, 0, 1, 2);

        X_Plush_Button = new QPushButton(gridLayoutWidget_9);
        X_Plush_Button->setObjectName(QString::fromUtf8("X_Plush_Button"));
        X_Plush_Button->setFont(font2);

        gridLayout_9->addWidget(X_Plush_Button, 3, 0, 1, 1);

        Back_origin_point_Button = new QPushButton(gridLayoutWidget_9);
        Back_origin_point_Button->setObjectName(QString::fromUtf8("Back_origin_point_Button"));

        gridLayout_9->addWidget(Back_origin_point_Button, 0, 3, 1, 1);

        Y_move_speed_label = new QLabel(gridLayoutWidget_9);
        Y_move_speed_label->setObjectName(QString::fromUtf8("Y_move_speed_label"));
        Y_move_speed_label->setFont(font1);
        Y_move_speed_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(Y_move_speed_label, 7, 2, 1, 1);

        Y_move_speed_Input = new QSpinBox(gridLayoutWidget_9);
        Y_move_speed_Input->setObjectName(QString::fromUtf8("Y_move_speed_Input"));
        Y_move_speed_Input->setMaximum(200);
        Y_move_speed_Input->setValue(20);

        gridLayout_9->addWidget(Y_move_speed_Input, 7, 3, 1, 1);

        Set_zero_point_Button = new QPushButton(gridLayoutWidget_9);
        Set_zero_point_Button->setObjectName(QString::fromUtf8("Set_zero_point_Button"));
        QFont font5;
        font5.setFamily(QString::fromUtf8("Arial"));
        font5.setBold(false);
        font5.setWeight(50);
        Set_zero_point_Button->setFont(font5);

        gridLayout_9->addWidget(Set_zero_point_Button, 10, 0, 1, 1);

        Back_zero_point_Button = new QPushButton(gridLayoutWidget_9);
        Back_zero_point_Button->setObjectName(QString::fromUtf8("Back_zero_point_Button"));
        Back_zero_point_Button->setFont(font5);

        gridLayout_9->addWidget(Back_zero_point_Button, 10, 1, 1, 1);

        Cycle_Scan_Interval_Times_label = new QLabel(gridLayoutWidget_9);
        Cycle_Scan_Interval_Times_label->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Times_label"));
        Cycle_Scan_Interval_Times_label->setLayoutDirection(Qt::LeftToRight);
        Cycle_Scan_Interval_Times_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(Cycle_Scan_Interval_Times_label, 13, 2, 1, 1);

        Cycle_Scan_Button = new QPushButton(gridLayoutWidget_9);
        Cycle_Scan_Button->setObjectName(QString::fromUtf8("Cycle_Scan_Button"));
        Cycle_Scan_Button->setFont(font4);

        gridLayout_9->addWidget(Cycle_Scan_Button, 13, 0, 1, 1);

        Cycle_Scan_Interval_Times_Input = new QSpinBox(gridLayoutWidget_9);
        Cycle_Scan_Interval_Times_Input->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Times_Input"));
        Cycle_Scan_Interval_Times_Input->setMinimum(-1);
        Cycle_Scan_Interval_Times_Input->setMaximum(10000);
        Cycle_Scan_Interval_Times_Input->setValue(-1);

        gridLayout_9->addWidget(Cycle_Scan_Interval_Times_Input, 13, 3, 1, 1);

        X_Minus_Button = new QPushButton(gridLayoutWidget_9);
        X_Minus_Button->setObjectName(QString::fromUtf8("X_Minus_Button"));
        X_Minus_Button->setFont(font2);

        gridLayout_9->addWidget(X_Minus_Button, 3, 1, 1, 1);

        Y_Scan_Range_Input = new QDoubleSpinBox(gridLayoutWidget_9);
        Y_Scan_Range_Input->setObjectName(QString::fromUtf8("Y_Scan_Range_Input"));
        Y_Scan_Range_Input->setDecimals(1);
        Y_Scan_Range_Input->setMinimum(1.000000000000000);
        Y_Scan_Range_Input->setMaximum(300.000000000000000);

        gridLayout_9->addWidget(Y_Scan_Range_Input, 8, 3, 1, 1);

        Cycle_Scan_Interval_label = new QLabel(gridLayoutWidget_9);
        Cycle_Scan_Interval_label->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_label"));
        Cycle_Scan_Interval_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(Cycle_Scan_Interval_label, 11, 2, 1, 1);

        X_move_speed_label = new QLabel(gridLayoutWidget_9);
        X_move_speed_label->setObjectName(QString::fromUtf8("X_move_speed_label"));
        X_move_speed_label->setFont(font1);
        X_move_speed_label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_9->addWidget(X_move_speed_label, 7, 0, 1, 1);

        Cycle_Scan_Interval_Input = new QSpinBox(gridLayoutWidget_9);
        Cycle_Scan_Interval_Input->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Input"));
        Cycle_Scan_Interval_Input->setMinimum(30);
        Cycle_Scan_Interval_Input->setMaximum(3600);
        Cycle_Scan_Interval_Input->setValue(30);

        gridLayout_9->addWidget(Cycle_Scan_Interval_Input, 11, 3, 1, 1);

        ProgramMode_comboBox = new QComboBox(gridLayoutWidget_9);
        ProgramMode_comboBox->addItem(QString());
        ProgramMode_comboBox->addItem(QString());
        ProgramMode_comboBox->setObjectName(QString::fromUtf8("ProgramMode_comboBox"));

        gridLayout_9->addWidget(ProgramMode_comboBox, 0, 2, 1, 1);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        Y_0_label = new QLabel(gridLayoutWidget_9);
        Y_0_label->setObjectName(QString::fromUtf8("Y_0_label"));

        horizontalLayout_8->addWidget(Y_0_label);

        Y_0_spinBox = new QSpinBox(gridLayoutWidget_9);
        Y_0_spinBox->setObjectName(QString::fromUtf8("Y_0_spinBox"));
        Y_0_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        Y_0_spinBox->setMaximum(3000);

        horizontalLayout_8->addWidget(Y_0_spinBox);


        gridLayout_9->addLayout(horizontalLayout_8, 10, 3, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        X_0_label = new QLabel(gridLayoutWidget_9);
        X_0_label->setObjectName(QString::fromUtf8("X_0_label"));

        horizontalLayout_7->addWidget(X_0_label);

        X_0_spinBox = new QSpinBox(gridLayoutWidget_9);
        X_0_spinBox->setObjectName(QString::fromUtf8("X_0_spinBox"));
        X_0_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        X_0_spinBox->setMaximum(4500);

        horizontalLayout_7->addWidget(X_0_spinBox);


        horizontalLayout_2->addLayout(horizontalLayout_7);


        gridLayout_9->addLayout(horizontalLayout_2, 10, 2, 1, 1);

        horizontalLayoutWidget = new QWidget(centralWidget);
        horizontalLayoutWidget->setObjectName(QString::fromUtf8("horizontalLayoutWidget"));
        horizontalLayoutWidget->setGeometry(QRect(430, 0, 421, 31));
        horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        ATS_connect_button = new QPushButton(horizontalLayoutWidget);
        ATS_connect_button->setObjectName(QString::fromUtf8("ATS_connect_button"));
        QFont font6;
        font6.setFamily(QString::fromUtf8("Arial"));
        font6.setPointSize(10);
        font6.setBold(true);
        font6.setWeight(75);
        font6.setStrikeOut(false);
        ATS_connect_button->setFont(font6);
        ATS_connect_button->setAutoFillBackground(false);

        horizontalLayout->addWidget(ATS_connect_button);

        ATS_connect_status_label = new QLabel(horizontalLayoutWidget);
        ATS_connect_status_label->setObjectName(QString::fromUtf8("ATS_connect_status_label"));
        QFont font7;
        font7.setFamily(QString::fromUtf8("Arial"));
        font7.setPointSize(11);
        font7.setBold(false);
        font7.setWeight(50);
        ATS_connect_status_label->setFont(font7);

        horizontalLayout->addWidget(ATS_connect_status_label);

        Save_Image_Button = new QPushButton(centralWidget);
        Save_Image_Button->setObjectName(QString::fromUtf8("Save_Image_Button"));
        Save_Image_Button->setGeometry(QRect(1630, 10, 101, 31));
        Save_Image_Button->setFont(font);
        Reflaction_Wave_Plot_Canvas = new QCustomPlot(centralWidget);
        Reflaction_Wave_Plot_Canvas->setObjectName(QString::fromUtf8("Reflaction_Wave_Plot_Canvas"));
        Reflaction_Wave_Plot_Canvas->setGeometry(QRect(10, 660, 861, 281));
        TransmissionWave_label = new QLabel(centralWidget);
        TransmissionWave_label->setObjectName(QString::fromUtf8("TransmissionWave_label"));
        TransmissionWave_label->setGeometry(QRect(10, 330, 181, 16));
        QFont font8;
        font8.setFamily(QString::fromUtf8("Arial Black"));
        font8.setPointSize(12);
        font8.setBold(true);
        font8.setWeight(75);
        TransmissionWave_label->setFont(font8);
        ReflectionWave_label = new QLabel(centralWidget);
        ReflectionWave_label->setObjectName(QString::fromUtf8("ReflectionWave_label"));
        ReflectionWave_label->setGeometry(QRect(10, 640, 151, 16));
        ReflectionWave_label->setFont(font8);
        SavePos_lineEdit = new QLineEdit(centralWidget);
        SavePos_lineEdit->setObjectName(QString::fromUtf8("SavePos_lineEdit"));
        SavePos_lineEdit->setGeometry(QRect(880, 10, 401, 20));
        SavePos_lineEdit->setReadOnly(true);
        SavePos_Button = new QPushButton(centralWidget);
        SavePos_Button->setObjectName(QString::fromUtf8("SavePos_Button"));
        SavePos_Button->setGeometry(QRect(880, 40, 91, 23));
        Save_Image_Button_2 = new QPushButton(centralWidget);
        Save_Image_Button_2->setObjectName(QString::fromUtf8("Save_Image_Button_2"));
        Save_Image_Button_2->setGeometry(QRect(190, 330, 51, 21));
        Save_Image_Button_2->setFont(font);
        Save_Image_Button_3 = new QPushButton(centralWidget);
        Save_Image_Button_3->setObjectName(QString::fromUtf8("Save_Image_Button_3"));
        Save_Image_Button_3->setGeometry(QRect(190, 640, 51, 21));
        Save_Image_Button_3->setFont(font);
        FileName_lineEdit = new QLineEdit(centralWidget);
        FileName_lineEdit->setObjectName(QString::fromUtf8("FileName_lineEdit"));
        FileName_lineEdit->setGeometry(QRect(1290, 10, 131, 20));
        SavePicOnly_checkBox = new QCheckBox(centralWidget);
        SavePicOnly_checkBox->setObjectName(QString::fromUtf8("SavePicOnly_checkBox"));
        SavePicOnly_checkBox->setGeometry(QRect(980, 40, 121, 21));
        SavePicOnly_checkBox->setChecked(true);
        widget_2 = new QWidget(centralWidget);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        widget_2->setGeometry(QRect(420, 30, 451, 321));
        gridLayoutWidget_5 = new QWidget(widget_2);
        gridLayoutWidget_5->setObjectName(QString::fromUtf8("gridLayoutWidget_5"));
        gridLayoutWidget_5->setGeometry(QRect(10, 10, 429, 307));
        gridLayout_5 = new QGridLayout(gridLayoutWidget_5);
        gridLayout_5->setSpacing(6);
        gridLayout_5->setContentsMargins(11, 11, 11, 11);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        gridLayout_5->setVerticalSpacing(11);
        gridLayout_5->setContentsMargins(0, 0, 0, 0);
        TrEnd_input = new QDoubleSpinBox(gridLayoutWidget_5);
        TrEnd_input->setObjectName(QString::fromUtf8("TrEnd_input"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(TrEnd_input->sizePolicy().hasHeightForWidth());
        TrEnd_input->setSizePolicy(sizePolicy);
        QFont font9;
        font9.setFamily(QString::fromUtf8("Arial"));
        TrEnd_input->setFont(font9);
        TrEnd_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrEnd_input->setMaximum(500.000000000000000);

        gridLayout_5->addWidget(TrEnd_input, 9, 1, 1, 1);

        EmitVoltage_label = new QLabel(gridLayoutWidget_5);
        EmitVoltage_label->setObjectName(QString::fromUtf8("EmitVoltage_label"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(EmitVoltage_label->sizePolicy().hasHeightForWidth());
        EmitVoltage_label->setSizePolicy(sizePolicy1);
        EmitVoltage_label->setFont(font9);

        gridLayout_5->addWidget(EmitVoltage_label, 1, 0, 1, 1);

        PulseWidth_spinBox = new QSpinBox(gridLayoutWidget_5);
        PulseWidth_spinBox->setObjectName(QString::fromUtf8("PulseWidth_spinBox"));
        sizePolicy.setHeightForWidth(PulseWidth_spinBox->sizePolicy().hasHeightForWidth());
        PulseWidth_spinBox->setSizePolicy(sizePolicy);
        PulseWidth_spinBox->setFont(font9);
        PulseWidth_spinBox->setMinimum(30);
        PulseWidth_spinBox->setMaximum(10000);
        PulseWidth_spinBox->setValue(250);

        gridLayout_5->addWidget(PulseWidth_spinBox, 2, 1, 1, 1);

        ReflectionGain_checkBox = new QCheckBox(gridLayoutWidget_5);
        ReflectionGain_checkBox->setObjectName(QString::fromUtf8("ReflectionGain_checkBox"));
        sizePolicy1.setHeightForWidth(ReflectionGain_checkBox->sizePolicy().hasHeightForWidth());
        ReflectionGain_checkBox->setSizePolicy(sizePolicy1);
        ReflectionGain_checkBox->setFont(font9);

        gridLayout_5->addWidget(ReflectionGain_checkBox, 11, 2, 1, 1);

        pe_setting_gate_a_width_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_gate_a_width_label_1->setObjectName(QString::fromUtf8("pe_setting_gate_a_width_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_width_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_width_label_1->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_width_label_1->setFont(font9);

        gridLayout_5->addWidget(pe_setting_gate_a_width_label_1, 9, 0, 1, 1);

        ReStrat_input = new QDoubleSpinBox(gridLayoutWidget_5);
        ReStrat_input->setObjectName(QString::fromUtf8("ReStrat_input"));
        sizePolicy.setHeightForWidth(ReStrat_input->sizePolicy().hasHeightForWidth());
        ReStrat_input->setSizePolicy(sizePolicy);
        ReStrat_input->setFont(font9);
        ReStrat_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        ReStrat_input->setMaximum(500.000000000000000);

        gridLayout_5->addWidget(ReStrat_input, 8, 3, 1, 1);

        pe_setting_average_rate_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_average_rate_label_1->setObjectName(QString::fromUtf8("pe_setting_average_rate_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_average_rate_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_average_rate_label_1->setSizePolicy(sizePolicy1);
        pe_setting_average_rate_label_1->setFont(font9);

        gridLayout_5->addWidget(pe_setting_average_rate_label_1, 5, 0, 1, 1);

        RepeatPeriod_spinBox = new QSpinBox(gridLayoutWidget_5);
        RepeatPeriod_spinBox->setObjectName(QString::fromUtf8("RepeatPeriod_spinBox"));
        sizePolicy.setHeightForWidth(RepeatPeriod_spinBox->sizePolicy().hasHeightForWidth());
        RepeatPeriod_spinBox->setSizePolicy(sizePolicy);
        RepeatPeriod_spinBox->setFont(font9);
        RepeatPeriod_spinBox->setAlignment(Qt::AlignCenter);
        RepeatPeriod_spinBox->setMinimum(1);
        RepeatPeriod_spinBox->setMaximum(10);
        RepeatPeriod_spinBox->setValue(1);

        gridLayout_5->addWidget(RepeatPeriod_spinBox, 1, 3, 1, 1);

        Transmission_Sampling_voltageRange_comboBox = new QComboBox(gridLayoutWidget_5);
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->addItem(QString());
        Transmission_Sampling_voltageRange_comboBox->setObjectName(QString::fromUtf8("Transmission_Sampling_voltageRange_comboBox"));
        sizePolicy.setHeightForWidth(Transmission_Sampling_voltageRange_comboBox->sizePolicy().hasHeightForWidth());
        Transmission_Sampling_voltageRange_comboBox->setSizePolicy(sizePolicy);
        Transmission_Sampling_voltageRange_comboBox->setFont(font9);

        gridLayout_5->addWidget(Transmission_Sampling_voltageRange_comboBox, 7, 1, 1, 1);

        Reflection_Sampling_voltageRange_label = new QLabel(gridLayoutWidget_5);
        Reflection_Sampling_voltageRange_label->setObjectName(QString::fromUtf8("Reflection_Sampling_voltageRange_label"));
        sizePolicy1.setHeightForWidth(Reflection_Sampling_voltageRange_label->sizePolicy().hasHeightForWidth());
        Reflection_Sampling_voltageRange_label->setSizePolicy(sizePolicy1);
        Reflection_Sampling_voltageRange_label->setFont(font9);

        gridLayout_5->addWidget(Reflection_Sampling_voltageRange_label, 7, 2, 1, 1);

        tranLimitV_lineEdit = new QLineEdit(gridLayoutWidget_5);
        tranLimitV_lineEdit->setObjectName(QString::fromUtf8("tranLimitV_lineEdit"));
        sizePolicy.setHeightForWidth(tranLimitV_lineEdit->sizePolicy().hasHeightForWidth());
        tranLimitV_lineEdit->setSizePolicy(sizePolicy);
        tranLimitV_lineEdit->setFont(font9);
        tranLimitV_lineEdit->setContextMenuPolicy(Qt::CustomContextMenu);

        gridLayout_5->addWidget(tranLimitV_lineEdit, 10, 1, 1, 1);

        pe_setting_gate_b_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_gate_b_label_1->setObjectName(QString::fromUtf8("pe_setting_gate_b_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_b_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_gate_b_label_1->setSizePolicy(sizePolicy1);
        pe_setting_gate_b_label_1->setFont(font4);

        gridLayout_5->addWidget(pe_setting_gate_b_label_1, 6, 2, 1, 1);

        Reflection_Sampling_voltageRange_comboBox = new QComboBox(gridLayoutWidget_5);
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->addItem(QString());
        Reflection_Sampling_voltageRange_comboBox->setObjectName(QString::fromUtf8("Reflection_Sampling_voltageRange_comboBox"));
        sizePolicy.setHeightForWidth(Reflection_Sampling_voltageRange_comboBox->sizePolicy().hasHeightForWidth());
        Reflection_Sampling_voltageRange_comboBox->setSizePolicy(sizePolicy);
        Reflection_Sampling_voltageRange_comboBox->setFont(font9);

        gridLayout_5->addWidget(Reflection_Sampling_voltageRange_comboBox, 7, 3, 1, 1);

        label = new QLabel(gridLayoutWidget_5);
        label->setObjectName(QString::fromUtf8("label"));
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);
        label->setFont(font9);

        gridLayout_5->addWidget(label, 10, 0, 1, 1);

        Average_rate_input = new QSpinBox(gridLayoutWidget_5);
        Average_rate_input->setObjectName(QString::fromUtf8("Average_rate_input"));
        Average_rate_input->setEnabled(true);
        sizePolicy.setHeightForWidth(Average_rate_input->sizePolicy().hasHeightForWidth());
        Average_rate_input->setSizePolicy(sizePolicy);
        Average_rate_input->setFont(font9);
        Average_rate_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        Average_rate_input->setMinimum(1);
        Average_rate_input->setMaximum(256);
        Average_rate_input->setValue(64);

        gridLayout_5->addWidget(Average_rate_input, 5, 1, 1, 1);

        ReEnd_input = new QDoubleSpinBox(gridLayoutWidget_5);
        ReEnd_input->setObjectName(QString::fromUtf8("ReEnd_input"));
        sizePolicy.setHeightForWidth(ReEnd_input->sizePolicy().hasHeightForWidth());
        ReEnd_input->setSizePolicy(sizePolicy);
        ReEnd_input->setFont(font9);
        ReEnd_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        ReEnd_input->setMaximum(500.000000000000000);

        gridLayout_5->addWidget(ReEnd_input, 9, 3, 1, 1);

        TrStrat_input = new QDoubleSpinBox(gridLayoutWidget_5);
        TrStrat_input->setObjectName(QString::fromUtf8("TrStrat_input"));
        sizePolicy.setHeightForWidth(TrStrat_input->sizePolicy().hasHeightForWidth());
        TrStrat_input->setSizePolicy(sizePolicy);
        TrStrat_input->setFont(font9);
        TrStrat_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrStrat_input->setMaximum(500.000000000000000);

        gridLayout_5->addWidget(TrStrat_input, 8, 1, 1, 1);

        RepeatPeriod_label = new QLabel(gridLayoutWidget_5);
        RepeatPeriod_label->setObjectName(QString::fromUtf8("RepeatPeriod_label"));
        sizePolicy1.setHeightForWidth(RepeatPeriod_label->sizePolicy().hasHeightForWidth());
        RepeatPeriod_label->setSizePolicy(sizePolicy1);
        RepeatPeriod_label->setFont(font9);

        gridLayout_5->addWidget(RepeatPeriod_label, 1, 2, 1, 1);

        EmitFrequency_lcdNumber = new QLCDNumber(gridLayoutWidget_5);
        EmitFrequency_lcdNumber->setObjectName(QString::fromUtf8("EmitFrequency_lcdNumber"));
        sizePolicy.setHeightForWidth(EmitFrequency_lcdNumber->sizePolicy().hasHeightForWidth());
        EmitFrequency_lcdNumber->setSizePolicy(sizePolicy);
        EmitFrequency_lcdNumber->setFont(font9);
        EmitFrequency_lcdNumber->setFrameShape(QFrame::Box);
        EmitFrequency_lcdNumber->setFrameShadow(QFrame::Raised);
        EmitFrequency_lcdNumber->setDigitCount(6);
        EmitFrequency_lcdNumber->setSegmentStyle(QLCDNumber::Flat);
        EmitFrequency_lcdNumber->setProperty("intValue", QVariant(2000));

        gridLayout_5->addWidget(EmitFrequency_lcdNumber, 2, 3, 1, 1);

        pe_setting_gate_b_pos_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_gate_b_pos_label_1->setObjectName(QString::fromUtf8("pe_setting_gate_b_pos_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_b_pos_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_gate_b_pos_label_1->setSizePolicy(sizePolicy1);
        pe_setting_gate_b_pos_label_1->setFont(font9);

        gridLayout_5->addWidget(pe_setting_gate_b_pos_label_1, 8, 2, 1, 1);

        reflLimitV_lineEdit = new QLineEdit(gridLayoutWidget_5);
        reflLimitV_lineEdit->setObjectName(QString::fromUtf8("reflLimitV_lineEdit"));
        sizePolicy.setHeightForWidth(reflLimitV_lineEdit->sizePolicy().hasHeightForWidth());
        reflLimitV_lineEdit->setSizePolicy(sizePolicy);
        reflLimitV_lineEdit->setFont(font9);

        gridLayout_5->addWidget(reflLimitV_lineEdit, 10, 3, 1, 1);

        pe_setting_gate_b_width_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_gate_b_width_label_1->setObjectName(QString::fromUtf8("pe_setting_gate_b_width_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_b_width_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_gate_b_width_label_1->setSizePolicy(sizePolicy1);
        pe_setting_gate_b_width_label_1->setFont(font9);

        gridLayout_5->addWidget(pe_setting_gate_b_width_label_1, 9, 2, 1, 1);

        EmitFrequency_label = new QLabel(gridLayoutWidget_5);
        EmitFrequency_label->setObjectName(QString::fromUtf8("EmitFrequency_label"));
        sizePolicy1.setHeightForWidth(EmitFrequency_label->sizePolicy().hasHeightForWidth());
        EmitFrequency_label->setSizePolicy(sizePolicy1);
        EmitFrequency_label->setFont(font9);

        gridLayout_5->addWidget(EmitFrequency_label, 2, 2, 1, 1);

        TransmissionGain_checkBox = new QCheckBox(gridLayoutWidget_5);
        TransmissionGain_checkBox->setObjectName(QString::fromUtf8("TransmissionGain_checkBox"));
        sizePolicy1.setHeightForWidth(TransmissionGain_checkBox->sizePolicy().hasHeightForWidth());
        TransmissionGain_checkBox->setSizePolicy(sizePolicy1);
        TransmissionGain_checkBox->setFont(font9);

        gridLayout_5->addWidget(TransmissionGain_checkBox, 11, 0, 1, 1);

        label_2 = new QLabel(gridLayoutWidget_5);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setFont(font9);

        gridLayout_5->addWidget(label_2, 10, 2, 1, 1);

        SamplingFrq_comboBox = new QComboBox(gridLayoutWidget_5);
        SamplingFrq_comboBox->addItem(QString());
        SamplingFrq_comboBox->addItem(QString());
        SamplingFrq_comboBox->addItem(QString());
        SamplingFrq_comboBox->addItem(QString());
        SamplingFrq_comboBox->addItem(QString());
        SamplingFrq_comboBox->addItem(QString());
        SamplingFrq_comboBox->setObjectName(QString::fromUtf8("SamplingFrq_comboBox"));
        sizePolicy.setHeightForWidth(SamplingFrq_comboBox->sizePolicy().hasHeightForWidth());
        SamplingFrq_comboBox->setSizePolicy(sizePolicy);
        SamplingFrq_comboBox->setFont(font9);

        gridLayout_5->addWidget(SamplingFrq_comboBox, 4, 1, 1, 1);

        pe_setting_gate_a_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_gate_a_label_1->setObjectName(QString::fromUtf8("pe_setting_gate_a_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_label_1->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_label_1->setFont(font4);

        gridLayout_5->addWidget(pe_setting_gate_a_label_1, 6, 0, 1, 1);

        pe_setting_delay_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_delay_label_1->setObjectName(QString::fromUtf8("pe_setting_delay_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_delay_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_delay_label_1->setSizePolicy(sizePolicy1);
        pe_setting_delay_label_1->setFont(font9);

        gridLayout_5->addWidget(pe_setting_delay_label_1, 5, 2, 1, 1);

        pe_setting_gate_a_pos_label_1 = new QLabel(gridLayoutWidget_5);
        pe_setting_gate_a_pos_label_1->setObjectName(QString::fromUtf8("pe_setting_gate_a_pos_label_1"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_pos_label_1->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_pos_label_1->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_pos_label_1->setFont(font9);

        gridLayout_5->addWidget(pe_setting_gate_a_pos_label_1, 8, 0, 1, 1);

        PulseWidth_label = new QLabel(gridLayoutWidget_5);
        PulseWidth_label->setObjectName(QString::fromUtf8("PulseWidth_label"));
        sizePolicy1.setHeightForWidth(PulseWidth_label->sizePolicy().hasHeightForWidth());
        PulseWidth_label->setSizePolicy(sizePolicy1);
        PulseWidth_label->setFont(font9);

        gridLayout_5->addWidget(PulseWidth_label, 2, 0, 1, 1);

        Transmission_Sampling_voltageRange_label = new QLabel(gridLayoutWidget_5);
        Transmission_Sampling_voltageRange_label->setObjectName(QString::fromUtf8("Transmission_Sampling_voltageRange_label"));
        sizePolicy1.setHeightForWidth(Transmission_Sampling_voltageRange_label->sizePolicy().hasHeightForWidth());
        Transmission_Sampling_voltageRange_label->setSizePolicy(sizePolicy1);
        Transmission_Sampling_voltageRange_label->setFont(font9);

        gridLayout_5->addWidget(Transmission_Sampling_voltageRange_label, 7, 0, 1, 1);

        Delay_time_input = new QDoubleSpinBox(gridLayoutWidget_5);
        Delay_time_input->setObjectName(QString::fromUtf8("Delay_time_input"));
        Delay_time_input->setEnabled(false);
        sizePolicy.setHeightForWidth(Delay_time_input->sizePolicy().hasHeightForWidth());
        Delay_time_input->setSizePolicy(sizePolicy);
        Delay_time_input->setFont(font9);
        Delay_time_input->setMaximum(200.000000000000000);

        gridLayout_5->addWidget(Delay_time_input, 5, 3, 1, 1);

        EmitVoltage_spinBox = new QSpinBox(gridLayoutWidget_5);
        EmitVoltage_spinBox->setObjectName(QString::fromUtf8("EmitVoltage_spinBox"));
        sizePolicy.setHeightForWidth(EmitVoltage_spinBox->sizePolicy().hasHeightForWidth());
        EmitVoltage_spinBox->setSizePolicy(sizePolicy);
        EmitVoltage_spinBox->setFont(font9);
        EmitVoltage_spinBox->setMinimum(20);
        EmitVoltage_spinBox->setMaximum(400);

        gridLayout_5->addWidget(EmitVoltage_spinBox, 1, 1, 1, 1);

        TransmissionTrace_checkBox = new QCheckBox(gridLayoutWidget_5);
        TransmissionTrace_checkBox->setObjectName(QString::fromUtf8("TransmissionTrace_checkBox"));
        TransmissionTrace_checkBox->setEnabled(false);
        sizePolicy.setHeightForWidth(TransmissionTrace_checkBox->sizePolicy().hasHeightForWidth());
        TransmissionTrace_checkBox->setSizePolicy(sizePolicy);
        TransmissionTrace_checkBox->setFont(font9);
        TransmissionTrace_checkBox->setCheckable(false);

        gridLayout_5->addWidget(TransmissionTrace_checkBox, 6, 1, 1, 1);

        ReflectionTrace_checkBox = new QCheckBox(gridLayoutWidget_5);
        ReflectionTrace_checkBox->setObjectName(QString::fromUtf8("ReflectionTrace_checkBox"));
        ReflectionTrace_checkBox->setEnabled(false);
        sizePolicy.setHeightForWidth(ReflectionTrace_checkBox->sizePolicy().hasHeightForWidth());
        ReflectionTrace_checkBox->setSizePolicy(sizePolicy);
        ReflectionTrace_checkBox->setFont(font9);
        ReflectionTrace_checkBox->setCheckable(false);

        gridLayout_5->addWidget(ReflectionTrace_checkBox, 6, 3, 1, 1);

        SamplingFrq_label = new QLabel(gridLayoutWidget_5);
        SamplingFrq_label->setObjectName(QString::fromUtf8("SamplingFrq_label"));
        sizePolicy1.setHeightForWidth(SamplingFrq_label->sizePolicy().hasHeightForWidth());
        SamplingFrq_label->setSizePolicy(sizePolicy1);
        SamplingFrq_label->setFont(font9);

        gridLayout_5->addWidget(SamplingFrq_label, 4, 0, 1, 1);

        ScanTimer_label = new QLabel(centralWidget);
        ScanTimer_label->setObjectName(QString::fromUtf8("ScanTimer_label"));
        ScanTimer_label->setGeometry(QRect(1230, 40, 191, 16));
        QFont font10;
        font10.setFamily(QString::fromUtf8("Arial"));
        font10.setPointSize(10);
        ScanTimer_label->setFont(font10);
        ReFFZ_label = new QLabel(centralWidget);
        ReFFZ_label->setObjectName(QString::fromUtf8("ReFFZ_label"));
        ReFFZ_label->setGeometry(QRect(260, 640, 121, 21));
        TrFFZ_label = new QLabel(centralWidget);
        TrFFZ_label->setObjectName(QString::fromUtf8("TrFFZ_label"));
        TrFFZ_label->setGeometry(QRect(250, 330, 101, 21));
        ProgramMode_stackedWidget = new QStackedWidget(centralWidget);
        ProgramMode_stackedWidget->setObjectName(QString::fromUtf8("ProgramMode_stackedWidget"));
        ProgramMode_stackedWidget->setGeometry(QRect(880, 70, 861, 871));
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        tabWidget = new QTabWidget(page);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(0, 0, 851, 871));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        MyCustomDraw = new QCustomMyDraw(tab);
        MyCustomDraw->setObjectName(QString::fromUtf8("MyCustomDraw"));
        MyCustomDraw->setGeometry(QRect(0, 0, 840, 841));
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        MyCustomDraw_2 = new QCustomMyDraw(tab_2);
        MyCustomDraw_2->setObjectName(QString::fromUtf8("MyCustomDraw_2"));
        MyCustomDraw_2->setGeometry(QRect(0, 0, 841, 841));
        tabWidget->addTab(tab_2, QString());
        ProgramMode_stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName(QString::fromUtf8("page_2"));
        widget_3 = new QWidget(page_2);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));
        widget_3->setGeometry(QRect(0, 10, 430, 420));
        PLOT_CH1 = new QCustomPlot(widget_3);
        PLOT_CH1->setObjectName(QString::fromUtf8("PLOT_CH1"));
        PLOT_CH1->setGeometry(QRect(10, 30, 411, 251));
        gridLayoutWidget = new QWidget(widget_3);
        gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
        gridLayoutWidget->setGeometry(QRect(10, 350, 151, 31));
        gridLayout = new QGridLayout(gridLayoutWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        label_4 = new QLabel(gridLayoutWidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 0, 3, 1, 1);

        XCH1_spinBox = new QSpinBox(gridLayoutWidget);
        XCH1_spinBox->setObjectName(QString::fromUtf8("XCH1_spinBox"));
        XCH1_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        XCH1_spinBox->setMaximum(4500);

        gridLayout->addWidget(XCH1_spinBox, 0, 1, 1, 2);

        YCH1_spinBox = new QSpinBox(gridLayoutWidget);
        YCH1_spinBox->setObjectName(QString::fromUtf8("YCH1_spinBox"));
        YCH1_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        YCH1_spinBox->setMaximum(3000);

        gridLayout->addWidget(YCH1_spinBox, 0, 4, 1, 2);

        label_3 = new QLabel(gridLayoutWidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 0, 0, 1, 1);

        gridLayoutWidget_2 = new QWidget(widget_3);
        gridLayoutWidget_2->setObjectName(QString::fromUtf8("gridLayoutWidget_2"));
        gridLayoutWidget_2->setGeometry(QRect(160, 350, 268, 31));
        gridLayout_2 = new QGridLayout(gridLayoutWidget_2);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        Cycle_Scan_Interval_label_2 = new QLabel(gridLayoutWidget_2);
        Cycle_Scan_Interval_label_2->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_label_2"));
        Cycle_Scan_Interval_label_2->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_2->addWidget(Cycle_Scan_Interval_label_2, 0, 0, 1, 1);

        TimeInval_CH1_Input = new QSpinBox(gridLayoutWidget_2);
        TimeInval_CH1_Input->setObjectName(QString::fromUtf8("TimeInval_CH1_Input"));
        TimeInval_CH1_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TimeInval_CH1_Input->setMinimum(10);
        TimeInval_CH1_Input->setMaximum(3600);
        TimeInval_CH1_Input->setValue(120);

        gridLayout_2->addWidget(TimeInval_CH1_Input, 0, 1, 1, 1);

        Cycle_Scan_Interval_Times_label_2 = new QLabel(gridLayoutWidget_2);
        Cycle_Scan_Interval_Times_label_2->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Times_label_2"));
        Cycle_Scan_Interval_Times_label_2->setLayoutDirection(Qt::LeftToRight);
        Cycle_Scan_Interval_Times_label_2->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_2->addWidget(Cycle_Scan_Interval_Times_label_2, 0, 2, 1, 1);

        RepeatNum_CH1_Input = new QSpinBox(gridLayoutWidget_2);
        RepeatNum_CH1_Input->setObjectName(QString::fromUtf8("RepeatNum_CH1_Input"));
        RepeatNum_CH1_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        RepeatNum_CH1_Input->setMinimum(-1);
        RepeatNum_CH1_Input->setMaximum(10000);
        RepeatNum_CH1_Input->setValue(-1);

        gridLayout_2->addWidget(RepeatNum_CH1_Input, 0, 3, 1, 1);

        Stop_CH1_Button = new QPushButton(widget_3);
        Stop_CH1_Button->setObjectName(QString::fromUtf8("Stop_CH1_Button"));
        Stop_CH1_Button->setGeometry(QRect(80, 390, 61, 24));
        Stop_CH1_Button->setFont(font4);
        Start_CH1_Button = new QPushButton(widget_3);
        Start_CH1_Button->setObjectName(QString::fromUtf8("Start_CH1_Button"));
        Start_CH1_Button->setGeometry(QRect(12, 390, 61, 24));
        Start_CH1_Button->setFont(font4);
        Start_CH1_Button->setIconSize(QSize(16, 16));
        label_5 = new QLabel(widget_3);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(10, 10, 54, 12));
        label_5->setFont(font4);
        Savepath_CH1_lineEdit = new QLineEdit(widget_3);
        Savepath_CH1_lineEdit->setObjectName(QString::fromUtf8("Savepath_CH1_lineEdit"));
        Savepath_CH1_lineEdit->setGeometry(QRect(10, 290, 351, 20));
        Savepath_CH1_lineEdit->setReadOnly(true);
        Savepath_CH1_Button = new QPushButton(widget_3);
        Savepath_CH1_Button->setObjectName(QString::fromUtf8("Savepath_CH1_Button"));
        Savepath_CH1_Button->setGeometry(QRect(370, 290, 51, 23));
        layoutWidget = new QWidget(widget_3);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 320, 243, 23));
        horizontalLayout_3 = new QHBoxLayout(layoutWidget);
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        pe_setting_gate_a_pos_label_2 = new QLabel(layoutWidget);
        pe_setting_gate_a_pos_label_2->setObjectName(QString::fromUtf8("pe_setting_gate_a_pos_label_2"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_pos_label_2->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_pos_label_2->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_pos_label_2->setFont(font9);

        horizontalLayout_3->addWidget(pe_setting_gate_a_pos_label_2);

        TrStratCH1_input = new QDoubleSpinBox(layoutWidget);
        TrStratCH1_input->setObjectName(QString::fromUtf8("TrStratCH1_input"));
        sizePolicy.setHeightForWidth(TrStratCH1_input->sizePolicy().hasHeightForWidth());
        TrStratCH1_input->setSizePolicy(sizePolicy);
        TrStratCH1_input->setFont(font9);
        TrStratCH1_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrStratCH1_input->setMaximum(500.000000000000000);

        horizontalLayout_3->addWidget(TrStratCH1_input);

        pe_setting_gate_a_width_label_2 = new QLabel(layoutWidget);
        pe_setting_gate_a_width_label_2->setObjectName(QString::fromUtf8("pe_setting_gate_a_width_label_2"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_width_label_2->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_width_label_2->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_width_label_2->setFont(font9);

        horizontalLayout_3->addWidget(pe_setting_gate_a_width_label_2);

        TrEndCH1_input = new QDoubleSpinBox(layoutWidget);
        TrEndCH1_input->setObjectName(QString::fromUtf8("TrEndCH1_input"));
        sizePolicy.setHeightForWidth(TrEndCH1_input->sizePolicy().hasHeightForWidth());
        TrEndCH1_input->setSizePolicy(sizePolicy);
        TrEndCH1_input->setFont(font9);
        TrEndCH1_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrEndCH1_input->setMaximum(500.000000000000000);

        horizontalLayout_3->addWidget(TrEndCH1_input);

        Record_CH1_label = new QLabel(widget_3);
        Record_CH1_label->setObjectName(QString::fromUtf8("Record_CH1_label"));
        Record_CH1_label->setGeometry(QRect(330, 320, 94, 24));
        widget_4 = new QWidget(page_2);
        widget_4->setObjectName(QString::fromUtf8("widget_4"));
        widget_4->setGeometry(QRect(430, 10, 430, 420));
        PLOT_CH2 = new QCustomPlot(widget_4);
        PLOT_CH2->setObjectName(QString::fromUtf8("PLOT_CH2"));
        PLOT_CH2->setGeometry(QRect(10, 30, 411, 251));
        gridLayoutWidget_6 = new QWidget(widget_4);
        gridLayoutWidget_6->setObjectName(QString::fromUtf8("gridLayoutWidget_6"));
        gridLayoutWidget_6->setGeometry(QRect(10, 350, 151, 31));
        gridLayout_6 = new QGridLayout(gridLayoutWidget_6);
        gridLayout_6->setSpacing(6);
        gridLayout_6->setContentsMargins(11, 11, 11, 11);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        gridLayout_6->setContentsMargins(0, 0, 0, 0);
        label_9 = new QLabel(gridLayoutWidget_6);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout_6->addWidget(label_9, 0, 3, 1, 1);

        XCH2_spinBox = new QSpinBox(gridLayoutWidget_6);
        XCH2_spinBox->setObjectName(QString::fromUtf8("XCH2_spinBox"));
        XCH2_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        XCH2_spinBox->setMaximum(4500);

        gridLayout_6->addWidget(XCH2_spinBox, 0, 1, 1, 2);

        YCH2_spinBox = new QSpinBox(gridLayoutWidget_6);
        YCH2_spinBox->setObjectName(QString::fromUtf8("YCH2_spinBox"));
        YCH2_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        YCH2_spinBox->setMaximum(3000);

        gridLayout_6->addWidget(YCH2_spinBox, 0, 4, 1, 2);

        label_10 = new QLabel(gridLayoutWidget_6);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        gridLayout_6->addWidget(label_10, 0, 0, 1, 1);

        gridLayoutWidget_7 = new QWidget(widget_4);
        gridLayoutWidget_7->setObjectName(QString::fromUtf8("gridLayoutWidget_7"));
        gridLayoutWidget_7->setGeometry(QRect(160, 350, 268, 31));
        gridLayout_7 = new QGridLayout(gridLayoutWidget_7);
        gridLayout_7->setSpacing(6);
        gridLayout_7->setContentsMargins(11, 11, 11, 11);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        gridLayout_7->setContentsMargins(0, 0, 0, 0);
        Cycle_Scan_Interval_label_4 = new QLabel(gridLayoutWidget_7);
        Cycle_Scan_Interval_label_4->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_label_4"));
        Cycle_Scan_Interval_label_4->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_7->addWidget(Cycle_Scan_Interval_label_4, 0, 0, 1, 1);

        TimeInval_CH2_Input = new QSpinBox(gridLayoutWidget_7);
        TimeInval_CH2_Input->setObjectName(QString::fromUtf8("TimeInval_CH2_Input"));
        TimeInval_CH2_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TimeInval_CH2_Input->setMinimum(10);
        TimeInval_CH2_Input->setMaximum(3600);
        TimeInval_CH2_Input->setValue(120);

        gridLayout_7->addWidget(TimeInval_CH2_Input, 0, 1, 1, 1);

        Cycle_Scan_Interval_Times_label_4 = new QLabel(gridLayoutWidget_7);
        Cycle_Scan_Interval_Times_label_4->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Times_label_4"));
        Cycle_Scan_Interval_Times_label_4->setLayoutDirection(Qt::LeftToRight);
        Cycle_Scan_Interval_Times_label_4->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_7->addWidget(Cycle_Scan_Interval_Times_label_4, 0, 2, 1, 1);

        RepeatNum_CH2_Input = new QSpinBox(gridLayoutWidget_7);
        RepeatNum_CH2_Input->setObjectName(QString::fromUtf8("RepeatNum_CH2_Input"));
        RepeatNum_CH2_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        RepeatNum_CH2_Input->setMinimum(-1);
        RepeatNum_CH2_Input->setMaximum(10000);
        RepeatNum_CH2_Input->setValue(-1);

        gridLayout_7->addWidget(RepeatNum_CH2_Input, 0, 3, 1, 1);

        Stop_CH2_Button = new QPushButton(widget_4);
        Stop_CH2_Button->setObjectName(QString::fromUtf8("Stop_CH2_Button"));
        Stop_CH2_Button->setGeometry(QRect(80, 390, 61, 24));
        Stop_CH2_Button->setFont(font4);
        Start_CH2_Button = new QPushButton(widget_4);
        Start_CH2_Button->setObjectName(QString::fromUtf8("Start_CH2_Button"));
        Start_CH2_Button->setGeometry(QRect(12, 390, 61, 24));
        Start_CH2_Button->setFont(font4);
        Start_CH2_Button->setIconSize(QSize(16, 16));
        label_11 = new QLabel(widget_4);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(10, 10, 54, 12));
        label_11->setFont(font4);
        Savepath_CH2_lineEdit = new QLineEdit(widget_4);
        Savepath_CH2_lineEdit->setObjectName(QString::fromUtf8("Savepath_CH2_lineEdit"));
        Savepath_CH2_lineEdit->setGeometry(QRect(10, 290, 351, 20));
        Savepath_CH2_lineEdit->setReadOnly(true);
        Savepath_CH2_Button = new QPushButton(widget_4);
        Savepath_CH2_Button->setObjectName(QString::fromUtf8("Savepath_CH2_Button"));
        Savepath_CH2_Button->setGeometry(QRect(370, 290, 51, 23));
        layoutWidget1 = new QWidget(widget_4);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(10, 320, 243, 23));
        horizontalLayout_4 = new QHBoxLayout(layoutWidget1);
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        pe_setting_gate_a_pos_label_4 = new QLabel(layoutWidget1);
        pe_setting_gate_a_pos_label_4->setObjectName(QString::fromUtf8("pe_setting_gate_a_pos_label_4"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_pos_label_4->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_pos_label_4->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_pos_label_4->setFont(font9);

        horizontalLayout_4->addWidget(pe_setting_gate_a_pos_label_4);

        TrStratCH2_input = new QDoubleSpinBox(layoutWidget1);
        TrStratCH2_input->setObjectName(QString::fromUtf8("TrStratCH2_input"));
        sizePolicy.setHeightForWidth(TrStratCH2_input->sizePolicy().hasHeightForWidth());
        TrStratCH2_input->setSizePolicy(sizePolicy);
        TrStratCH2_input->setFont(font9);
        TrStratCH2_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrStratCH2_input->setMaximum(500.000000000000000);

        horizontalLayout_4->addWidget(TrStratCH2_input);

        pe_setting_gate_a_width_label_4 = new QLabel(layoutWidget1);
        pe_setting_gate_a_width_label_4->setObjectName(QString::fromUtf8("pe_setting_gate_a_width_label_4"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_width_label_4->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_width_label_4->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_width_label_4->setFont(font9);

        horizontalLayout_4->addWidget(pe_setting_gate_a_width_label_4);

        TrEndCH2_input = new QDoubleSpinBox(layoutWidget1);
        TrEndCH2_input->setObjectName(QString::fromUtf8("TrEndCH2_input"));
        sizePolicy.setHeightForWidth(TrEndCH2_input->sizePolicy().hasHeightForWidth());
        TrEndCH2_input->setSizePolicy(sizePolicy);
        TrEndCH2_input->setFont(font9);
        TrEndCH2_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrEndCH2_input->setMaximum(500.000000000000000);

        horizontalLayout_4->addWidget(TrEndCH2_input);

        Record_CH2_label = new QLabel(widget_4);
        Record_CH2_label->setObjectName(QString::fromUtf8("Record_CH2_label"));
        Record_CH2_label->setGeometry(QRect(330, 320, 94, 24));
        widget_6 = new QWidget(page_2);
        widget_6->setObjectName(QString::fromUtf8("widget_6"));
        widget_6->setGeometry(QRect(430, 440, 430, 420));
        PLOT_CH4 = new QCustomPlot(widget_6);
        PLOT_CH4->setObjectName(QString::fromUtf8("PLOT_CH4"));
        PLOT_CH4->setGeometry(QRect(10, 30, 411, 251));
        gridLayoutWidget_11 = new QWidget(widget_6);
        gridLayoutWidget_11->setObjectName(QString::fromUtf8("gridLayoutWidget_11"));
        gridLayoutWidget_11->setGeometry(QRect(10, 350, 151, 31));
        gridLayout_11 = new QGridLayout(gridLayoutWidget_11);
        gridLayout_11->setSpacing(6);
        gridLayout_11->setContentsMargins(11, 11, 11, 11);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        gridLayout_11->setContentsMargins(0, 0, 0, 0);
        label_15 = new QLabel(gridLayoutWidget_11);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        gridLayout_11->addWidget(label_15, 0, 3, 1, 1);

        XCH4_spinBox = new QSpinBox(gridLayoutWidget_11);
        XCH4_spinBox->setObjectName(QString::fromUtf8("XCH4_spinBox"));
        XCH4_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        XCH4_spinBox->setMaximum(4500);

        gridLayout_11->addWidget(XCH4_spinBox, 0, 1, 1, 2);

        YCH4_spinBox = new QSpinBox(gridLayoutWidget_11);
        YCH4_spinBox->setObjectName(QString::fromUtf8("YCH4_spinBox"));
        YCH4_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        YCH4_spinBox->setMaximum(3000);

        gridLayout_11->addWidget(YCH4_spinBox, 0, 4, 1, 2);

        label_16 = new QLabel(gridLayoutWidget_11);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        gridLayout_11->addWidget(label_16, 0, 0, 1, 1);

        gridLayoutWidget_12 = new QWidget(widget_6);
        gridLayoutWidget_12->setObjectName(QString::fromUtf8("gridLayoutWidget_12"));
        gridLayoutWidget_12->setGeometry(QRect(160, 350, 268, 31));
        gridLayout_12 = new QGridLayout(gridLayoutWidget_12);
        gridLayout_12->setSpacing(6);
        gridLayout_12->setContentsMargins(11, 11, 11, 11);
        gridLayout_12->setObjectName(QString::fromUtf8("gridLayout_12"));
        gridLayout_12->setContentsMargins(0, 0, 0, 0);
        Cycle_Scan_Interval_label_6 = new QLabel(gridLayoutWidget_12);
        Cycle_Scan_Interval_label_6->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_label_6"));
        Cycle_Scan_Interval_label_6->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_12->addWidget(Cycle_Scan_Interval_label_6, 0, 0, 1, 1);

        TimeInval_CH4_Input = new QSpinBox(gridLayoutWidget_12);
        TimeInval_CH4_Input->setObjectName(QString::fromUtf8("TimeInval_CH4_Input"));
        TimeInval_CH4_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TimeInval_CH4_Input->setMinimum(10);
        TimeInval_CH4_Input->setMaximum(3600);
        TimeInval_CH4_Input->setValue(120);

        gridLayout_12->addWidget(TimeInval_CH4_Input, 0, 1, 1, 1);

        Cycle_Scan_Interval_Times_label_6 = new QLabel(gridLayoutWidget_12);
        Cycle_Scan_Interval_Times_label_6->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Times_label_6"));
        Cycle_Scan_Interval_Times_label_6->setLayoutDirection(Qt::LeftToRight);
        Cycle_Scan_Interval_Times_label_6->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_12->addWidget(Cycle_Scan_Interval_Times_label_6, 0, 2, 1, 1);

        RepeatNum_CH4_Input = new QSpinBox(gridLayoutWidget_12);
        RepeatNum_CH4_Input->setObjectName(QString::fromUtf8("RepeatNum_CH4_Input"));
        RepeatNum_CH4_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        RepeatNum_CH4_Input->setMinimum(-1);
        RepeatNum_CH4_Input->setMaximum(10000);
        RepeatNum_CH4_Input->setValue(-1);

        gridLayout_12->addWidget(RepeatNum_CH4_Input, 0, 3, 1, 1);

        Stop_CH4_Button = new QPushButton(widget_6);
        Stop_CH4_Button->setObjectName(QString::fromUtf8("Stop_CH4_Button"));
        Stop_CH4_Button->setGeometry(QRect(80, 390, 61, 24));
        Stop_CH4_Button->setFont(font4);
        Start_CH4_Button = new QPushButton(widget_6);
        Start_CH4_Button->setObjectName(QString::fromUtf8("Start_CH4_Button"));
        Start_CH4_Button->setGeometry(QRect(12, 390, 61, 24));
        Start_CH4_Button->setFont(font4);
        Start_CH4_Button->setIconSize(QSize(16, 16));
        label_17 = new QLabel(widget_6);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setGeometry(QRect(10, 10, 54, 12));
        label_17->setFont(font4);
        Savepath_CH4_lineEdit = new QLineEdit(widget_6);
        Savepath_CH4_lineEdit->setObjectName(QString::fromUtf8("Savepath_CH4_lineEdit"));
        Savepath_CH4_lineEdit->setGeometry(QRect(10, 290, 351, 20));
        Savepath_CH4_lineEdit->setReadOnly(true);
        Savepath_CH4_Button = new QPushButton(widget_6);
        Savepath_CH4_Button->setObjectName(QString::fromUtf8("Savepath_CH4_Button"));
        Savepath_CH4_Button->setGeometry(QRect(370, 290, 51, 23));
        layoutWidget_3 = new QWidget(widget_6);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(10, 320, 243, 23));
        horizontalLayout_6 = new QHBoxLayout(layoutWidget_3);
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        pe_setting_gate_a_pos_label_6 = new QLabel(layoutWidget_3);
        pe_setting_gate_a_pos_label_6->setObjectName(QString::fromUtf8("pe_setting_gate_a_pos_label_6"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_pos_label_6->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_pos_label_6->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_pos_label_6->setFont(font9);

        horizontalLayout_6->addWidget(pe_setting_gate_a_pos_label_6);

        TrStratCH4_input = new QDoubleSpinBox(layoutWidget_3);
        TrStratCH4_input->setObjectName(QString::fromUtf8("TrStratCH4_input"));
        sizePolicy.setHeightForWidth(TrStratCH4_input->sizePolicy().hasHeightForWidth());
        TrStratCH4_input->setSizePolicy(sizePolicy);
        TrStratCH4_input->setFont(font9);
        TrStratCH4_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrStratCH4_input->setMaximum(500.000000000000000);

        horizontalLayout_6->addWidget(TrStratCH4_input);

        pe_setting_gate_a_width_label_6 = new QLabel(layoutWidget_3);
        pe_setting_gate_a_width_label_6->setObjectName(QString::fromUtf8("pe_setting_gate_a_width_label_6"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_width_label_6->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_width_label_6->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_width_label_6->setFont(font9);

        horizontalLayout_6->addWidget(pe_setting_gate_a_width_label_6);

        TrEndCH4_input = new QDoubleSpinBox(layoutWidget_3);
        TrEndCH4_input->setObjectName(QString::fromUtf8("TrEndCH4_input"));
        sizePolicy.setHeightForWidth(TrEndCH4_input->sizePolicy().hasHeightForWidth());
        TrEndCH4_input->setSizePolicy(sizePolicy);
        TrEndCH4_input->setFont(font9);
        TrEndCH4_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrEndCH4_input->setMaximum(500.000000000000000);

        horizontalLayout_6->addWidget(TrEndCH4_input);

        Record_CH4_label = new QLabel(widget_6);
        Record_CH4_label->setObjectName(QString::fromUtf8("Record_CH4_label"));
        Record_CH4_label->setGeometry(QRect(330, 320, 94, 24));
        widget_5 = new QWidget(page_2);
        widget_5->setObjectName(QString::fromUtf8("widget_5"));
        widget_5->setGeometry(QRect(0, 440, 430, 420));
        PLOT_CH3 = new QCustomPlot(widget_5);
        PLOT_CH3->setObjectName(QString::fromUtf8("PLOT_CH3"));
        PLOT_CH3->setGeometry(QRect(10, 30, 411, 251));
        gridLayoutWidget_8 = new QWidget(widget_5);
        gridLayoutWidget_8->setObjectName(QString::fromUtf8("gridLayoutWidget_8"));
        gridLayoutWidget_8->setGeometry(QRect(10, 350, 151, 31));
        gridLayout_8 = new QGridLayout(gridLayoutWidget_8);
        gridLayout_8->setSpacing(6);
        gridLayout_8->setContentsMargins(11, 11, 11, 11);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        gridLayout_8->setContentsMargins(0, 0, 0, 0);
        label_12 = new QLabel(gridLayoutWidget_8);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout_8->addWidget(label_12, 0, 3, 1, 1);

        XCH3_spinBox = new QSpinBox(gridLayoutWidget_8);
        XCH3_spinBox->setObjectName(QString::fromUtf8("XCH3_spinBox"));
        XCH3_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        XCH3_spinBox->setMaximum(4500);

        gridLayout_8->addWidget(XCH3_spinBox, 0, 1, 1, 2);

        YCH3_spinBox = new QSpinBox(gridLayoutWidget_8);
        YCH3_spinBox->setObjectName(QString::fromUtf8("YCH3_spinBox"));
        YCH3_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        YCH3_spinBox->setMaximum(3000);

        gridLayout_8->addWidget(YCH3_spinBox, 0, 4, 1, 2);

        label_13 = new QLabel(gridLayoutWidget_8);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        gridLayout_8->addWidget(label_13, 0, 0, 1, 1);

        gridLayoutWidget_10 = new QWidget(widget_5);
        gridLayoutWidget_10->setObjectName(QString::fromUtf8("gridLayoutWidget_10"));
        gridLayoutWidget_10->setGeometry(QRect(160, 350, 268, 31));
        gridLayout_10 = new QGridLayout(gridLayoutWidget_10);
        gridLayout_10->setSpacing(6);
        gridLayout_10->setContentsMargins(11, 11, 11, 11);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        gridLayout_10->setContentsMargins(0, 0, 0, 0);
        Cycle_Scan_Interval_label_5 = new QLabel(gridLayoutWidget_10);
        Cycle_Scan_Interval_label_5->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_label_5"));
        Cycle_Scan_Interval_label_5->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_10->addWidget(Cycle_Scan_Interval_label_5, 0, 0, 1, 1);

        TimeInval_CH3_Input = new QSpinBox(gridLayoutWidget_10);
        TimeInval_CH3_Input->setObjectName(QString::fromUtf8("TimeInval_CH3_Input"));
        TimeInval_CH3_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TimeInval_CH3_Input->setMinimum(10);
        TimeInval_CH3_Input->setMaximum(3600);
        TimeInval_CH3_Input->setValue(120);

        gridLayout_10->addWidget(TimeInval_CH3_Input, 0, 1, 1, 1);

        Cycle_Scan_Interval_Times_label_5 = new QLabel(gridLayoutWidget_10);
        Cycle_Scan_Interval_Times_label_5->setObjectName(QString::fromUtf8("Cycle_Scan_Interval_Times_label_5"));
        Cycle_Scan_Interval_Times_label_5->setLayoutDirection(Qt::LeftToRight);
        Cycle_Scan_Interval_Times_label_5->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_10->addWidget(Cycle_Scan_Interval_Times_label_5, 0, 2, 1, 1);

        RepeatNum_CH3_Input = new QSpinBox(gridLayoutWidget_10);
        RepeatNum_CH3_Input->setObjectName(QString::fromUtf8("RepeatNum_CH3_Input"));
        RepeatNum_CH3_Input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        RepeatNum_CH3_Input->setMinimum(-1);
        RepeatNum_CH3_Input->setMaximum(10000);
        RepeatNum_CH3_Input->setValue(-1);

        gridLayout_10->addWidget(RepeatNum_CH3_Input, 0, 3, 1, 1);

        Stop_CH3_Button = new QPushButton(widget_5);
        Stop_CH3_Button->setObjectName(QString::fromUtf8("Stop_CH3_Button"));
        Stop_CH3_Button->setGeometry(QRect(80, 390, 61, 24));
        Stop_CH3_Button->setFont(font4);
        Start_CH3_Button = new QPushButton(widget_5);
        Start_CH3_Button->setObjectName(QString::fromUtf8("Start_CH3_Button"));
        Start_CH3_Button->setGeometry(QRect(12, 390, 61, 24));
        Start_CH3_Button->setFont(font4);
        Start_CH3_Button->setIconSize(QSize(16, 16));
        label_14 = new QLabel(widget_5);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(10, 10, 54, 12));
        label_14->setFont(font4);
        Savepath_CH3_lineEdit = new QLineEdit(widget_5);
        Savepath_CH3_lineEdit->setObjectName(QString::fromUtf8("Savepath_CH3_lineEdit"));
        Savepath_CH3_lineEdit->setGeometry(QRect(10, 290, 351, 20));
        Savepath_CH3_lineEdit->setReadOnly(true);
        Savepath_CH3_Button = new QPushButton(widget_5);
        Savepath_CH3_Button->setObjectName(QString::fromUtf8("Savepath_CH3_Button"));
        Savepath_CH3_Button->setGeometry(QRect(370, 290, 51, 23));
        layoutWidget_2 = new QWidget(widget_5);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(10, 320, 243, 23));
        horizontalLayout_5 = new QHBoxLayout(layoutWidget_2);
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        pe_setting_gate_a_pos_label_5 = new QLabel(layoutWidget_2);
        pe_setting_gate_a_pos_label_5->setObjectName(QString::fromUtf8("pe_setting_gate_a_pos_label_5"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_pos_label_5->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_pos_label_5->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_pos_label_5->setFont(font9);

        horizontalLayout_5->addWidget(pe_setting_gate_a_pos_label_5);

        TrStratCH3_input = new QDoubleSpinBox(layoutWidget_2);
        TrStratCH3_input->setObjectName(QString::fromUtf8("TrStratCH3_input"));
        sizePolicy.setHeightForWidth(TrStratCH3_input->sizePolicy().hasHeightForWidth());
        TrStratCH3_input->setSizePolicy(sizePolicy);
        TrStratCH3_input->setFont(font9);
        TrStratCH3_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrStratCH3_input->setMaximum(500.000000000000000);

        horizontalLayout_5->addWidget(TrStratCH3_input);

        pe_setting_gate_a_width_label_5 = new QLabel(layoutWidget_2);
        pe_setting_gate_a_width_label_5->setObjectName(QString::fromUtf8("pe_setting_gate_a_width_label_5"));
        sizePolicy1.setHeightForWidth(pe_setting_gate_a_width_label_5->sizePolicy().hasHeightForWidth());
        pe_setting_gate_a_width_label_5->setSizePolicy(sizePolicy1);
        pe_setting_gate_a_width_label_5->setFont(font9);

        horizontalLayout_5->addWidget(pe_setting_gate_a_width_label_5);

        TrEndCH3_input = new QDoubleSpinBox(layoutWidget_2);
        TrEndCH3_input->setObjectName(QString::fromUtf8("TrEndCH3_input"));
        sizePolicy.setHeightForWidth(TrEndCH3_input->sizePolicy().hasHeightForWidth());
        TrEndCH3_input->setSizePolicy(sizePolicy);
        TrEndCH3_input->setFont(font9);
        TrEndCH3_input->setButtonSymbols(QAbstractSpinBox::NoButtons);
        TrEndCH3_input->setMaximum(500.000000000000000);

        horizontalLayout_5->addWidget(TrEndCH3_input);

        Record_CH3_label = new QLabel(widget_5);
        Record_CH3_label->setObjectName(QString::fromUtf8("Record_CH3_label"));
        Record_CH3_label->setGeometry(QRect(330, 320, 94, 24));
        ProgramMode_stackedWidget->addWidget(page_2);
        FunctionMode_comboBox = new QComboBox(centralWidget);
        FunctionMode_comboBox->addItem(QString());
        FunctionMode_comboBox->addItem(QString());
        FunctionMode_comboBox->addItem(QString());
        FunctionMode_comboBox->addItem(QString());
        FunctionMode_comboBox->setObjectName(QString::fromUtf8("FunctionMode_comboBox"));
        FunctionMode_comboBox->setGeometry(QRect(1450, 10, 102, 22));
        ISEE_SLSCANClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(ISEE_SLSCANClass);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1745, 23));
        menuInfo = new QMenu(menuBar);
        menuInfo->setObjectName(QString::fromUtf8("menuInfo"));
        ISEE_SLSCANClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(ISEE_SLSCANClass);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        ISEE_SLSCANClass->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(ISEE_SLSCANClass);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        ISEE_SLSCANClass->setStatusBar(statusBar);

        menuBar->addAction(menuInfo->menuAction());

        retranslateUi(ISEE_SLSCANClass);

        Transmission_Sampling_voltageRange_comboBox->setCurrentIndex(6);
        Reflection_Sampling_voltageRange_comboBox->setCurrentIndex(6);
        SamplingFrq_comboBox->setCurrentIndex(1);
        ProgramMode_stackedWidget->setCurrentIndex(0);
        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ISEE_SLSCANClass);
    } // setupUi

    void retranslateUi(QMainWindow *ISEE_SLSCANClass)
    {
        ISEE_SLSCANClass->setWindowTitle(QCoreApplication::translate("ISEE_SLSCANClass", "ISEE_SLSCAN", nullptr));
        X_Scan_Precision_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "XScanStep(mm)", nullptr));
        Y_Scan_Range_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "YScanRange(mm)", nullptr));
        X_Scan_Range_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "XScanRange(mm)", nullptr));
        Y_move_distance_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "YDistance(mm)", nullptr));
        X_move_distance_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "XDistance(mm)", nullptr));
        Y_Minus_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y-", nullptr));
        Module_Connect_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Connect Movement Module", nullptr));
        Y_Scan_Precision_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "YScanStep(mm)", nullptr));
        Start_Scan_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start Scan", nullptr));
        Y_Plush_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y+", nullptr));
        Module_Init_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Movement Module Initialize", nullptr));
        CurrentCycleNum_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Cycle #:", nullptr));
        Force_Stop_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Stop", nullptr));
        Module_Connect_Status_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Movement Module Status", nullptr));
        X_Plush_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X+", nullptr));
        Back_origin_point_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Back To Origin", nullptr));
        Y_move_speed_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "YSpeed(mm/s)", nullptr));
        Set_zero_point_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Set Zero Point", nullptr));
        Back_zero_point_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Back To Zero", nullptr));
        Cycle_Scan_Interval_Times_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "CycleNumber:", nullptr));
        Cycle_Scan_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Cycle Scan", nullptr));
        X_Minus_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X-", nullptr));
        Cycle_Scan_Interval_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "CycleInterval(s):", nullptr));
        X_move_speed_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "XSpeed(mm/s)", nullptr));
        ProgramMode_comboBox->setItemText(0, QCoreApplication::translate("ISEE_SLSCANClass", "ScanMode", nullptr));
        ProgramMode_comboBox->setItemText(1, QCoreApplication::translate("ISEE_SLSCANClass", "FixMode", nullptr));

        Y_0_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y:", nullptr));
        X_0_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X:", nullptr));
        ATS_connect_button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Connect Utrasonic Module", nullptr));
        ATS_connect_status_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Utrasonic Module Status", nullptr));
        Save_Image_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "SaveImageAs", nullptr));
        TransmissionWave_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Transmission Wave", nullptr));
        ReflectionWave_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Reflection Wave", nullptr));
        SavePos_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "E:/DefaultScandata", nullptr));
        SavePos_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Change Path", nullptr));
        Save_Image_Button_2->setText(QCoreApplication::translate("ISEE_SLSCANClass", "save", nullptr));
        Save_Image_Button_3->setText(QCoreApplication::translate("ISEE_SLSCANClass", "save", nullptr));
        FileName_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "DefaultName", nullptr));
        SavePicOnly_checkBox->setText(QCoreApplication::translate("ISEE_SLSCANClass", "SavePicOnly", nullptr));
        EmitVoltage_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "EmitVoltage(V):", nullptr));
        ReflectionGain_checkBox->setText(QCoreApplication::translate("ISEE_SLSCANClass", "ReGain", nullptr));
        pe_setting_gate_a_width_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "End(us):", nullptr));
        pe_setting_average_rate_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "AverageRate\357\274\232", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(0, QCoreApplication::translate("ISEE_SLSCANClass", "40 mV", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(1, QCoreApplication::translate("ISEE_SLSCANClass", "100 mV", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(2, QCoreApplication::translate("ISEE_SLSCANClass", "200 mV", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(3, QCoreApplication::translate("ISEE_SLSCANClass", "400 mV", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(4, QCoreApplication::translate("ISEE_SLSCANClass", "1 V", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(5, QCoreApplication::translate("ISEE_SLSCANClass", "2 V", nullptr));
        Transmission_Sampling_voltageRange_comboBox->setItemText(6, QCoreApplication::translate("ISEE_SLSCANClass", "4 V", nullptr));

        Reflection_Sampling_voltageRange_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "SamplingVoltageRange:", nullptr));
        tranLimitV_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "1000", nullptr));
        pe_setting_gate_b_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Reflection", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(0, QCoreApplication::translate("ISEE_SLSCANClass", "40 mV", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(1, QCoreApplication::translate("ISEE_SLSCANClass", "100 mV", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(2, QCoreApplication::translate("ISEE_SLSCANClass", "200 mV", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(3, QCoreApplication::translate("ISEE_SLSCANClass", "400 mV", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(4, QCoreApplication::translate("ISEE_SLSCANClass", "1 V", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(5, QCoreApplication::translate("ISEE_SLSCANClass", "2 V", nullptr));
        Reflection_Sampling_voltageRange_comboBox->setItemText(6, QCoreApplication::translate("ISEE_SLSCANClass", "4 V", nullptr));

        label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "LimitVoltage(mV)", nullptr));
        RepeatPeriod_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "RepeatPeriod\357\274\210ms\357\274\211:", nullptr));
        pe_setting_gate_b_pos_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start(us):", nullptr));
        reflLimitV_lineEdit->setInputMask(QString());
        reflLimitV_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "1000", nullptr));
        pe_setting_gate_b_width_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "End(us):", nullptr));
        EmitFrequency_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "EmitFrequency(KHz)", nullptr));
        TransmissionGain_checkBox->setText(QCoreApplication::translate("ISEE_SLSCANClass", "TrGain", nullptr));
        label_2->setText(QCoreApplication::translate("ISEE_SLSCANClass", "LimitVoltage\357\274\210mV\357\274\211", nullptr));
        SamplingFrq_comboBox->setItemText(0, QCoreApplication::translate("ISEE_SLSCANClass", "500 MHz", nullptr));
        SamplingFrq_comboBox->setItemText(1, QCoreApplication::translate("ISEE_SLSCANClass", "250 MHz", nullptr));
        SamplingFrq_comboBox->setItemText(2, QCoreApplication::translate("ISEE_SLSCANClass", "100 MHz", nullptr));
        SamplingFrq_comboBox->setItemText(3, QCoreApplication::translate("ISEE_SLSCANClass", "50 MHz", nullptr));
        SamplingFrq_comboBox->setItemText(4, QCoreApplication::translate("ISEE_SLSCANClass", "20 MHz", nullptr));
        SamplingFrq_comboBox->setItemText(5, QCoreApplication::translate("ISEE_SLSCANClass", "10 MHz", nullptr));

        pe_setting_gate_a_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Transmission", nullptr));
        pe_setting_delay_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Delay(us):", nullptr));
        pe_setting_gate_a_pos_label_1->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start(us):", nullptr));
        PulseWidth_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "PulseWidth(ns):", nullptr));
        Transmission_Sampling_voltageRange_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "SamplingVoltageRange:", nullptr));
        TransmissionTrace_checkBox->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Trace ", nullptr));
        ReflectionTrace_checkBox->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Trace ", nullptr));
        SamplingFrq_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "SamplingFrequency", nullptr));
        ScanTimer_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Scan Time: XXX seconds", nullptr));
        ReFFZ_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "PPV:", nullptr));
        TrFFZ_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "PPV:", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("ISEE_SLSCANClass", "Transmission", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("ISEE_SLSCANClass", "ReflectionWave", nullptr));
        label_4->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y:", nullptr));
        label_3->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X:", nullptr));
        Cycle_Scan_Interval_label_2->setText(QCoreApplication::translate("ISEE_SLSCANClass", "TimeInval(s):", nullptr));
        Cycle_Scan_Interval_Times_label_2->setText(QCoreApplication::translate("ISEE_SLSCANClass", "RepeatNum:", nullptr));
        Stop_CH1_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Stop", nullptr));
        Start_CH1_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start", nullptr));
        label_5->setText(QCoreApplication::translate("ISEE_SLSCANClass", "CH1", nullptr));
        Savepath_CH1_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "E:/DefaultScandata/FIXDATA_CH1.ICEE", nullptr));
        Savepath_CH1_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Path", nullptr));
        pe_setting_gate_a_pos_label_2->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start(us):", nullptr));
        pe_setting_gate_a_width_label_2->setText(QCoreApplication::translate("ISEE_SLSCANClass", "End(us):", nullptr));
        Record_CH1_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Record #:", nullptr));
        label_9->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y:", nullptr));
        label_10->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X:", nullptr));
        Cycle_Scan_Interval_label_4->setText(QCoreApplication::translate("ISEE_SLSCANClass", "TimeInval(s):", nullptr));
        Cycle_Scan_Interval_Times_label_4->setText(QCoreApplication::translate("ISEE_SLSCANClass", "RepeatNum:", nullptr));
        Stop_CH2_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Stop", nullptr));
        Start_CH2_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start", nullptr));
        label_11->setText(QCoreApplication::translate("ISEE_SLSCANClass", "CH2", nullptr));
        Savepath_CH2_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "E:/DefaultScandata/FIXDATA_CH2.ICEE", nullptr));
        Savepath_CH2_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Path", nullptr));
        pe_setting_gate_a_pos_label_4->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start(us):", nullptr));
        pe_setting_gate_a_width_label_4->setText(QCoreApplication::translate("ISEE_SLSCANClass", "End(us):", nullptr));
        Record_CH2_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Record #:", nullptr));
        label_15->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y:", nullptr));
        label_16->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X:", nullptr));
        Cycle_Scan_Interval_label_6->setText(QCoreApplication::translate("ISEE_SLSCANClass", "TimeInval(s):", nullptr));
        Cycle_Scan_Interval_Times_label_6->setText(QCoreApplication::translate("ISEE_SLSCANClass", "RepeatNum:", nullptr));
        Stop_CH4_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Stop", nullptr));
        Start_CH4_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start", nullptr));
        label_17->setText(QCoreApplication::translate("ISEE_SLSCANClass", "CH4", nullptr));
        Savepath_CH4_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "E:/DefaultScandata/FIXDATA_CH4.ICEE", nullptr));
        Savepath_CH4_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Path", nullptr));
        pe_setting_gate_a_pos_label_6->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start(us):", nullptr));
        pe_setting_gate_a_width_label_6->setText(QCoreApplication::translate("ISEE_SLSCANClass", "End(us):", nullptr));
        Record_CH4_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Record #:", nullptr));
        label_12->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Y:", nullptr));
        label_13->setText(QCoreApplication::translate("ISEE_SLSCANClass", "X:", nullptr));
        Cycle_Scan_Interval_label_5->setText(QCoreApplication::translate("ISEE_SLSCANClass", "TimeInval(s):", nullptr));
        Cycle_Scan_Interval_Times_label_5->setText(QCoreApplication::translate("ISEE_SLSCANClass", "RepeatNum:", nullptr));
        Stop_CH3_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Stop", nullptr));
        Start_CH3_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start", nullptr));
        label_14->setText(QCoreApplication::translate("ISEE_SLSCANClass", "CH3", nullptr));
        Savepath_CH3_lineEdit->setText(QCoreApplication::translate("ISEE_SLSCANClass", "E:/DefaultScandata/FIXDATA_CH3.ICEE", nullptr));
        Savepath_CH3_Button->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Path", nullptr));
        pe_setting_gate_a_pos_label_5->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Start(us):", nullptr));
        pe_setting_gate_a_width_label_5->setText(QCoreApplication::translate("ISEE_SLSCANClass", "End(us):", nullptr));
        Record_CH3_label->setText(QCoreApplication::translate("ISEE_SLSCANClass", "Record #:", nullptr));
        FunctionMode_comboBox->setItemText(0, QCoreApplication::translate("ISEE_SLSCANClass", "NormalMode", nullptr));
        FunctionMode_comboBox->setItemText(1, QCoreApplication::translate("ISEE_SLSCANClass", "WettingMode", nullptr));
        FunctionMode_comboBox->setItemText(2, QCoreApplication::translate("ISEE_SLSCANClass", "GasMode", nullptr));
        FunctionMode_comboBox->setItemText(3, QCoreApplication::translate("ISEE_SLSCANClass", "BrokenMode", nullptr));

        menuInfo->setTitle(QCoreApplication::translate("ISEE_SLSCANClass", "Info", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ISEE_SLSCANClass: public Ui_ISEE_SLSCANClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ISEE_SLSCAN_H
