################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../App/Core/Src/gpio.c \
../App/Core/Src/i2c.c \
../App/Core/Src/main.c \
../App/Core/Src/rtc.c \
../App/Core/Src/stm32f1xx_hal_msp.c \
../App/Core/Src/stm32f1xx_it.c \
../App/Core/Src/syscalls.c \
../App/Core/Src/sysmem.c \
../App/Core/Src/system_stm32f1xx.c \
../App/Core/Src/tim.c \
../App/Core/Src/usart.c 

OBJS += \
./App/Core/Src/gpio.o \
./App/Core/Src/i2c.o \
./App/Core/Src/main.o \
./App/Core/Src/rtc.o \
./App/Core/Src/stm32f1xx_hal_msp.o \
./App/Core/Src/stm32f1xx_it.o \
./App/Core/Src/syscalls.o \
./App/Core/Src/sysmem.o \
./App/Core/Src/system_stm32f1xx.o \
./App/Core/Src/tim.o \
./App/Core/Src/usart.o 

C_DEPS += \
./App/Core/Src/gpio.d \
./App/Core/Src/i2c.d \
./App/Core/Src/main.d \
./App/Core/Src/rtc.d \
./App/Core/Src/stm32f1xx_hal_msp.d \
./App/Core/Src/stm32f1xx_it.d \
./App/Core/Src/syscalls.d \
./App/Core/Src/sysmem.d \
./App/Core/Src/system_stm32f1xx.d \
./App/Core/Src/tim.d \
./App/Core/Src/usart.d 


# Each subdirectory must supply rules for building sources it contributes
App/Core/Src/%.o App/Core/Src/%.su App/Core/Src/%.cyclo: ../App/Core/Src/%.c App/Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../App/Inc -I../Lib/Inc -I../App/Core/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-App-2f-Core-2f-Src

clean-App-2f-Core-2f-Src:
	-$(RM) ./App/Core/Src/gpio.cyclo ./App/Core/Src/gpio.d ./App/Core/Src/gpio.o ./App/Core/Src/gpio.su ./App/Core/Src/i2c.cyclo ./App/Core/Src/i2c.d ./App/Core/Src/i2c.o ./App/Core/Src/i2c.su ./App/Core/Src/main.cyclo ./App/Core/Src/main.d ./App/Core/Src/main.o ./App/Core/Src/main.su ./App/Core/Src/rtc.cyclo ./App/Core/Src/rtc.d ./App/Core/Src/rtc.o ./App/Core/Src/rtc.su ./App/Core/Src/stm32f1xx_hal_msp.cyclo ./App/Core/Src/stm32f1xx_hal_msp.d ./App/Core/Src/stm32f1xx_hal_msp.o ./App/Core/Src/stm32f1xx_hal_msp.su ./App/Core/Src/stm32f1xx_it.cyclo ./App/Core/Src/stm32f1xx_it.d ./App/Core/Src/stm32f1xx_it.o ./App/Core/Src/stm32f1xx_it.su ./App/Core/Src/syscalls.cyclo ./App/Core/Src/syscalls.d ./App/Core/Src/syscalls.o ./App/Core/Src/syscalls.su ./App/Core/Src/sysmem.cyclo ./App/Core/Src/sysmem.d ./App/Core/Src/sysmem.o ./App/Core/Src/sysmem.su ./App/Core/Src/system_stm32f1xx.cyclo ./App/Core/Src/system_stm32f1xx.d ./App/Core/Src/system_stm32f1xx.o ./App/Core/Src/system_stm32f1xx.su ./App/Core/Src/tim.cyclo ./App/Core/Src/tim.d ./App/Core/Src/tim.o ./App/Core/Src/tim.su ./App/Core/Src/usart.cyclo ./App/Core/Src/usart.d ./App/Core/Src/usart.o ./App/Core/Src/usart.su

.PHONY: clean-App-2f-Core-2f-Src

