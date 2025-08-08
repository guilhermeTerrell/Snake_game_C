################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../SnakeLib/snake.c 

C_DEPS += \
./SnakeLib/snake.d 

OBJS += \
./SnakeLib/snake.o 


# Each subdirectory must supply rules for building sources it contributes
SnakeLib/%.o: ../SnakeLib/%.c SnakeLib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C Compiler'
	gcc -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-SnakeLib

clean-SnakeLib:
	-$(RM) ./SnakeLib/snake.d ./SnakeLib/snake.o

.PHONY: clean-SnakeLib

