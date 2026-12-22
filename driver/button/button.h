#ifndef __BUTTON__
#define __BUTTON__

extern "C" {
#include "gpio.h"
#include "exti.h"
}

class Button {
public:
	void init(GPIO_TypeDef *port, GPIO_Pin_t pin, bool active_low, void (*callback)(void));
	bool isPressed();

private:
	GPIO_TypeDef *port_;
	GPIO_Pin_t pin_;
	bool active_low_;
};

#endif	  // __BUTTON__
