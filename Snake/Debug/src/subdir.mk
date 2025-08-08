################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Snake_Game.c \
../src/Snake_userInterface.c \
../src/linked_list.c \
../src/main.c 

C_DEPS += \
./src/Snake_Game.d \
./src/Snake_userInterface.d \
./src/linked_list.d \
./src/main.d 

OBJS += \
./src/Snake_Game.o \
./src/Snake_userInterface.o \
./src/linked_list.o \
./src/main.o 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C Compiler'
	gcc -I"/home/gterrell/Área de trabalho/C_studies/Games/Snake/header" -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src

clean-src:
	-$(RM) ./src/Snake_Game.d ./src/Snake_Game.o ./src/Snake_userInterface.d ./src/Snake_userInterface.o ./src/linked_list.d ./src/linked_list.o ./src/main.d ./src/main.o

.PHONY: clean-src

