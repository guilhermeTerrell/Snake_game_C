################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../linkedListLib/linked_list.c 

C_DEPS += \
./linkedListLib/linked_list.d 

OBJS += \
./linkedListLib/linked_list.o 


# Each subdirectory must supply rules for building sources it contributes
linkedListLib/%.o: ../linkedListLib/%.c linkedListLib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C Compiler'
	gcc -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-linkedListLib

clean-linkedListLib:
	-$(RM) ./linkedListLib/linked_list.d ./linkedListLib/linked_list.o

.PHONY: clean-linkedListLib

