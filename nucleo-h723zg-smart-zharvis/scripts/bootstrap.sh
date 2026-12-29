#!/usr/bin/env bash
set -e

# Скрипт живёт в scripts/, работаем из корня проекта
cd "$(dirname "$0")/.."
ROOT="$(pwd)"
echo "=== Bootstrapping in $ROOT ==="

mkdir -p Drivers/CMSIS Drivers/STM32H7xx_HAL_Driver

if [ ! -d "Drivers/CMSIS/Core" ]; then
    git clone --depth 1 https://github.com/ARM-software/CMSIS_5.git /tmp/cmsis5
    mv /tmp/cmsis5/CMSIS/Core Drivers/CMSIS/Core
    rm -rf /tmp/cmsis5
fi

if [ ! -d "Drivers/CMSIS/Device" ]; then
    git clone --depth 1 https://github.com/STMicroelectronics/cmsis_device_h7.git Drivers/CMSIS/Device
fi

if [ ! -d "Drivers/STM32H7xx_HAL_Driver/Src" ]; then
    git clone --depth 1 https://github.com/STMicroelectronics/stm32h7xx_hal_driver.git Drivers/STM32H7xx_HAL_Driver
fi

echo "=== Done ==="
