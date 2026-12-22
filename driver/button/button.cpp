#include "button.h"

void Button::init(GPIO_TypeDef *port, GPIO_Pin_t pin, bool active_low, void (*callback)(void)) {
	port_		= port;
	pin_		= pin;
	active_low_ = active_low;

	GPIO_Init(port_, pin_, GPIO_MODE_INPUT, GPIO_CNF_INPUT_PU_PD);
	GPIO_WritePin(port_, pin_, active_low_ ? GPIO_HIGH : GPIO_LOW);

	EXTI_Trigger_t trigger = active_low_ ? EXTI_TRIGGER_FALLING : EXTI_TRIGGER_RISING;
	EXTI_Init(port_, (uint8_t)pin_, trigger, callback);
}

bool Button::isPressed() {
	GPIO_State_t level = GPIO_ReadPin(port_, pin_);
	return active_low_ ? (level == GPIO_LOW) : (level == GPIO_HIGH);
}
