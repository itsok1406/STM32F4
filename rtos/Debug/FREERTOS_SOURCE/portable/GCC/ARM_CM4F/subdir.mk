################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.c 

OBJS += \
./FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.o 

C_DEPS += \
./FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.d 


# Each subdirectory must supply rules for building sources it contributes
FREERTOS_SOURCE/portable/GCC/ARM_CM4F/%.o FREERTOS_SOURCE/portable/GCC/ARM_CM4F/%.su FREERTOS_SOURCE/portable/GCC/ARM_CM4F/%.cyclo: ../FREERTOS_SOURCE/portable/GCC/ARM_CM4F/%.c FREERTOS_SOURCE/portable/GCC/ARM_CM4F/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F405xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/HQO1COB/Desktop/stm32_proj/rtos/FREERTOS_SOURCE" -I"C:/Users/HQO1COB/Desktop/stm32_proj/rtos/FREERTOS_SOURCE/include" -I"C:/Users/HQO1COB/Desktop/stm32_proj/rtos/FREERTOS_SOURCE/portable/GCC/ARM_CM4F" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FREERTOS_SOURCE-2f-portable-2f-GCC-2f-ARM_CM4F

clean-FREERTOS_SOURCE-2f-portable-2f-GCC-2f-ARM_CM4F:
	-$(RM) ./FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.cyclo ./FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.d ./FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.o ./FREERTOS_SOURCE/portable/GCC/ARM_CM4F/port.su

.PHONY: clean-FREERTOS_SOURCE-2f-portable-2f-GCC-2f-ARM_CM4F

