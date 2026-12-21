#ifndef __MOTOR__
#define __MOTOR__

extern "C" {
#include "timer.h"
}

enum MotorDirection {
	MOTOR_CW,
	MOTOR_CCW,
	MOTOR_BRAKE,
	MOTOR_COAST,
};

class Motor {
public:
	Motor();
	~Motor();
	void init(TIMER_TypeDef *timer, TIMER_Channel_t channel_a, TIMER_Channel_t channel_b);
	void run(MotorDirection dir, uint8_t percent);
	void setSpeed(uint8_t percent);
	void setDirection(MotorDirection dir);
	void stop();

private:
	TIMER_ChannelRef_t in1_;
	TIMER_ChannelRef_t in2_;
	MotorDirection dir_;
	uint8_t percent_;

	void updateOutputs();
};

#endif	  // __MOTOR__
