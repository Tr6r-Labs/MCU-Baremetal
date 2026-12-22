#ifndef __IR_SHARP_SENSOR__
#define __IR_SHARP_SENSOR__

extern "C" {
#include "adc.h"
}

struct IrLutPoint {
	uint16_t raw;
	uint16_t mm;
};

class IrSharpSensor {
public:
	void init(ADC_TypeDef *adc, uint8_t channel, const IrLutPoint *lut, uint8_t lut_size);
	uint16_t read();
	uint16_t distance_mm();
	bool wallDetected(uint16_t threshold);

private:
	ADC_TypeDef *adc_;
	uint8_t channel_;
	const IrLutPoint *lut_;
	uint8_t lut_size_;
	uint16_t last_;
};

#endif	  // __IR_SHARP_SENSOR__
