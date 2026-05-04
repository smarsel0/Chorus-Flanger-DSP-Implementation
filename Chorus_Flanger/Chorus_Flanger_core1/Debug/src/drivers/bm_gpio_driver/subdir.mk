################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
C:/Users/acustica/Desktop/Salva_Mar/Chorus_Flanger/drivers/bm_gpio_driver/bm_gpio.c 

SRC_OBJS += \
./src/drivers/bm_gpio_driver/bm_gpio.doj 

C_DEPS += \
./src/drivers/bm_gpio_driver/bm_gpio.d 


# Each subdirectory must supply rules for building sources it contributes
src/drivers/bm_gpio_driver/bm_gpio.doj: C:/Users/acustica/Desktop/Salva_Mar/Chorus_Flanger/drivers/bm_gpio_driver/bm_gpio.c
	@echo 'Building file: $<'
	@echo 'Invoking: CrossCore SHARC C/C++ Compiler'
	cc21k -c -file-attr ProjectName="Chorus_Flanger_core1" -proc ADSP-SC589 -flags-compiler --no_wrap_diagnostics -si-revision 1.0 -g -DCORE1 -D_DEBUG @includes-23b9120dd0e8e7a799e4ec1c188624e1.txt -structs-do-not-overlap -no-const-strings -no-multiline -warn-protos -double-size-32 -char-size-8 -swc -gnu-style-dependencies -MD -Mo "src/drivers/bm_gpio_driver/bm_gpio.d" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


