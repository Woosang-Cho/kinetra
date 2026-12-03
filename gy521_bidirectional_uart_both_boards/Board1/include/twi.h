#ifndef TWI_H
#define TWI_H

#include <stdint.h>

extern uint8_t twi_status;
extern uint8_t twi_error;

void twi_init(void);
void twi_stop(void);
uint8_t twi_start(uint8_t repeated);
uint8_t twi_send(uint8_t data, uint8_t expected_status);
uint8_t twi_receive_ack(uint8_t *data);
uint8_t twi_receive_nack(uint8_t *data);

#endif
