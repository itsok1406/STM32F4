################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FREERTOS_SOURCE/croutine.c \
../FREERTOS_SOURCE/event_groups.c \
../FREERTOS_SOURCE/list.c \
../FREERTOS_SOURCE/queue.c \
../FREERTOS_SOURCE/stream_buffer.c \
../FREERTOS_SOURCE/tasks.c \
../FREERTOS_SOURCE/timers.c 

OBJS += \
./FREERTOS_SOURCE/croutine.o \
./FREERTOS_SOURCE/event_groups.o \
./FREERTOS_SOURCE/list.o \
./FREERTOS_SOURCE/queue.o \
./FREERTOS_SOURCE/stream_buffer.o \
./FREERTOS_SOURCE/tasks.o \
./FREERTOS_SOURCE/timers.o 

C_DEPS += \
./FREERTOS_SOURCE/croutine.d \
./FREERTOS_SOURCE/event_groups.d \
./FREERTOS_SOURCE/list.d \
./FREERTOS_SOURCE/queue.d \
./FREERTOS_SOURCE/stream_buffer.d \
./FREERTOS_SOURCE/tasks.d \
./FREERTOS_SOURCE/timers.d 


# Each subdirectory must supply rules for building sources it contributes
FREERTOS_SOURCE/%.o FREERTOS_SOURCE/%.su FREERTOS_SOURCE/%.cyclo: ../FREERTOS_SOURCE/%.c FREERTOS_SOURCE/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F405xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/HQO1COB/Desktop/stm32_proj/rtos/FREERTOS_SOURCE" -I"C:/Users/HQO1COB/Desktop/stm32_proj/rtos/FREERTOS_SOURCE/include" -I"C:/Users/HQO1COB/Desktop/stm32_proj/rtos/FREERTOS_SOURCE/portable/GCC/ARM_CM4F" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FREERTOS_SOURCE

clean-FREERTOS_SOURCE:
	-$(RM) ./FREERTOS_SOURCE/croutine.cyclo ./FREERTOS_SOURCE/croutine.d ./FREERTOS_SOURCE/croutine.o ./FREERTOS_SOURCE/croutine.su ./FREERTOS_SOURCE/event_groups.cyclo ./FREERTOS_SOURCE/event_groups.d ./FREERTOS_SOURCE/event_groups.o ./FREERTOS_SOURCE/event_groups.su ./FREERTOS_SOURCE/list.cyclo ./FREERTOS_SOURCE/list.d ./FREERTOS_SOURCE/list.o ./FREERTOS_SOURCE/list.su ./FREERTOS_SOURCE/queue.cyclo ./FREERTOS_SOURCE/queue.d ./FREERTOS_SOURCE/queue.o ./FREERTOS_SOURCE/queue.su ./FREERTOS_SOURCE/stream_buffer.cyclo ./FREERTOS_SOURCE/stream_buffer.d ./FREERTOS_SOURCE/stream_buffer.o ./FREERTOS_SOURCE/stream_buffer.su ./FREERTOS_SOURCE/tasks.cyclo ./FREERTOS_SOURCE/tasks.d ./FREERTOS_SOURCE/tasks.o ./FREERTOS_SOURCE/tasks.su ./FREERTOS_SOURCE/timers.cyclo ./FREERTOS_SOURCE/timers.d ./FREERTOS_SOURCE/timers.o ./FREERTOS_SOURCE/timers.su

.PHONY: clean-FREERTOS_SOURCE

