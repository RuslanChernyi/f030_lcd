################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/unit_test/unity.c 

OBJS += \
./Drivers/unit_test/unity.o 

C_DEPS += \
./Drivers/unit_test/unity.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/unit_test/%.o Drivers/unit_test/%.su Drivers/unit_test/%.cyclo: ../Drivers/unit_test/%.c Drivers/unit_test/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F030x8 -c -I../Core/Inc -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/OLED1306" -I../Drivers/STM32F0xx_HAL_Driver/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/unit_test" -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Core/Inc/fsm" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-unit_test

clean-Drivers-2f-unit_test:
	-$(RM) ./Drivers/unit_test/unity.cyclo ./Drivers/unit_test/unity.d ./Drivers/unit_test/unity.o ./Drivers/unit_test/unity.su

.PHONY: clean-Drivers-2f-unit_test

