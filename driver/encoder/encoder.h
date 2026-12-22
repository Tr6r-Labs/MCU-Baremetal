#ifndef __ENCODER__
#define __ENCODER__

extern "C" {
#include "timer.h"
}

enum EncoderMode {
	ENCODER_MODE_SINGLE,
	ENCODER_MODE_QUADRATURE,
};

class Encoder {
public:
	void init(TIMER_TypeDef *timer, EncoderMode mode, uint16_t period);
	void update();
	int32_t count() const;
	void reset();

private:
	TIMER_TypeDef *timer_;
	uint16_t period_;
	uint16_t last_cnt_;
	int32_t count_;
};

#endif	  // __ENCODER__
