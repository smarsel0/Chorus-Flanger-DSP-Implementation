################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
C:/Users/acustica/Desktop/Salva_Mar/Chorus_Flanger/drivers/bm_event_logging_driver/bm_event_logging.c 

SRC_OBJS += \
./src/drivers/bm_event_logging_driver/bm_event_logging.doj 

C_DEPS += \
./src/drivers/bm_event_logging_driver/bm_event_logging.d 


# Each subdirectory must supply rules for building sources it contributes
src/drivers/bm_event_logging_driver/bm_event_logging.doj: C:/Users/acustica/Desktop/Salva_Mar/Chorus_Flanger/drivers/bm_event_logging_driver/bm_event_logging.c
	@echo 'Building file: $<'
	@echo 'Invoking: CrossCore SHARC C/C++ Compiler'
	cc21k -c -file-attr ProjectName="Chorus_Flanger_core2" -proc ADSP-SC589 -flags-compiler --no_wrap_diagnostics -si-revision 1.0 -g -DCORE2 -D_DEBUG @includes-e6e0a65ed095560aee95a500210ef7cd.txt -structs-do-not-overlap -no-const-strings -no-multiline -warn-protos -double-size-32 -char-size-8 -swc -gnu-style-dependencies -MD -Mo "src/drivers/bm_event_logging_driver/bm_event_logging.d" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


