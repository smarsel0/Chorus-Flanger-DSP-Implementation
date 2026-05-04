################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
C:/Users/acustica/Desktop/Salva_Mar/Chorus_Flanger/drivers/bm_adau_driver/bm_adau_device.c 

SRC_OBJS += \
./src/drivers/bm_adau_driver/bm_adau_device.o 

C_DEPS += \
./src/drivers/bm_adau_driver/bm_adau_device.d 


# Each subdirectory must supply rules for building sources it contributes
src/drivers/bm_adau_driver/bm_adau_device.o: C:/Users/acustica/Desktop/Salva_Mar/Chorus_Flanger/drivers/bm_adau_driver/bm_adau_device.c
	@echo 'Building file: $<'
	@echo 'Invoking: CrossCore ARM Bare Metal C Compiler'
	arm-none-eabi-gcc -g -gdwarf-2 -ffunction-sections -fdata-sections -D_DEBUG -DCORE0 @includes-0b5718e92e9fbc31ad90d675897eee1a.txt -Wall -c -mproc=ADSP-SC589 -msi-revision=1.0 -MMD -MP -MF"src/drivers/bm_adau_driver/bm_adau_device.d" -o  "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


