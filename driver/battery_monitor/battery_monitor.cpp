#include "battery_monitor.h"

void BatteryMonitor::init(ADC_TypeDef *adc, uint8_t channel, uint32_t div_num, uint32_t div_den, uint32_t low_mv) {
	adc_	 = adc;
	channel_ = channel;
	div_num_ = div_num;
	div_den_ = div_den;
	low_mv_	 = low_mv;

	ADC_ConfigChannel(adc_, channel_, ADC_SAMPLE_55C5);
}

uint16_t BatteryMonitor::raw() {
	uint16_t value = 0U;
	ADC_Read(adc_, channel_, &value);
	return value;
}

uint32_t BatteryMonitor::millivolts() {
	uint32_t value = raw();
	return value * 3300U / 4095U * div_num_ / div_den_;
}

bool BatteryMonitor::isLow() {
	return millivolts() < low_mv_;
}
