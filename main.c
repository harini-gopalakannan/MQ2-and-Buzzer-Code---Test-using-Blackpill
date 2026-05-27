#include "stm32f4xx.h"

#define ADC1EN (1U<<8)
#define ADC_CH1 (1U<<0)
#define GPIOAEN (1U<<0)
#define ADC_SEQ_LEN_1 0x00
#define CR2_ADON (1U<<0)
#define CR2_SWSTART (1U<<30)
#define SR_EOC (1U<<1)
#define CR2_CONT (1U<<1)

#define BUZZER_PIN     (1U<<5)     // PA5
#define BUZZER_ON()   (GPIOA->BSRR = BUZZER_PIN)
#define BUZZER_OFF()  (GPIOA->BSRR = (BUZZER_PIN << 16))

void pa1_adc_init(void);
void start_conversion(void);
uint32_t adc_read(void);
void buzzer_init(void);

void buzzer_init(void)
{
    /* Enable clock access to GPIOA */
    RCC->AHB1ENR |= GPIOAEN;

    /* Set PA5 as output */
    GPIOA->MODER &= ~(1U<<10);   // clear
    GPIOA->MODER |=  (1U<<10);   // set as output (01)

    /* Optional: push-pull (default) */
}


void pa1_adc_init(void){
	/**Configure the ADC GPIO pin****/
	/*Enable clock access to gpioA*/
	RCC->AHB1ENR|=GPIOAEN;
	/*Set the mode of PA1 to analog*/
	GPIOA->MODER |=(1U<<2);
	GPIOA->MODER |=(1U<<3);
	/*Configure the ADC module*/
	/*Enable clock acces to ADC*/
	RCC->APB2ENR |= ADC1EN;
	/*Configure adc parameters*/
	/*CONVERSION seqn start*/
	ADC1->SQR3 = ADC_CH1;
	/*COnversion seqn length*/
	ADC1->SQR1 = ADC_SEQ_LEN_1;
	/*Enable ADC module*/
	ADC1->CR2 |= CR2_ADON;
}

void start_conversion(void){
	/*Enable continuous conversion*/
	ADC1->CR2 |= CR2_CONT;
	/*Start conversion*/
	ADC1->CR2 |= CR2_SWSTART;
}

uint32_t adc_read(void){
	/*wait for conversion to complete */
	while (!(ADC1->SR & SR_EOC)){}
	/*read converted result*/
	return (ADC1->DR);
}

volatile uint16_t sensor_value;

int main(void)
{

    pa1_adc_init();
	start_conversion();
	buzzer_init();
	while(1)
	{
		sensor_value = adc_read();

	    if(sensor_value > 500)
	    {
	        BUZZER_ON();
	    }
	    else
	    {
	        BUZZER_OFF();
	    }
	        // Put breakpoint here to watch value in debugger
	}
}
