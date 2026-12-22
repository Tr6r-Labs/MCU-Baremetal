#include "ir_sharp_sensor.h"

void IrSharpSensor::init(ADC_TypeDef *adc, uint8_t channel, const IrLutPoint *lut, uint8_t lut_size) {
	adc_	  = adc;
	channel_  = channel;
	lut_	  = lut;
	lut_size_ = lut_size;
	last_	  = 0U;

	ADC_ConfigChannel(adc_, channel_, ADC_SAMPLE_28C5);
}

uint16_t IrSharpSensor::read() {
	uint16_t value = 0U;
	ADC_Read(adc_, channel_, &value);
	last_ = value;
	return value;
}

uint16_t IrSharpSensor::distance_mm() {
	if (lut_ == nullptr || lut_size_ < 2U) {
		return 0U;
	}

	if (last_ <= lut_[0].raw) {
		return lut_[0].mm;
	}
	if (last_ >= lut_[lut_size_ - 1U].raw) {
		return lut_[lut_size_ - 1U].mm;
	}

	for (uint8_t i = 1U; i < lut_size_; i++) {
		if (last_ <= lut_[i].raw) {
			int32_t r0 = lut_[i - 1U].raw;
			int32_t r1 = lut_[i].raw;
			int32_t d0 = lut_[i - 1U].mm;
			int32_t d1 = lut_[i].mm;
			int32_t mm = d0 + (d1 - d0) * ((int32_t)last_ - r0) / (r1 - r0);
			return (uint16_t)mm;
		}
	}

	return lut_[lut_size_ - 1U].mm;
}

bool IrSharpSensor::wallDetected(uint16_t threshold) {
	return last_ >= threshold;
}
