# Audio Effects Implementation: Chorus & Flanger for DSP

Implementation and analysis of **Chorus** and **Flanger** audio effects using C programming for Digital Signal Processors (DSP). This project focuses on real-time signal manipulation through variable modulated delays, efficient memory management, and high-order interpolation.

## 🚀 Technical Overview

The system transforms audio signals using dynamically modulated delays driven by **Low-Frequency Oscillators (LFOs)**.

*   **Modulation Engine**: Uses a sine wave LFO (typically < 20 Hz) to control delay depth and create smooth variations in sound.
*   **Memory Efficiency**: Implements **Circular Buffers** operating as FIFO queues to store past samples without continuous data reallocation.
*   **Signal Integrity**: Employs **linear interpolation** to handle fractional delay times, preventing unwanted artifacts and ensuring high-quality playback.
*   **Modular Design**: Structured into dedicated modules (`chorus.c`, `flanger.c`) for initialization, real-time processing, and efficient memory management.

## 🛠️ System Architecture & Workflow

The development follows a dual-stage workflow for implementation and validation:

1.  **C Implementation**:
    *   Developed for execution in **CrossCore Embedded Studio**.
    *   Capable of processing `.wav` files and generating test signals (white noise, sine waves) via Visual Studio Code.
    *   Algorithms include feedback mechanisms to intensify effects and add resonances.
2.  **MATLAB Analysis**:
    *   Used to visualize processed signals in both time and frequency domains.
    *   Verifies the characteristic **comb filtering** effect of the flanger and the spacious waveform variations of the chorus.

## 📊 Chorus vs. Flanger Comparison

| Parameter | Flanger | Chorus |
| :--- | :--- | :--- |
| **Base Delay** | 0.1 ms - 5 ms | 10 ms - 30 ms |
| **Depth** | 0.1 ms - 3 ms | 3 ms - 10 ms |
| **LFO Frequency** | 0.1 Hz - 5 Hz | 0.1 Hz - 2 Hz |
| **Sound Effect** | Metallic, resonant sweep | Spacious and warm |
| **Interference** | Pronounced comb filtering | Subtle detuning |

## 📂 Project Structure

*   `main.c`: Primary execution file for processing `.wav` audio files.
*   `main_2.c`: Used for working with generated test signals.
*   `chorus.c / flanger.c`: Core logic for effect parameters and algorithms.
*   `señales/`: Contains generated `.txt` data files for MATLAB analysis.
