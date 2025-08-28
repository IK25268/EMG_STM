#include "emg.h"
#include "stm32f0xx.h"

static EMGuart emguart;

void led_init(void);
void clock_init(void);
void adc_init(void);
void dma_init(void);
void uart_init(void);
void tim_init(void);

void DMA1_Channel1_IRQHandler(void);
void DMA1_Channel2_3_IRQHandler(void);
void USART1_IRQHandler(void);

void led_init(void)
{
	GPIOC->MODER &= ~(GPIO_MODER_MODER6|GPIO_MODER_MODER7|
  GPIO_MODER_MODER8|GPIO_MODER_MODER9);
  GPIOC->MODER |= GPIO_MODER_MODER6_0|GPIO_MODER_MODER7_0|
  GPIO_MODER_MODER8_0|GPIO_MODER_MODER9_0;
	
	GPIOC->BSRR |= GPIO_BSRR_BS_8 ;
}

void clock_init(void)
{
 if ((RCC->CFGR & RCC_CFGR_SWS) == RCC_CFGR_SWS_PLL)
 {          
  RCC->CFGR &= (uint32_t) (~RCC_CFGR_SW); 
	while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI)
	{}
 }
 RCC->CR &= (uint32_t)(~RCC_CR_PLLON);      
while((RCC->CR & RCC_CR_PLLRDY) != 0)
 {}
 RCC->CFGR = RCC->CFGR & (~RCC_CFGR_PLLMUL) | (RCC_CFGR_PLLMUL6);
 RCC->CR |= RCC_CR_PLLON;
 while((RCC->CR & RCC_CR_PLLRDY) == 0)
 {}
 RCC->CFGR |= (uint32_t) (RCC_CFGR_SW_PLL);
 while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
 {}
}

void adc_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN; 
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;
	GPIOA->MODER |= GPIO_MODER_MODER1; //PA1 - ADC IN 1
	GPIOA->MODER |= GPIO_MODER_MODER2; //PA2 - ADC IN 2
	GPIOA->MODER |= GPIO_MODER_MODER3; //PA3 - ADC IN 3
	GPIOA->MODER |= GPIO_MODER_MODER4; //PA4 - ADC IN 4
	GPIOA->MODER |= GPIO_MODER_MODER5; //PA5 - ADC IN 5
	GPIOA->MODER |= GPIO_MODER_MODER6; //PA6 - ADC IN 6
	GPIOA->MODER |= GPIO_MODER_MODER7; //PA7 - ADC IN 7
	GPIOA->MODER |= GPIO_MODER_MODER8; //PA8 - ADC IN 8

	if ((ADC1->CR & ADC_CR_ADEN) != 0) 
	{
		ADC1->CR |= ADC_CR_ADDIS;
	}
	while ((ADC1->CR & ADC_CR_ADEN) != 0)
	{}
			 
		ADC1->CFGR2 |= ADC_CFGR2_CKMODE_0;
        ADC1->CFGR1 |= ADC_CFGR1_OVRMOD  ;
		ADC1->CFGR1 &= ~ADC_CFGR1_RES ;
		ADC1->CFGR1 &= ~ADC_CFGR1_CONT;  
        ADC1->CFGR1 &=  ADC_CFGR1_DISCEN ;
		ADC1->CFGR1 |= ADC_CFGR1_EXTEN_0 | ADC_CFGR1_EXTSEL_2; 
			 		 
	ADC1->CR |= ADC_CR_ADCAL;
	while ((ADC1->CR & ADC_CR_ADCAL) != 0) 
	{}
	//ADC1->CR |= ADC_CR_ADEN;
  //while (!(ADC1->ISR & ADC_ISR_ADRDY))
	//{}		 
	ADC1->CFGR1 |= ADC_CFGR1_DMAEN;
  ADC1->CFGR1 |=ADC_CFGR1_DMACFG;

	ADC1->CHSELR |= ADC_CHSELR_CHSEL1;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL2;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL3;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL4;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL5;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL6;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL7;
	ADC1->CHSELR |= ADC_CHSELR_CHSEL8;

}

void uart_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	GPIOA->AFR[1] |= 1 << 4 * (9-8);
	GPIOA->AFR[1] |= 1 << 4 * (10-8);
	GPIOA->MODER &= ~(GPIO_MODER_MODER10);
	GPIOA->MODER &= ~(GPIO_MODER_MODER9);
	GPIOA->MODER |= GPIO_MODER_MODER9_1;
	GPIOA->MODER |= GPIO_MODER_MODER10_1;
	USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE | USART_CR1_RXNEIE ;
	USART1->CR3 |= USART_CR3_DMAT;
  USART1->BRR = 24000000 / 300000; 
	NVIC_EnableIRQ(USART1_IRQn);
	USART1->RDR;
}

void dma_init(void)
{
	RCC->AHBENR |= RCC_AHBENR_DMAEN;
	DMA1_Channel1->CCR |= DMA_CCR_CIRC; 
	DMA1_Channel1->CCR |= DMA_CCR_TCIE;
	DMA1_Channel1->CCR |= DMA_CCR_MINC;
	DMA1_Channel1->CCR |= DMA_CCR_PSIZE_0;
	DMA1_Channel1->CCR |= DMA_CCR_MSIZE_0;
	DMA1_Channel1->CNDTR = 8;
	DMA1_Channel1->CPAR = (uint32_t)(&ADC1->DR);
	DMA1_Channel1->CMAR = (uint32_t)((emguart.ADCDMA));
	DMA1_Channel1->CCR |= DMA_CCR_EN;
	NVIC_EnableIRQ(DMA1_Channel1_IRQn);
	
	DMA1_Channel2->CCR |= DMA_CCR_DIR;
	DMA1_Channel2->CCR |= DMA_CCR_TCIE;
	DMA1_Channel2->CCR |= DMA_CCR_MINC;
	DMA1_Channel2->CCR |= DMA_CCR_PSIZE_0;
	DMA1_Channel2->CCR |= DMA_CCR_MSIZE_0;
	DMA1_Channel2->CCR &=~ DMA_CCR_CIRC;
	NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);
}

void tim_init(void)
{
  RCC->APB2ENR |= RCC_APB2ENR_TIM15EN;
  TIM15->PSC = 120 - 1;    
  TIM15->ARR = 100 - 1;       
	TIM15->CR2 |= TIM_CR2_MMS_1; 
	TIM15->CR1 |= TIM_CR1_CEN; 
}

void DMA1_Channel1_IRQHandler(void)
{
	if (DMA1->ISR & DMA_ISR_TCIF1)
	{
		DMA1->IFCR = DMA_IFCR_CTCIF1;
		 
		uint16_t sum1 = 0, sum2 = 0;
		uint8_t i_uart = 0;
		uint8_t i_dma = 0;
		for (uint8_t i = 0; i < 4; i++)
		{
				emguart.dataThread[emguart.currWriteBufer][i_uart] = (uint8_t)(emguart.ADCDMA[i_dma]);
			
				sum1 = (sum1 + (uint8_t)(emguart.dataThread[emguart.currWriteBufer][i_uart])) % 255;
        sum2 = (sum2 + sum1) % 255;	
			
				i_uart++;
				emguart.dataThread[emguart.currWriteBufer][i_uart] = (uint8_t)( emguart.ADCDMA[i_dma] >> 8 );
				i_dma++;
				emguart.dataThread[emguart.currWriteBufer][i_uart] = emguart.dataThread[emguart.currWriteBufer][i_uart] | (uint8_t)(emguart.ADCDMA[i_dma] << 4);
			
				sum1 = (sum1 + (uint8_t)(emguart.dataThread[emguart.currWriteBufer][i_uart])) % 255;
        sum2 = (sum2 + sum1) % 255;	
			
				i_uart++;
				emguart.dataThread[emguart.currWriteBufer][i_uart] =  (uint8_t)(emguart.ADCDMA[i_dma] >> 4);
			
				sum1 = (sum1 + (uint8_t)(emguart.dataThread[emguart.currWriteBufer][i_uart])) % 255;
        sum2 = (sum2 + sum1) % 255;	
			
				i_uart++;
				i_dma++;
		}
		
	      uint16_t check = (sum2 << 8) | sum1;
				//uint16_t check = 3645;
        emguart.dataThread[emguart.currWriteBufer][12] = (uint8_t)check;
        emguart.dataThread[emguart.currWriteBufer][13] = (uint8_t)( check >> 8 );
	
		changeCurrRead(&emguart);
		startTransmit(&emguart);
	}
}

void DMA1_Channel2_3_IRQHandler(void)
{
		if (DMA1->ISR & DMA_ISR_TCIF2) { 
        DMA1->IFCR |= DMA_IFCR_CTCIF2; 
        DMA1_Channel2->CCR &= ~DMA_CCR_EN;
			
    }
}

void USART1_IRQHandler()
{
	if (USART1->ISR & USART_ISR_RXNE)
	{
		uint16_t in = USART1->RDR;
		if (in == 0x55) //start
		{
			ADC1->CR = 0;
			ADC1->CR |= ADC_CR_ADEN;
			while (!(ADC1->ISR & ADC_ISR_ADRDY))
			{}	
			ADC1->CR |= ADC_CR_ADSTART;
				
			GPIOC->BSRR = GPIO_BSRR_BR_8;
			GPIOC->BSRR = GPIO_BSRR_BS_9;
		}
		if (in == 0x33) //stop
		{
			ADC1->CR |= ADC_CR_ADSTP;
			while (ADC1->CR & ADC_CR_ADSTP)
			{}	
			while (ADC1->CR & ADC_CR_ADSTART)
			{}	
			ADC1->CR |= ADC_CR_ADDIS;
			while (ADC1->CR & ADC_CR_ADDIS)
			{}

			GPIOC->BSRR = GPIO_BSRR_BS_8;
			GPIOC->BSRR = GPIO_BSRR_BR_9;
		}
		
		if (in == 0x22) //restart
		{
			GPIOC->BSRR = GPIO_BSRR_BS_7;
			
			ADC1->CR |= ADC_CR_ADSTP;
			while (ADC1->CR & ADC_CR_ADSTP)
			{}	
			while (ADC1->CR & ADC_CR_ADSTART)
			{}	
			ADC1->CR |= ADC_CR_ADDIS;
			while (ADC1->CR & ADC_CR_ADDIS)
			{}
				
			ADC1->CR = 0;
			ADC1->CR |= ADC_CR_ADEN;
			while (!(ADC1->ISR & ADC_ISR_ADRDY))
			{}	
			ADC1->CR |= ADC_CR_ADSTART;

			GPIOC->BSRR = GPIO_BSRR_BR_7;
			GPIOC->BSRR = GPIO_BSRR_BR_8;
			GPIOC->BSRR = GPIO_BSRR_BS_9;
		}
	}
}

int main(void)
{
	clock_init();
	
  emguart = InitEMGuart();
	
    adc_init();
		dma_init();
    uart_init();
    tim_init();
		led_init();
	
	
	uint8_t i = 0;
    while (1)
    {
        i = 0;
    }
}