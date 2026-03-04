/*
 * LCD.c
 *
 *  Created on: 27 лют. 2026 р.
 *      Author: UGK
 */
#include "main.h"
#include "lcd.h"

#define ENABLE_PIN (1 << 0)
#define BUSY_FLAG (1 << 7)

uint8_t gBusyFlag = 0;
void lcd_write_string(char * string);
//uint32_t read_from_screen(uint8_t * buff);

void lcd_write_inst(uint8_t inst);
void lcd_write_byte(uint8_t byte);

uint8_t lcd_read_busy_flag(void);

void lcd_micro_delay(uint32_t delay_time);
void lcd_mili_delay(uint32_t delay_time);

void initialize_lcd_screen(void)
{
	initialize_extender();
	lcd_mili_delay(5);
	lcd_write_inst(DATA_LENGTH_8BIT+FONT_5X8+DISPLAY_2LINE);
	lcd_write_inst(DISPLAY_ON_CURSOR_OFF);
	lcd_write_inst(INCREMENT_CURSOR);
	lcd_write_inst(CLEAR_SCREEN);
	//lcd_write_inst(SHIFT_DISPLAY_RIGHT);
	lcd_write_inst(FORCE_CURSOR_TO_BEGINNING_1LINE);
	lcd_write_inst(DISPLAY_ON_CURSOR_BLINKING);
	lcd_write_string("Hello World. My name is Ruslan! Nice to meet you");
	lcd_write_inst(RETURN_HOME);
//	for (int i = (sizeof("Nice to meet you")/sizeof(char) - 2); i >= 0; i--)
//	{
//		lcd_write_inst(SHIFT_FULL_DISPLAY_LEFT);
//	}
}

uint8_t lcd_read_busy_flag(void)
{
	uint8_t flag = 0;
	ext_write_B(LCD_READ + LCD_INSTRUCTION + ENABLE_PIN);
	lcd_micro_delay(30);
	ext_read_A(BUSY_FLAG, &flag);
	ext_write_B(LCD_WRITE + LCD_INSTRUCTION);
	return flag;
}

void lcd_write_inst(uint8_t inst)
{

	lcd_wait_while_busy();
	ext_write_B(LCD_WRITE + LCD_INSTRUCTION + ENABLE_PIN);
	ext_write_A(inst);
	lcd_micro_delay(30);
	ext_write_B(LCD_WRITE + LCD_INSTRUCTION);
	GPIOC->ODR ^= GPIO_ODR_13;
}
void lcd_write_byte(uint8_t byte)
{

	lcd_wait_while_busy();
	ext_write_B(LCD_WRITE + LCD_DATA + ENABLE_PIN);
	ext_write_A(byte);
	ext_write_B(LCD_WRITE + LCD_DATA);
	lcd_micro_delay(30);
	ext_write_B(LCD_WRITE + LCD_INSTRUCTION);
	GPIOC->ODR ^= GPIO_ODR_13;
}
void lcd_write_string(char * string)
{
	for (int i = 0; string[i] != '\0'; i++)
	{
		if(i == 16)
		{
			lcd_write_inst(FORCE_CURSOR_TO_BEGINNING_2LINE);
		}
		lcd_write_byte(string[i]);
	}
}
uint32_t lcd_wait_while_busy(void)
{
	gBusyFlag = lcd_read_busy_flag();
	while((gBusyFlag & BUSY_FLAG) != 0 )
	{	asm("nop");
		gBusyFlag = lcd_read_busy_flag();
	}
	return gBusyFlag;
}
void lcd_micro_delay(uint32_t delay_time)
{
	uint32_t lStamp = TIM6->CNT;//gDelay_count;
	uint32_t overflow_safety_counter = 0;
	while(((lStamp - TIM6->CNT) <= delay_time) && (overflow_safety_counter <= delay_time))
	{
		asm("nop");
		overflow_safety_counter++;
	}
	return;
}
void lcd_mili_delay(uint32_t delay_time)
{
	gDelay_count = 0;
	while(gDelay_count <= delay_time)
	{
		asm("nop");
	}

}
