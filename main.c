#include "stm32f411xe.h"

#define GPI0A_EN	(1U<<0)
#define	USARTEN		(1U<<17)
#define SYS_FRQ		16000000
#define APB1_CLK	SYS_FRQ
#define UART_BaudRate 1152000
#define CR1_TE		(1U<<3)
#define UART_EN		(1U<<13)
#define SR_TXE		(1U<<17)

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphCLK, uint32_t BaudRate);
static uint16_t compute_uart_div(uint32_t PeriphCLK,uint32_t Baudrate);
void uart2_write(int ch);
void uart2_tx_init(void);

int main(void){

	uart2_tx_init();
	while(1){
	uart2_write('Y');
	}

}

void uart2_write(int ch){
	while((!USART2->SR & SR_TXE)){}
	USART2->DR = (ch & 0xFF);
}
void uart2_tx_init(void){
	/******Configure uart gpio pin******/
	/*Enable clock access to gpioa*/
	RCC->AHB1ENR |= GPIOA_EN;
	/*Set PA2 mode to alternate function*/
	GPIOA->MODER &= ~(1U<<4);
	GPIOA->MODER |=  (1U<<5);
	/*Set PA2 alternate function to AF07*/
	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &= ~(1U<<11);

	/*****Configure uart module********/
	/*Enable clock access to uart2*/
	RCC->APB1ENR |= USARTEN;
	/*Configure baudrate*/
	uart_set_baudrate(USART2,APB1_CLK,UART_BaudRate);
	/*Configure the transfer direction*/
	USART2->CR1 = CR1_TE;
	/*Enable uart module*/
	USART2->CR1 |= UART_EN;

}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphCLK, uint32_t BaudRate){
	USARTx ->BRR = compute_uart_div(PeriphCLK,BaudRate);
}

static uint16_t compute_uart_div(uint32_t PeriphCLK,uint32_t Baudrate){
	return((PeriphCLK+(Baudrate/2U))/Baudrate);
}
