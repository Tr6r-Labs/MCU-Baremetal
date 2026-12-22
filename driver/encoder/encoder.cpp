#include "encoder.h"

void Encoder::init(TIMER_TypeDef *timer, EncoderMode mode, uint16_t period) {
	timer_	  = timer;
	period_	  = period;
	last_cnt_ = 0U;
	count_	  = 0;

	TIMER_Mode_t timer_mode =
		(mode == ENCODER_MODE_QUADRATURE) ? TIMER_MODE_ENCODER_QUADRATURE : TIMER_MODE_ENCODER_SINGLE;
	TIMER_Init(timer_, timer_mode, 0U, period_);
	TIMER_Start(timer_);
}

void Encoder::update() {
	uint16_t cur = TIMER_GetCounter(timer_);
	count_ += (int16_t)(cur - last_cnt_);
	last_cnt_ = cur;
}

int32_t Encoder::count() const {
	return count_;
}

void Encoder::reset() {
	TIMER_SetCounter(timer_, 0U);
	last_cnt_ = 0U;
	count_	  = 0;
}
