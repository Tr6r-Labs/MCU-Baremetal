#ifndef __ADC__
#define __ADC__

#include "stm32f1.h"
#include "rcc.h"

#define ADC1_ADDRESS (PERIPHERAL_ADDRESS + 0x00012400U)
#define ADC2_ADDRESS (PERIPHERAL_ADDRESS + 0x00012800U)

#define ADC_TIMEOUT 100000U

#define ADC_SR_EOC (1U << 1)

#define ADC_CR2_ADON		   (1U << 0)
#define ADC_CR2_CONT		   (1U << 1)
#define ADC_CR2_CAL			   (1U << 2)
#define ADC_CR2_RSTCAL		   (1U << 3)
#define ADC_CR2_ALIGN		   (1U << 11)
#define ADC_CR2_EXTSEL_SWSTART (7U << 17)
#define ADC_CR2_EXTTRIG		   (1U << 20)
#define ADC_CR2_SWSTART		   (1U << 22)

typedef struct {
	volatile uint32_t SR;
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SMPR1;
	volatile uint32_t SMPR2;
	volatile uint32_t JOFR1;
	volatile uint32_t JOFR2;
	volatile uint32_t JOFR3;
	volatile uint32_t JOFR4;
	volatile uint32_t HTR;
	volatile uint32_t LTR;
	volatile uint32_t SQR1;
	volatile uint32_t SQR2;
	volatile uint32_t SQR3;
	volatile uint32_t JSQR;
	volatile uint32_t JDR1;
	volatile uint32_t JDR2;
	volatile uint32_t JDR3;
	volatile uint32_t JDR4;
	volatile uint32_t DR;
} ADC_TypeDef;

#define ADC1 ((ADC_TypeDef *)ADC1_ADDRESS)
#define ADC2 ((ADC_TypeDef *)ADC2_ADDRESS)

typedef enum {
	ADC_SAMPLE_1C5,
	ADC_SAMPLE_7C5,
	ADC_SAMPLE_13C5,
	ADC_SAMPLE_28C5,
	ADC_SAMPLE_41C5,
	ADC_SAMPLE_55C5,
	ADC_SAMPLE_71C5,
	ADC_SAMPLE_239C5,
} ADC_SampleTime_t;

int ADC_Init(ADC_TypeDef *Instance);
int ADC_ConfigChannel(ADC_TypeDef *Instance, uint8_t channel, ADC_SampleTime_t sample);
int ADC_Read(ADC_TypeDef *Instance, uint8_t channel, uint16_t *value);
int ADC_DeInit(ADC_TypeDef *Instance);

#endif	  //__ADC__
