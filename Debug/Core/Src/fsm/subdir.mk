################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/fsm/uart_fsm.c 

OBJS += \
./Core/Src/fsm/uart_fsm.o 

C_DEPS += \
./Core/Src/fsm/uart_fsm.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/fsm/%.o Core/Src/fsm/%.su Core/Src/fsm/%.cyclo: ../Core/Src/fsm/%.c Core/Src/fsm/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F030x8 -c -I../Core/Inc -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/OLED1306" -I../Drivers/STM32F0xx_HAL_Driver/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/unit_test" -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Core/Inc/fsm" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-fsm

clean-Core-2f-Src-2f-fsm:
	-$(RM) ./Core/Src/fsm/uart_fsm.cyclo ./Core/Src/fsm/uart_fsm.d ./Core/Src/fsm/uart_fsm.o ./Core/Src/fsm/uart_fsm.su

.PHONY: clean-Core-2f-Src-2f-fsm

