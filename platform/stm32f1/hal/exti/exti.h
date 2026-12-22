#ifndef __EXTI__
#define __EXTI__

#include "stm32f1.h"
#include "rcc.h"
#include "gpio.h"

#define EXTI_ADDRESS (PERIPHERAL_ADDRESS + 0x00010400U)	 // 0x40010400  APB2
#define AFIO_ADDRESS (PERIPHERAL_ADDRESS + 0x00010000U)	 // 0x40010000  APB2

#define NVIC_ISER0 (*(volatile uint32_t *)0xE000E100U)
#define NVIC_ISER1 (*(volatile uint32_t *)0xE000E104U)
#define NVIC_ICER0 (*(volatile uint32_t *)0xE000E180U)
#define NVIC_ICER1 (*(volatile uint32_t *)0xE000E184U)

typedef struct {
	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;
} EXTI_TypeDef;

typedef struct {
	volatile uint32_t EVCR;
	volatile uint32_t MAPR;
	volatile uint32_t EXTICR[4];
	volatile uint32_t MAPR2;
} AFIO_TypeDef;

#define EXTI ((EXTI_TypeDef *)EXTI_ADDRESS)
#define AFIO ((AFIO_TypeDef *)AFIO_ADDRESS)

typedef enum {
	EXTI_TRIGGER_RISING,
	EXTI_TRIGGER_FALLING,
	EXTI_TRIGGER_BOTH,
} EXTI_Trigger_t;

int EXTI_Init(GPIO_TypeDef *port, uint8_t line, EXTI_Trigger_t trigger, void (*callback)(void));
int EXTI_DeInit(uint8_t line);

#endif	  // __EXTI__
