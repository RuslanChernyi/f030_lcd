################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/OLED1306/ssd1306.c \
../Drivers/OLED1306/ssd1306_fonts.c 

OBJS += \
./Drivers/OLED1306/ssd1306.o \
./Drivers/OLED1306/ssd1306_fonts.o 

C_DEPS += \
./Drivers/OLED1306/ssd1306.d \
./Drivers/OLED1306/ssd1306_fonts.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/OLED1306/%.o Drivers/OLED1306/%.su Drivers/OLED1306/%.cyclo: ../Drivers/OLED1306/%.c Drivers/OLED1306/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F030x8 -c -I../Core/Inc -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/OLED1306" -I../Drivers/STM32F0xx_HAL_Driver/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/unit_test" -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Core/Inc/fsm" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-OLED1306

clean-Drivers-2f-OLED1306:
	-$(RM) ./Drivers/OLED1306/ssd1306.cyclo ./Drivers/OLED1306/ssd1306.d ./Drivers/OLED1306/ssd1306.o ./Drivers/OLED1306/ssd1306.su ./Drivers/OLED1306/ssd1306_fonts.cyclo ./Drivers/OLED1306/ssd1306_fonts.d ./Drivers/OLED1306/ssd1306_fonts.o ./Drivers/OLED1306/ssd1306_fonts.su

.PHONY: clean-Drivers-2f-OLED1306

