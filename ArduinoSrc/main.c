#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>

//write char over UART
static int uart_putchar(char c, FILE *stream){
	
	while(!(UCSR0A & (1<<UDRE0)));	//busy loop
	UDR0 = c;
	
	return 0;
}

//get char over UART (currently not needed)
static int uart_getchar(FILE *stream){
	if(UCSR0A & (1<<RXC0)) return UDR0;
	return _FDEV_EOF;
}


void error_out() {
		while(1) {
			_delay_ms(500);
		}
}

#define M_STATE 0b01
#define CLK_DEL 1

void clock_cycs(uint16_t num) {
	for(uint16_t i = 0; i < num; i++) {
		PORTH |= 1 << PH4;
		PORTB |= 1 << PB6;
		_delay_us(CLK_DEL);
		PORTH &= ~(1 << PH4);
		PORTB &= ~(1 << PB6);
		_delay_us(CLK_DEL);
	}
}

/*uint32_t iseed1 = 12345;
uint32_t iseed2 = 67890;

int32_t RNG_next(){
	uint32_t k,iz;
	
	k = iseed1 / 53668ULL;
	iseed1 = 40014ULL * (iseed1 - k * 53668ULL) - k * 12211ULL;
	
	k = iseed2 / 52774ULL;
	iseed2 = 40692ULL * (iseed2 - k * 52774ULL) - k * 3791ULL;
	
	iz = iseed1 - iseed2;
	return iz;
}*/

const uint16_t pgm[] PROGMEM = {
	0x0000,0x01a0,0x0012,0x01a0,0x0011,0x01a0,0x0010,0x0000,0x01af,0x0036,0x026b,0x00ef,0x006f,0x01d9,0x02eb,
	0x00ef,0x006f,0x01d9,0x0246,0x004c,0x02c6,0x0000,0x00ef,0x006f,0x0307,0x01a0,0x00a0,0x01a0,0x00a1,0x0000,0x0000,
	0x0000,0x0000,0x0000,0x0231,0x00ec,0x0118,0x00a0,0x0194,0x00a0,0x0230,0x0118,0x00a1,0x0194,0x00a1,0x0120,0x00a0,
	0x031d,0x012b,0x00a1,0x031d,0x0010,
};
const uint32_t pgm_len = 52;

int main(void){
	//Configure UART (115200)
	UBRR0H = 0;
	UBRR0L = 17;
	UCSR0A = (1 << U2X0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
	UCSR0B = (1 << TXEN0) | (1 << RXEN0);
	
	//Define stream for printf
	{
		static FILE uart_str = FDEV_SETUP_STREAM(uart_putchar, uart_getchar, _FDEV_SETUP_RW);
		stdout = stderr = &uart_str;
	}
	_delay_ms(1);
	//0: I4
	//1 - 4: A0 - A3
	//5 - 7: I0 - I2
	DDRK = 0b11100001;
	PORTK = 0;
	//0: I3
	//1: unused
	//2 - 6: I5 - I9
	//7: unused
	DDRF = 0x7D;
	PORTF = 0;
	//0: RXD
	//1: TXD
	DDRE = 0b00000010;
	//0: CEb
	//1: OEb
	//4: CLKIN2
	DDRH = 0b00010011;
	PORTH = 3;
	//0: M1b
	//1: M0b
	DDRD = 0b00000011;
	PORTD = 3;
	//4: RESET
	DDRE = 0b00010000;
	PORTE = 16;
	//0 - 4: D0A - D4A
	//5 - 7: D5 - D7
	DDRA = 0;
	PORTA = 0;
	//0 - 4: D0B - D4B
	DDRC = 0;
	PORTC = 0;
	//6: CLKIN
	DDRB = 0b01000000;
	PORTB = 0;
	//5: TESTb
	DDRG = 0b00100000;
	PORTG = 1 << PG5;
	
	DDRL = 0;
	PORTL = 0;
	
	clock_cycs(16);
	printf("RESET!\r\n");
	
	/*while(1) {
		if(UCSR0A & (1<<RXC0)) {
			if(UDR0 == 'a') break;
		}
	}*/
	printf("BEGIN!\r\n");
	
	PORTG &= ~(1 << PG5);
	PORTD &= ~3;
	PORTD |= M_STATE;
	
	//PORTD |= RNG_next() & 3;
	//PORTH &= ~3;
	//PORTH |= RNG_next() & 3;
	//printf("M = %x, CTRL = %x\r\n", PORTD & 3, PORTH & 3);
	
	clock_cycs(32);
	PORTE &= ~(1 << PE4);
	_delay_us(CLK_DEL);
	uint16_t last_addr = 0xFFFF;
	uint16_t dataword = 0;
	
	uint8_t last_clkbit = 0;
	
	//pin58: rising edge trigger
	//pin60: output enable?
	
	PORTK = 0;
	PORTF = 0;
	uint8_t orig1 = DDRK;
	uint8_t orig2 = DDRF;
	uint16_t addr = 0;
	for(uint16_t i = 0;; i++) {
		if(i % 8 == 0) {
			//putchar(13);
			//putchar(10);
		}
		if((i & 1) == 0) {
			//putchar('^');
			PORTH |= 1 << PH4;
			PORTB |= 1 << PB6;
		}else {
			//putchar('v');
			PORTH &= ~(1 << PH4);
			PORTB &= ~(1 << PB6);
		}
		//printf("%02x ", PINL & 1);
		_delay_us(CLK_DEL);
		
		if((PINL & 4) != last_clkbit && last_clkbit == 0) {
			addr = PINK >> 1;
			if((PINF & 1) != 0) addr |= 0x80;
			if((PINK & 1) != 0) addr |= 0x100;
			addr |= ((PINF >> 2) & 0b11111) << 9;
			//putchar('!');
		}
		last_clkbit = PINL & 4;
		//if((clock_cntr & 4) != 0 && (clock_cntr & 2) == 0) putchar('o');
		//if((PINL & 1) != 0) putchar('L');
		//putchar(' ');
		if((PINL & 1) != 0) {
			DDRK = 0;
			DDRF = 0;
			PORTK = 0;
			PORTF = 0;
		}else {
			DDRK = orig1;
			DDRF = orig2;
			
			dataword = addr >= pgm_len ? 0 : pgm_read_word_near(pgm + addr);
			//if(addr == 3) dataword = 0x03FC;
			//else dataword = 0;
			
			PORTK &= ~DDRK;
			PORTF &= ~DDRF;
			PORTK |= (dataword & 7) << 5;
			if((dataword & 8) != 0) PORTF |= 1;
			if((dataword & 16) != 0) PORTK |= 1;
			PORTF |= ((dataword >> 5) & 0b11111) << 2;
			
			if(addr != last_addr) {
				if(addr == 7) printf("LOOP\r\n");
				//printf("%02x\r\n", PINA & 0x0F);
				//printf("%02x_%02x = %03x\r\n", addr >> 8, addr & 0xFF, dataword);
			}
			last_addr = addr;
		}
	}
	while(1);
}
