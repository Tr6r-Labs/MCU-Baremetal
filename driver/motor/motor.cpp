#include "motor.h"

Motor::Motor() {}

Motor::~Motor() {}

static uint16_t duty_from_percent(uint16_t period, uint8_t percent) {
	if (percent > 100U) {
		percent = 100U;
	}
	return (uint16_t)((uint32_t)period * percent / 100U);
}

void Motor::init(TIMER_TypeDef *timer, TIMER_Channel_t channel_a, TIMER_Channel_t channel_b) {
	in1_.timer	 = timer;
	in1_.channel = channel_a;
	in2_.timer	 = timer;
	in2_.channel = channel_b;
	dir_		 = MOTOR_COAST;
	percent_	 = 0U;

	TIMER_PWM_SetChannel(in1_.timer, in1_.channel, 0U);
	TIMER_PWM_SetChannel(in2_.timer, in2_.channel, 0U);
}

void Motor::updateOutputs() {
	uint16_t period = TIMER_GetPeriod(in1_.timer);
	uint16_t duty	= duty_from_percent(period, percent_);

	switch (dir_) {
	case MOTOR_CW:
		TIMER_PWM_SetDuty(in1_.timer, in1_.channel, duty);
		TIMER_PWM_SetDuty(in2_.timer, in2_.channel, 0U);
		break;

	case MOTOR_CCW:
		TIMER_PWM_SetDuty(in1_.timer, in1_.channel, 0U);
		TIMER_PWM_SetDuty(in2_.timer, in2_.channel, duty);
		break;

	case MOTOR_BRAKE:
		TIMER_PWM_SetDuty(in1_.timer, in1_.channel, period);
		TIMER_PWM_SetDuty(in2_.timer, in2_.channel, period);
		break;

	case MOTOR_COAST:
	default:
		TIMER_PWM_SetDuty(in1_.timer, in1_.channel, 0U);
		TIMER_PWM_SetDuty(in2_.timer, in2_.channel, 0U);
		break;
	}
}

void Motor::run(MotorDirection dir, uint8_t percent) {
	dir_	 = dir;
	percent_ = (percent > 100U) ? 100U : percent;
	updateOutputs();
}

void Motor::setSpeed(uint8_t percent) {
	percent_ = (percent > 100U) ? 100U : percent;
	updateOutputs();
}

void Motor::setDirection(MotorDirection dir) {
	dir_ = dir;
	updateOutputs();
}

void Motor::stop() {
	setDirection(MOTOR_BRAKE);
}
