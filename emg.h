#pragma once
#include "stm32f0xx.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct EMGuart
{
	uint8_t currReadBufer;
	uint8_t currWriteBufer;
	uint8_t num;
	uint16_t ADCDMA[8];
	uint16_t dataThread[2][14];
	
}EMGuart;

EMGuart InitEMGuart(void);

uint16_t checkSumm(EMGuart* emguart);
uint16_t fletcher16_12bytes(EMGuart* emguart);
void changeCurrRead(EMGuart* emguart);
void startTransmit(EMGuart* emguart);