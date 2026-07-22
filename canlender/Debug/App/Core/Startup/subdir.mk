################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../App/Core/Startup/startup_stm32f103c8tx.s 

OBJS += \
./App/Core/Startup/startup_stm32f103c8tx.o 

S_DEPS += \
./App/Core/Startup/startup_stm32f103c8tx.d 


# Each subdirectory must supply rules for building sources it contributes
App/Core/Startup/%.o: ../App/Core/Startup/%.s App/Core/Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m3 -g3 -DDEBUG -c -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@" "$<"

clean: clean-App-2f-Core-2f-Startup

clean-App-2f-Core-2f-Startup:
	-$(RM) ./App/Core/Startup/startup_stm32f103c8tx.d ./App/Core/Startup/startup_stm32f103c8tx.o

.PHONY: clean-App-2f-Core-2f-Startup

