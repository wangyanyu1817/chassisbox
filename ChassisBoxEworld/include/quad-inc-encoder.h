/*
 * quad-inc-encoder.h
 *
 *  Created on: 2023Äê10ÔÂ27ÈÕ
 *      Author: wangyanyu
 */

#ifndef INCLUDE_QUAD_INC_ENCODER_H_
#define INCLUDE_QUAD_INC_ENCODER_H_


/*
 * Pulse1 PTC13
 * Pulse2 PTC12
 * Pulse3 PTC11
 * Pulse4 PTC10
 *
 * Pulse5 PTA3
 * Pulse6 PTA2
 * Pulse7 PTB11
 * Pulse8 PTB10
 *
 * 1 circle 1000 pluse
 *
 * raise edge interrupt to cnt Phase A pluse and Phase B Level (direction)
 * timer interrupt to calculation angular velocity
 */
#define QUAD_ENCODER_CNT (4U)

#define QUAD_ENCODER_0_PHASE_A_GPIO (PTC)
#define QUAD_ENCODER_0_PHASE_A_PORT (PORTC)
#define QUAD_ENCODER_0_PHASE_A_PIN (13)

#define QUAD_ENCODER_0_PHASE_B_GPIO (PTC)
#define QUAD_ENCODER_0_PHASE_B_PORT (PORTC)
#define QUAD_ENCODER_0_PHASE_B_PIN (12)

#define QUAD_ENCODER_1_PHASE_A_GPIO (PTC)
#define QUAD_ENCODER_1_PHASE_A_PORT (PORTC)
#define QUAD_ENCODER_1_PHASE_A_PIN (11)

#define QUAD_ENCODER_1_PHASE_B_GPIO (PTC)
#define QUAD_ENCODER_1_PHASE_B_PORT (PORTC)
#define QUAD_ENCODER_1_PHASE_B_PIN (10)

#define QUAD_ENCODER_2_PHASE_A_GPIO (PTA)
#define QUAD_ENCODER_2_PHASE_A_PORT (PORTA)
#define QUAD_ENCODER_2_PHASE_A_PIN (3)

#define QUAD_ENCODER_2_PHASE_B_GPIO (PTA)
#define QUAD_ENCODER_2_PHASE_B_PORT (PORTA)
#define QUAD_ENCODER_2_PHASE_B_PIN (2)

#define QUAD_ENCODER_3_PHASE_A_GPIO (PTB)
#define QUAD_ENCODER_3_PHASE_A_PORT (PORTB)
#define QUAD_ENCODER_3_PHASE_A_PIN (11)

#define QUAD_ENCODER_3_PHASE_B_GPIO (PTB)
#define QUAD_ENCODER_3_PHASE_B_PORT (PORTB)
#define QUAD_ENCODER_3_PHASE_B_PIN (10)

#define QUAD_ENCODER_0_1_IRQ (PORTC_IRQn)
#define QUAD_ENCODER_2_IRQ (PORTA_IRQn)
#define QUAD_ENCODER_3_IRQ (PORTB_IRQn)

#define QUAD_ENCODER_TIMER_IRQ_INTERVAL (10) //ms
#define QUAD_ENCODER_PLUSE_NUM_CIRCLE (1000)

#define QUAD_ENCODER_TIMER_INS (timingFTMInst1)
#define QUAD_ENCODER_TIMER_CONFIG (timingFTM_InitConfig1)
#define QUAD_ENCODER_TIMER_CHANNLE (0UL)

#define PERIOD_BY_US        5000UL /* The period is 5 microsecond */

void quad_encoder_init();

#endif /* INCLUDE_QUAD_INC_ENCODER_H_ */
