# STM32F103C8T6: Bare-Metal vs. FreeRTOS Timing & Jitter Benchmark

Empirical microsecond-level comparison of interrupt latency, context-switch overhead, and timing jitter on an **STM32F103C8T6 (Blue Pill)** using direct register-level C vs. FreeRTOS.

## Hardware & Tools
- **MCU:** STM32F103C8T6 (ARM Cortex-M3, 72 MHz)
- **Programmer:** ST-Link V2
- **Measurement:** 24 MHz 8-Channel Logic Analyzer (PulseView)
- **Toolchain:** ARM GNU Toolchain, Make, OpenOCD, VS Code / STM32CubeIDE
- **RTOS:** FreeRTOS Kernel v11.3.3

## Repository Structure
- `Core/` — Application source, headers, and `FreeRTOSConfig.h`
- `Drivers/` — STM32F1xx HAL and CMSIS drivers
- `FreeRTOS/` — FreeRTOS kernel source files
- `F1_BareMetal_Benchmark.ioc` — STM32CubeMX hardware configuration
- `Makefile` & `*.ld` / `*.s` — Build script, linker scripts, and startup assembly

## Current Setup & Methodology
- Measuring GPIO toggle timing and interrupt response jitter under idle and multi-task load conditions.
- Comparing deterministic bare-metal ISR execution against FreeRTOS task scheduling.

## Results *(Work in Progress)*

| Metric | Bare-Metal (Register) | FreeRTOS |
|---|---|---|
| Interrupt Latency (µs) | *TBD* | *TBD* |
| Timing Jitter (µs) | *TBD* | *TBD* |

## Wiring & Waveforms
<img width="1272" height="799" alt="STM32F1_FreeRTOS_2s_Cycle_Jitter(1)" src="https://github.com/user-attachments/assets/2f070910-b8c7-4238-8ded-5555437ee9f7" />
<img width="514" height="445" alt="stm32_setup" src="https://github.com/user-attachments/assets/ab010e0e-4182-4d34-83d0-183a39c79ccb" />
