#include "emg.h"

EMGuart InitEMGuart(void)
{
	EMGuart emguart;
	emguart.currWriteBufer = 1;
	emguart.currReadBufer = 0;
	emguart.num = 0;
	for (uint8_t i = 0; i < 14; i++)
	{
		emguart.dataThread[0][i] = 0;
		emguart.dataThread[1][i] = 0;
	}
	
	return emguart;
}

uint16_t checkSumm(EMGuart* emguart)
{
	uint16_t crc = 0xFFFF;
	//for (uint8_t i = 12; i > 0; i--)
	for (uint8_t i = 0; i < 12; i++)
	{
		uint8_t byte = (emguart->dataThread[emguart->currWriteBufer][i]);
		crc = crc ^ ( ((uint16_t)byte) << 8);
			for (uint8_t j = 0; j < 1; j++)
			{
				if (crc & 0x8000)
				{
					crc = (crc << 1) ^ 0x1021;
				}
				else
				{
					crc = crc << 1;
				}
				crc &= 0xFFFF;
			}
	}
	return crc;
}

uint16_t fletcher16_12bytes(EMGuart* emguart) {
    uint16_t sum1 = 0, sum2 = 0;
    for (int i = 0; i < 12; ++i) {
        sum1 = (sum1 + (uint8_t)(emguart->dataThread[emguart->currWriteBufer][i])) % 255;
        sum2 = (sum2 + sum1) % 255;
    }
    return (sum2 << 8) | sum1;
}

void startTransmit(EMGuart* emguart)
{
	  DMA1_Channel2->CCR &= ~DMA_CCR_EN;  
	DMA1_Channel2->CPAR = (uint32_t)&(USART1->TDR); 
    DMA1_Channel2->CNDTR = 14; 
	DMA1_Channel2->CMAR = (uint32_t)(emguart->dataThread[emguart->currReadBufer]);
    DMA1_Channel2->CCR |= DMA_CCR_EN; 
}

void changeCurrRead(EMGuart* emguart)
{
	uint8_t buf = emguart->currReadBufer;
	emguart->currReadBufer = emguart->currWriteBufer;
	emguart->currWriteBufer = buf;
}