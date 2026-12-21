#include "timer.h"
#include "gpio.h"

static int TIMER_EnableClock(TIMER_TypeDef *Instance);
static int TIMER_DisableClock(TIMER_TypeDef *Instance);
static int TIMER_Base_Init(TIMER_TypeDef *Instance, uint16_t prescaler, uint16_t period);
static int TIMER_PWM_Init(TIMER_TypeDef *Instance, uint16_t prescaler, uint16_t period);
static int TIMER_PWM_InitPin(TIMER_TypeDef *Instance, TIMER_Channel_t channel);

static int TIMER_PWM_Init(TIMER_TypeDef *Instance, uint16_t prescaler, uint16_t period) {
	Instance->CR1 = 0U;
	Instance->PSC = prescaler;
	Instance->ARR = period;
	Instance->CNT = 0U;
	Instance->CR1 |= TIMER_CR1_ARPE;

	if (Instance == TIMER1) {
		Instance->BDTR |= TIMER_BDTR_MOE;
	}

	Instance->EGR = TIMER_EGR_UG;
	Instance->SR  = 0U;
	return HAL_OK;
}

static int TIMER_Base_Init(TIMER_TypeDef *Instance, uint16_t prescaler, uint16_t period) {
	Instance->CR1 = 0U;
	Instance->PSC = prescaler;
	Instance->ARR = period;
	Instance->CNT = 0U;
	Instance->CR1 |= TIMER_CR1_ARPE;
	Instance->EGR = TIMER_EGR_UG;
	Instance->SR  = 0U;
	return HAL_OK;
}

int TIMER_Init(TIMER_TypeDef *Instance, TIMER_Mode_t mode, uint16_t prescaler, uint16_t period) {
	if (TIMER_EnableClock(Instance) != HAL_OK) {
		return HAL_INVALID;
	}

	switch (mode) {
	case TIMER_MODE_BASE:
		return TIMER_Base_Init(Instance, prescaler, period);
	case TIMER_MODE_PWM:
		return TIMER_PWM_Init(Instance, prescaler, period);
	default:
		return HAL_INVALID;
	}
}

int TIMER_DeInit(TIMER_TypeDef *Instance) {
	if (Instance == NULL) {
		return HAL_INVALID;
	}

	Instance->CR1  = 0U;
	Instance->DIER = 0U;
	Instance->SR   = 0U;

	return TIMER_DisableClock(Instance);
}

int TIMER_PWM_SetChannel(TIMER_TypeDef *Instance, TIMER_Channel_t channel, uint16_t duty) {
	if (TIMER_PWM_InitPin(Instance, channel) != HAL_OK) {
		return HAL_INVALID;
	}

	switch (channel) {
	case TIMER_CH1:
		Instance->CCMR1 &= ~(7U << 4);
		Instance->CCMR1 |= (TIMER_CCMR_OCM_PWM1 << 4) | TIMER_CCMR1_OC1PE;
		Instance->CCR1 = duty;
		Instance->CCER |= TIMER_CCER_CC1E;
		break;

	case TIMER_CH2:
		Instance->CCMR1 &= ~(7U << 12);
		Instance->CCMR1 |= (TIMER_CCMR_OCM_PWM1 << 12) | TIMER_CCMR1_OC2PE;
		Instance->CCR2 = duty;
		Instance->CCER |= TIMER_CCER_CC2E;
		break;

	case TIMER_CH3:
		Instance->CCMR2 &= ~(7U << 4);
		Instance->CCMR2 |= (TIMER_CCMR_OCM_PWM1 << 4) | TIMER_CCMR2_OC3PE;
		Instance->CCR3 = duty;
		Instance->CCER |= TIMER_CCER_CC3E;
		break;

	case TIMER_CH4:
		Instance->CCMR2 &= ~(7U << 12);
		Instance->CCMR2 |= (TIMER_CCMR_OCM_PWM1 << 12) | TIMER_CCMR2_OC4PE;
		Instance->CCR4 = duty;
		Instance->CCER |= TIMER_CCER_CC4E;
		break;

	default:
		return HAL_INVALID;
	}

	return HAL_OK;
}

void TIMER_Start(TIMER_TypeDef *Instance) {
	Instance->CR1 |= TIMER_CR1_CEN;
}

void TIMER_Stop(TIMER_TypeDef *Instance) {
	Instance->CR1 &= ~TIMER_CR1_CEN;
}

uint16_t TIMER_GetCounter(TIMER_TypeDef *Instance) {
	return (uint16_t)Instance->CNT;
}

void TIMER_SetCounter(TIMER_TypeDef *Instance, uint16_t value) {
	Instance->CNT = value;
}

uint16_t TIMER_GetPeriod(TIMER_TypeDef *Instance) {
	return (uint16_t)Instance->ARR;
}

void TIMER_PWM_SetDuty(TIMER_TypeDef *Instance, TIMER_Channel_t channel, uint16_t duty) {
	switch (channel) {
	case TIMER_CH1:
		Instance->CCR1 = duty;
		break;
	case TIMER_CH2:
		Instance->CCR2 = duty;
		break;
	case TIMER_CH3:
		Instance->CCR3 = duty;
		break;
	case TIMER_CH4:
		Instance->CCR4 = duty;
		break;
	default:
		break;
	}
}

static int TIMER_EnableClock(TIMER_TypeDef *Instance) {
	if (Instance == TIMER1) {
		TIMER1_EN_CLOCK();
		return HAL_OK;
	}
	if (Instance == TIMER2) {
		TIMER2_EN_CLOCK();
		return HAL_OK;
	}
	if (Instance == TIMER3) {
		TIMER3_EN_CLOCK();
		return HAL_OK;
	}
	if (Instance == TIMER4) {
		TIMER4_EN_CLOCK();
		return HAL_OK;
	}
	return HAL_INVALID;
}

static int TIMER_DisableClock(TIMER_TypeDef *Instance) {
	if (Instance == TIMER1) {
		TIMER1_DIS_CLOCK();
		return HAL_OK;
	}
	if (Instance == TIMER2) {
		TIMER2_DIS_CLOCK();
		return HAL_OK;
	}
	if (Instance == TIMER3) {
		TIMER3_DIS_CLOCK();
		return HAL_OK;
	}
	if (Instance == TIMER4) {
		TIMER4_DIS_CLOCK();
		return HAL_OK;
	}
	return HAL_INVALID;
}

static int TIMER_PWM_InitPin(TIMER_TypeDef *Instance, TIMER_Channel_t channel) {
	GPIO_TypeDef *port;
	GPIO_Pin_t pin;

	if (Instance == TIMER1) {
		port = GPIOA;
		switch (channel) {
		case TIMER_CH1:
			pin = GPIO_PIN_8;
			break;
		case TIMER_CH2:
			pin = GPIO_PIN_9;
			break;
		case TIMER_CH3:
			pin = GPIO_PIN_10;
			break;
		case TIMER_CH4:
			pin = GPIO_PIN_11;
			break;
		default:
			return HAL_INVALID;
		}
	}
	else if (Instance == TIMER2) {
		port = GPIOA;
		switch (channel) {
		case TIMER_CH1:
			pin = GPIO_PIN_0;
			break;
		case TIMER_CH2:
			pin = GPIO_PIN_1;
			break;
		case TIMER_CH3:
			pin = GPIO_PIN_2;
			break;
		case TIMER_CH4:
			pin = GPIO_PIN_3;
			break;
		default:
			return HAL_INVALID;
		}
	}
	else if (Instance == TIMER3) {
		switch (channel) {
		case TIMER_CH1:
			port = GPIOA;
			pin	 = GPIO_PIN_6;
			break;
		case TIMER_CH2:
			port = GPIOA;
			pin	 = GPIO_PIN_7;
			break;
		case TIMER_CH3:
			port = GPIOB;
			pin	 = GPIO_PIN_0;
			break;
		case TIMER_CH4:
			port = GPIOB;
			pin	 = GPIO_PIN_1;
			break;
		default:
			return HAL_INVALID;
		}
	}
	else if (Instance == TIMER4) {
		port = GPIOB;
		switch (channel) {
		case TIMER_CH1:
			pin = GPIO_PIN_6;
			break;
		case TIMER_CH2:
			pin = GPIO_PIN_7;
			break;
		case TIMER_CH3:
			pin = GPIO_PIN_8;
			break;
		case TIMER_CH4:
			pin = GPIO_PIN_9;
			break;
		default:
			return HAL_INVALID;
		}
	}
	else {
		return HAL_INVALID;
	}

	return GPIO_Init(port, pin, GPIO_MODE_OUTPUT_50MHz, GPIO_CNF_AF_PP);
}