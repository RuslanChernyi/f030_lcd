################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/i2c/i2c_driver.c \
../Core/Src/i2c/i2c_manager.c \
../Core/Src/i2c/i2c_queue.c 

OBJS += \
./Core/Src/i2c/i2c_driver.o \
./Core/Src/i2c/i2c_manager.o \
./Core/Src/i2c/i2c_queue.o 

C_DEPS += \
./Core/Src/i2c/i2c_driver.d \
./Core/Src/i2c/i2c_manager.d \
./Core/Src/i2c/i2c_queue.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/i2c/%.o Core/Src/i2c/%.su Core/Src/i2c/%.cyclo: ../Core/Src/i2c/%.c Core/Src/i2c/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F030x8 -c -I../Core/Inc -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/OLED1306" -I../Drivers/STM32F0xx_HAL_Driver/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Drivers/unit_test" -I"C:/Users/UGK/Desktop/Programms/LCD_I2C/Core/Inc/fsm" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-i2c

clean-Core-2f-Src-2f-i2c:
	-$(RM) ./Core/Src/i2c/i2c_driver.cyclo ./Core/Src/i2c/i2c_driver.d ./Core/Src/i2c/i2c_driver.o ./Core/Src/i2c/i2c_driver.su ./Core/Src/i2c/i2c_manager.cyclo ./Core/Src/i2c/i2c_manager.d ./Core/Src/i2c/i2c_manager.o ./Core/Src/i2c/i2c_manager.su ./Core/Src/i2c/i2c_queue.cyclo ./Core/Src/i2c/i2c_queue.d ./Core/Src/i2c/i2c_queue.o ./Core/Src/i2c/i2c_queue.su

.PHONY: clean-Core-2f-Src-2f-i2c

