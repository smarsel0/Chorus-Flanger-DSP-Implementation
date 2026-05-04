################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/faust/samFaustDSP.cpp 

SRC_OBJS += \
./src/faust/samFaustDSP.doj 

CPP_DEPS += \
./src/faust/samFaustDSP.d 


# Each subdirectory must supply rules for building sources it contributes
src/faust/samFaustDSP.doj: ../src/faust/samFaustDSP.cpp
	@echo 'Building file: $<'
	@echo 'Invoking: CrossCore SHARC C/C++ Compiler'
	cc21k -c -file-attr ProjectName="Chorus_Flanger_core1" -proc ADSP-SC589 -flags-compiler --no_wrap_diagnostics -si-revision 1.0 -O -Ov100 -g -DCORE1 -D_DEBUG @includes-23b9120dd0e8e7a799e4ec1c188624e1.txt -structs-do-not-overlap -no-const-strings -no-multiline -w -double-size-32 -char-size-8 -swc -gnu-style-dependencies -MD -Mo "src/faust/samFaustDSP.d" -c++ -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


