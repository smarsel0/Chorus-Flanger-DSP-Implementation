// flanger.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "flanger.h"

#define M_PI		3.14159265358979323846
#define GAIN_FF_B 0.5  // Ganancia aplicada al feedforward y blend


void initFlanger(Flanger *flg, float depth_ms, float rate, float feedback, float sampleRate, float baseDelay_ms, float wetMix) {
    // Asignar parámetros
    flg->depth = depth_ms;
    flg->rate = rate;
    flg->feedback = feedback;
    flg->sampleRate = sampleRate;
    flg->wetMix = wetMix;

    // Convertir tiempos a muestras con precisión flotante
    flg->baseDelay = baseDelay_ms * sampleRate / 1000.0f;
    float depth_samples = depth_ms * sampleRate / 1000.0f;
    flg->maxDelay = flg->baseDelay + depth_samples;

    // Tamaño del buffer con margen para interpolación
    flg->bufferSize = (int)ceilf(flg->maxDelay) + 2;  // +2 por seguridad
    flg->writeIndex = 0;
    flg->phase = 0.0f;

    // Reservar memoria para el buffer
    flg->buffer = (float *)calloc(flg->bufferSize, sizeof(float));
    if (!flg->buffer) {
        printf("Error al asignar memoria al buffer!\n");
        exit(1);
    }
}

float generateLFO(Flanger *flg) {
    // LFO sinusoidal con rango [0, 1]
    float lfo = 0.5f * (sinf(2 * M_PI * flg->phase) + 1.0f);
    flg->phase += flg->rate / flg->sampleRate;
    
    if (flg->phase >= 1.0f) {
        flg->phase -= 1.0f;
    }
    
    return lfo;
}

float processFlanger(Flanger *flg, float input) {
    if (flg->depth <= 0.0f) return input;

    // Calcular retardo dinámico usando LFO
    float lfo = generateLFO(flg);
    float delay_samples = flg->baseDelay + lfo * (flg->depth * flg->sampleRate / 1000.0f);

    // Asegurar límites del buffer
    if (delay_samples > flg->maxDelay) delay_samples = flg->maxDelay;
    if (delay_samples < 0) delay_samples = 0;

    // Calcular índices para interpolación
    float readPos = flg->writeIndex - delay_samples;
    if (readPos < 0) readPos += flg->bufferSize;

    int readIndex1 = (int)readPos;
    int readIndex2 = (readIndex1 + 1) % flg->bufferSize;
    float frac = readPos - readIndex1;

    // Interpolación lineal
    float delayed = (1.0f - frac) * flg->buffer[readIndex1] + frac * flg->buffer[readIndex2];

    // Mezcla wet/dry
    float output = ((1.0f - flg->wetMix) * input + flg->wetMix * delayed) * GAIN_FF_B;

    // Actualizar buffer con feedback
    flg->buffer[flg->writeIndex] = input + delayed * flg->feedback;
    flg->writeIndex = (flg->writeIndex + 1) % flg->bufferSize;

    //Devolvemos el comb filter
    //return delayed;

    // Devolvemos la señal de entrada sumada a la señal retrasada y modilada por el LFO
    return output;

}

void freeFlanger(Flanger *flg) {
    free(flg->buffer);
}
