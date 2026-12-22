#ifndef __BATTERY_MONITOR__
#define __BATTERY_MONITOR__

extern "C" {
#include "adc.h"
}

class BatteryMonitor {
public:
	void init(ADC_TypeDef *adc, uint8_t channel, uint32_t div_num, uint32_t div_den, uint32_t low_mv);
	uint16_t raw();
	uint32_t millivolts();
	bool isLow();

private:
	ADC_TypeDef *adc_;
	uint8_t channel_;
	uint32_t div_num_;
	uint32_t div_den_;
	uint32_t low_mv_;
};

#endif	  // __BATTERY_MONITOR__
