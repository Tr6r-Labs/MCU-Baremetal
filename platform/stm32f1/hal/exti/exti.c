#include "exti.h"

static int EXTI_PortIndex(GPIO_TypeDef *port);
static void EXTI_EnableNVIC(uint8_t line);
static void EXTI_DisableNVIC(uint8_t line);
static void EXTI_Dispatch(uint8_t line);

static void (*exti_callback[16])(void);

int EXTI_Init(GPIO_TypeDef *port, uint8_t line, EXTI_Trigger_t trigger, void (*callback)(void)) {
	if (line > 15U) {
		return HAL_INVALID;
	}

	int port_index = EXTI_PortIndex(port);
	if (port_index < 0) {
		return HAL_INVALID;
	}

	AFIO_EN_CLOCK();

	uint32_t reg	= line >> 2U;
	uint32_t shift	= (line & 0x3U) * 4U;
	AFIO->EXTICR[reg] &= ~(0xFU << shift);
	AFIO->EXTICR[reg] |= ((uint32_t)port_index << shift);

	EXTI->RTSR &= ~(1U << line);
	EXTI->FTSR &= ~(1U << line);
	if (trigger == EXTI_TRIGGER_RISING || trigger == EXTI_TRIGGER_BOTH) {
		EXTI->RTSR |= (1U << line);
	}
	if (trigger == EXTI_TRIGGER_FALLING || trigger == EXTI_TRIGGER_BOTH) {
		EXTI->FTSR |= (1U << line);
	}

	exti_callback[line] = callback;

	EXTI->PR = (1U << line);
	EXTI->IMR |= (1U << line);
	EXTI_EnableNVIC(line);

	return HAL_OK;
}

int EXTI_DeInit(uint8_t line) {
	if (line > 15U) {
		return HAL_INVALID;
	}

	EXTI->IMR &= ~(1U << line);
	EXTI->RTSR &= ~(1U << line);
	EXTI->FTSR &= ~(1U << line);
	EXTI->PR = (1U << line);
	exti_callback[line] = NULL;
	EXTI_DisableNVIC(line);

	return HAL_OK;
}

static int EXTI_PortIndex(GPIO_TypeDef *port) {
	if (port == GPIOA) {
		return 0;
	}
	else if (port == GPIOB) {
		return 1;
	}
	else if (port == GPIOC) {
		return 2;
	}
	else if (port == GPIOD) {
		return 3;
	}
	else if (port == GPIOE) {
		return 4;
	}
	return -1;
}

static void EXTI_EnableNVIC(uint8_t line) {
	if (line <= 4U) {
		NVIC_ISER0 = (1U << (6U + line));
	}
	else if (line <= 9U) {
		NVIC_ISER0 = (1U << 23U);
	}
	else {
		NVIC_ISER1 = (1U << 8U);
	}
}

static void EXTI_DisableNVIC(uint8_t line) {
	if (line <= 4U) {
		NVIC_ICER0 = (1U << (6U + line));
	}
	else if (line <= 9U) {
		NVIC_ICER0 = (1U << 23U);
	}
	else {
		NVIC_ICER1 = (1U << 8U);
	}
}

static void EXTI_Dispatch(uint8_t line) {
	if (EXTI->PR & (1U << line)) {
		EXTI->PR = (1U << line);
		if (exti_callback[line] != NULL) {
			exti_callback[line]();
		}
	}
}

void EXTI0_IRQHandler(void) {
	EXTI_Dispatch(0U);
}

void EXTI1_IRQHandler(void) {
	EXTI_Dispatch(1U);
}

void EXTI2_IRQHandler(void) {
	EXTI_Dispatch(2U);
}

void EXTI3_IRQHandler(void) {
	EXTI_Dispatch(3U);
}

void EXTI4_IRQHandler(void) {
	EXTI_Dispatch(4U);
}

void EXTI9_5_IRQHandler(void) {
	for (uint8_t line = 5U; line <= 9U; line++) {
		EXTI_Dispatch(line);
	}
}

void EXTI15_10_IRQHandler(void) {
	for (uint8_t line = 10U; line <= 15U; line++) {
		EXTI_Dispatch(line);
	}
}
