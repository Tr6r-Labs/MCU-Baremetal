#ifndef __TIMER__
#define __TIMER__

#include "stm32f1.h"
#include "rcc.h"

#define TIMER1_ADDRESS (PERIPHERAL_ADDRESS + 0x00012C00U)	 // 0x40012C00  APB2
#define TIMER2_ADDRESS (PERIPHERAL_ADDRESS + 0x00000000U)	 // 0x40000000  APB1
#define TIMER3_ADDRESS (PERIPHERAL_ADDRESS + 0x00000400U)	 // 0x40000400  APB1
#define TIMER4_ADDRESS (PERIPHERAL_ADDRESS + 0x00000800U)	 // 0x40000800  APB1

#define TIMER_CR1_CEN		(1U << 0)
#define TIMER_CR1_UDIS		(1U << 1)
#define TIMER_CR1_URS		(1U << 2)
#define TIMER_CR1_OPM		(1U << 3)
#define TIMER_CR1_DIR		(1U << 4)
#define TIMER_CR1_ARPE		(1U << 7)
#define TIMER_EGR_UG		(1U << 0)
#define TIMER_SR_UIF		(1U << 0)
#define TIMER_BDTR_MOE		(1U << 15)
#define TIMER_CCMR_OCM_PWM1 6U
#define TIMER_CCMR1_OC1PE	(1U << 3)
#define TIMER_CCMR1_OC2PE	(1U << 11)
#define TIMER_CCMR2_OC3PE	(1U << 3)
#define TIMER_CCMR2_OC4PE	(1U << 11)
#define TIMER_CCER_CC1E		(1U << 0)
#define TIMER_CCER_CC2E		(1U << 4)
#define TIMER_CCER_CC3E		(1U << 8)
#define TIMER_CCER_CC4E		(1U << 12)

#define TIMER_SMCR_SMS_ENCODER1 (1U << 0)
#define TIMER_SMCR_SMS_ENCODER3 (3U << 0)
#define TIMER_CCMR1_CC1S_TI1	(1U << 0)
#define TIMER_CCMR1_CC2S_TI2	(1U << 8)
#define TIMER_CCER_CC1P			(1U << 1)
#define TIMER_CCER_CC2P			(1U << 5)
#define TIMER_CCER_CC3P			(1U << 9)
#define TIMER_CCER_CC4P			(1U << 13)

typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SMCR;
	volatile uint32_t DIER;
	volatile uint32_t SR;
	volatile uint32_t EGR;
	volatile uint32_t CCMR1;
	volatile uint32_t CCMR2;
	volatile uint32_t CCER;
	volatile uint32_t CNT;
	volatile uint32_t PSC;
	volatile uint32_t ARR;
	volatile uint32_t RCR;
	volatile uint32_t CCR1;
	volatile uint32_t CCR2;
	volatile uint32_t CCR3;
	volatile uint32_t CCR4;
	volatile uint32_t BDTR;
	volatile uint32_t DCR;
	volatile uint32_t DMAR;
} TIMER_TypeDef;

typedef enum {
	TIMER_CH1,
	TIMER_CH2,
	TIMER_CH3,
	TIMER_CH4,
} TIMER_Channel_t;

#define TIMER1 ((TIMER_TypeDef *)TIMER1_ADDRESS)
#define TIMER2 ((TIMER_TypeDef *)TIMER2_ADDRESS)
#define TIMER3 ((TIMER_TypeDef *)TIMER3_ADDRESS)
#define TIMER4 ((TIMER_TypeDef *)TIMER4_ADDRESS)

typedef enum {
	TIMER_MODE_BASE,
	TIMER_MODE_PWM,
	TIMER_MODE_ENCODER_SINGLE,
	TIMER_MODE_ENCODER_QUADRATURE,
} TIMER_Mode_t;

typedef struct {
	TIMER_TypeDef *timer;
	TIMER_Channel_t channel;
} TIMER_ChannelRef_t;

int TIMER_Init(TIMER_TypeDef *Instance, TIMER_Mode_t mode, uint16_t prescaler, uint16_t period);
int TIMER_DeInit(TIMER_TypeDef *Instance);
void TIMER_Start(TIMER_TypeDef *Instance);
void TIMER_Stop(TIMER_TypeDef *Instance);
uint16_t TIMER_GetCounter(TIMER_TypeDef *Instance);
void TIMER_SetCounter(TIMER_TypeDef *Instance, uint16_t value);
uint16_t TIMER_GetPeriod(TIMER_TypeDef *Instance);
int TIMER_PWM_SetChannel(TIMER_TypeDef *Instance, TIMER_Channel_t channel, uint16_t duty);
void TIMER_PWM_SetDuty(TIMER_TypeDef *Instance, TIMER_Channel_t channel, uint16_t duty);
bool TIMER_Encoder_IsDown(TIMER_TypeDef *Instance);

#endif	  //__TIMER__