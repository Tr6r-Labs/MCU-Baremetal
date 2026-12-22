#include "adc.h"
#include "common.h"
#include "gpio.h"

static int ADC_EnableClock(ADC_TypeDef *Instance);
static int ADC_DisableClock(ADC_TypeDef *Instance);
static int ADC_ConfigChannelPin(uint8_t channel);
static void ADC_StabilizeDelay(void);

int ADC_Init(ADC_TypeDef *Instance) {
	if (ADC_EnableClock(Instance) != HAL_OK) {
		return HAL_INVALID;
	}

	Instance->CR1 = 0U;
	Instance->CR2 = ADC_CR2_ADON;
	ADC_StabilizeDelay();

	Instance->CR2 |= ADC_CR2_RSTCAL;
	if (HAL_WaitBits(&Instance->CR2, ADC_CR2_RSTCAL, 0U, ADC_TIMEOUT) != HAL_OK) {
		return HAL_TIMEOUT;
	}

	Instance->CR2 |= ADC_CR2_CAL;
	if (HAL_WaitBits(&Instance->CR2, ADC_CR2_CAL, 0U, ADC_TIMEOUT) != HAL_OK) {
		return HAL_TIMEOUT;
	}

	Instance->CR2 |= ADC_CR2_EXTSEL_SWSTART | ADC_CR2_EXTTRIG;
	return HAL_OK;
}

int ADC_ConfigChannel(ADC_TypeDef *Instance, uint8_t channel, ADC_SampleTime_t sample) {
	if (channel > 17U) {
		return HAL_INVALID;
	}
	if (ADC_ConfigChannelPin(channel) != HAL_OK) {
		return HAL_INVALID;
	}

	if (channel <= 9U) {
		uint32_t shift	= (uint32_t)channel * 3U;
		Instance->SMPR2 = (Instance->SMPR2 & ~(7U << shift)) | ((uint32_t)sample << shift);
	}
	else {
		uint32_t shift	= (uint32_t)(channel - 10U) * 3U;
		Instance->SMPR1 = (Instance->SMPR1 & ~(7U << shift)) | ((uint32_t)sample << shift);
	}

	return HAL_OK;
}

int ADC_Read(ADC_TypeDef *Instance, uint8_t channel, uint16_t *value) {
	if (value == NULL || channel > 17U) {
		return HAL_INVALID;
	}

	Instance->SQR1 = 0U;
	Instance->SQR3 = (uint32_t)channel & 0x1FU;

	Instance->CR2 |= ADC_CR2_SWSTART;
	if (HAL_WaitBits(&Instance->SR, ADC_SR_EOC, ADC_SR_EOC, ADC_TIMEOUT) != HAL_OK) {
		return HAL_TIMEOUT;
	}

	*value = (uint16_t)(Instance->DR & 0xFFFFU);
	return HAL_OK;
}

int ADC_DeInit(ADC_TypeDef *Instance) {
	if (Instance == NULL) {
		return HAL_INVALID;
	}

	Instance->CR2 = 0U;
	Instance->CR1 = 0U;

	return ADC_DisableClock(Instance);
}

static void ADC_StabilizeDelay(void) {
	for (volatile uint32_t i = 0U; i < 10000U; i++) {
	}
}

static int ADC_EnableClock(ADC_TypeDef *Instance) {
	if (Instance == ADC1) {
		ADC1_EN_CLOCK();
		return HAL_OK;
	}
	if (Instance == ADC2) {
		ADC2_EN_CLOCK();
		return HAL_OK;
	}
	return HAL_INVALID;
}

static int ADC_DisableClock(ADC_TypeDef *Instance) {
	if (Instance == ADC1) {
		ADC1_DIS_CLOCK();
		return HAL_OK;
	}
	if (Instance == ADC2) {
		ADC2_DIS_CLOCK();
		return HAL_OK;
	}
	return HAL_INVALID;
}

static int ADC_ConfigChannelPin(uint8_t channel) {
	if (channel <= 7U) {
		return GPIO_Init(GPIOA, (GPIO_Pin_t)channel, GPIO_MODE_INPUT, GPIO_CNF_INPUT_ANALOG);
	}
	if (channel == 8U) {
		return GPIO_Init(GPIOB, GPIO_PIN_0, GPIO_MODE_INPUT, GPIO_CNF_INPUT_ANALOG);
	}
	if (channel == 9U) {
		return GPIO_Init(GPIOB, GPIO_PIN_1, GPIO_MODE_INPUT, GPIO_CNF_INPUT_ANALOG);
	}
	if (channel >= 16U) {
		return HAL_OK;
	}
	return HAL_INVALID;
}
