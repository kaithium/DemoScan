#pragma once
#ifndef X22STRUCT_HAHAHA
#define X22STRUCT_HAHAHA
#include <stdint.h>
#include <QVector>


#define PEModeDual  0   //一发一收
#define PEModeSingle  1 //自发自收

#define FilterType0  0
#define FilterType1  1
#define FilterType2  2

#define PEDamping80  0
#define PEDamping400  1

#include <QMetaType>    //用来做类型注册

struct X22_DataHeader {
	uint32_t _device;		// 0 ~ 3
	union {					// 4 ~ 7
		uint32_t _group;
		uint32_t _channel;
	};
	uint8_t  rev[120];		// 8 ~ 127

};

struct X22_Encoder
{
	uint32_t fwd;
	uint32_t rvs;
};

struct X22_Waveform
{
	uint8_t  waveP[448];  // 0 ~ 447
	uint16_t path0;       // 448 449
	uint8_t  amp0;        // 450
	uint8_t  rev0;        // 451
	uint16_t path1;       // 452 453
	uint8_t  amp1;        // 454
	uint8_t  rev1;        // 455
	uint16_t path2;       // 456 457
	uint8_t  amp2;        // 458
	uint8_t  rev2;        // 459
	uint16_t path3;       // 460 461
	uint8_t  amp3;        // 462
	uint8_t  rev3;        // 463
	uint8_t  ch;          // 464
	uint8_t  rev4[47];    // 465 ~ 511
	uint8_t  waveN[448];  // 0 ~ 447
	X22_Encoder enc[2];      // 448 ~ 463
	uint8_t  rev5[48];    //
};
Q_DECLARE_METATYPE(X22_Waveform);

struct X22_Waveform_Pack {
	X22_Waveform WavePack[2];
};

Q_DECLARE_METATYPE(X22_Waveform_Pack);

struct PESettingParameter {
	double gain;
	int voltage;
	int pulse_width;
	int prf;
	double range;
	double delay;
	double origin;
	int filter;
	int dual_mode;
	int damping;
	int velocity;
	double gate_a_pos;
	double gate_a_width;
	int gate_a_height;
	double gate_b_pos;
	double gate_b_width;
	int gate_b_height;
};

struct PlotPackage
{
	uint8_t  waveP[448];
	double range;
	double delay;
	double gate_a_pos;
	double gate_a_width;
	int gate_a_height;
	uint16_t path0;       
	uint8_t  amp0;       
	uint8_t  ch;          
};

struct DeviceParameters
{
	double _probe_space;
	double _initial_phase;
	double _scan_period;
	double _scan_distance;
	double _conveyor_speed;
};


struct PeriodDataPackage
{
	int NumCH1;
	int NumCH2;

	uint8_t  DataCH1[20000];
	uint8_t  DataCH2[20000];
	int err;
};
Q_DECLARE_METATYPE(PeriodDataPackage);


#endif //!X22STRUCT_HAHAHA