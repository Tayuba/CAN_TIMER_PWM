################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32F4xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include Core/Inc/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.elf \

MAP_FILES += \
MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.list \


# All Target
all: main-build

# Main-build Target
main-build: MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.elf secondary-outputs

# Tool invocations
MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.elf MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.map: $(OBJS) $(USER_OBJS) C:\improveBooks\CAN_TIMER_PWM\MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL\STM32F446RETX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m4 -T"C:\improveBooks\CAN_TIMER_PWM\MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL\STM32F446RETX_FLASH.ld" --specs=nosys.specs -Wl,-Map="MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.map" -Wl,--gc-sections -static -u_printf_float --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.elf MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.list MASTERING_STM_TIMER_OUTPUT_CAPTURE_PWM_LED_BRIGHT_CONTROL.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
