// chorus.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "chorus.h"

#define M_PI		3.14159265358979323846
#define GAIN_FF 0.707f  // Ganancia aplicada al feedforward

void initChorus(Chorus *chorus, float depth_ms, float rate, float feedback, float sampleRate, float baseDelay_ms, float wetMix) {
    chorus->depth = depth_ms;
    chorus->rate = rate;
    chorus->feedback = feedback;
    chorus->sampleRate = sampleRate;
    chorus->wetMix = wetMix;

    // Convertir tiempos (ms) a muestras
    chorus->baseDelay = (int)(baseDelay_ms * sampleRate / 1000.0f);
    int depthSamples = (int)(depth_ms * sampleRate / 1000.0f);
    chorus->maxDelay = chorus->baseDelay + depthSamples;

    // Definir el tamaño del buffer
    chorus->bufferSize = chorus->maxDelay + 1;
    chorus->writeIndex = 0;
    chorus->phase1 = 0.0f;
    chorus->phase2 = 0.5f;  // Segunda fase desfasada 180°

    // Reservar memoria para el buffer
    chorus->buffer = (float *)calloc(chorus->bufferSize, sizeof(float));
    if (!chorus->buffer) {
        printf("Error al asignar memoria al buffer!\n");
        exit(1);
    }
}

float generateLFO_Chorus(Chorus *chorus, float *phase) {
    float lfo = 0.5f * (sinf(2 * M_PI * (*phase)) + 1.0f);
    *phase += chorus->rate / chorus->sampleRate;

    if (*phase >= 1.0f) {
        *phase -= 1.0f;
    }

    return lfo;
}

float processChorus(Chorus *chorus, float input) {
    // Generar dos LFOs con diferentes fases
    float lfo1 = generateLFO_Chorus(chorus, &chorus->phase1);
    float lfo2 = generateLFO_Chorus(chorus, &chorus->phase2);

    // Calcular los retardos variables en muestras
    float depth_samples = chorus->depth * chorus->sampleRate / 1000.0f;
    float delay1_samples = chorus->baseDelay + lfo1 * depth_samples;
    float delay2_samples = chorus->baseDelay + lfo2 * depth_samples;

    // Limitar retardos al tamaño del buffer
    if (delay1_samples >= chorus->bufferSize) delay1_samples = chorus->bufferSize - 1;
    if (delay2_samples >= chorus->bufferSize) delay2_samples = chorus->bufferSize - 1;

    // Leer del buffer con interpolación lineal para cada copia
    int readIndex1 = (chorus->writeIndex - (int)delay1_samples + chorus->bufferSize) % chorus->bufferSize;
    int nextIndex1 = (readIndex1 + 1) % chorus->bufferSize;
    float frac1 = delay1_samples - (int)delay1_samples;
    float delayed1 = chorus->buffer[readIndex1] * (1.0f - frac1) + chorus->buffer[nextIndex1] * frac1;

    int readIndex2 = (chorus->writeIndex - (int)delay2_samples + chorus->bufferSize) % chorus->bufferSize;
    int nextIndex2 = (readIndex2 + 1) % chorus->bufferSize;
    float frac2 = delay2_samples - (int)delay2_samples;
    float delayed2 = chorus->buffer[readIndex2] * (1.0f - frac2) + chorus->buffer[nextIndex2] * frac2;

    // Promedio de las dos copias retardadas y aplicar ganancia
    float delayed = (delayed1 + delayed2) * 0.5f * GAIN_FF;

    // Mezclar señal original con señal retardada
    float output = (1.0f - chorus->wetMix) * input + chorus->wetMix * delayed;

    // Escribir en el buffer la mezcla de entrada y señal retardada con feedback
    chorus->buffer[chorus->writeIndex] = input + delayed * chorus->feedback;
    chorus->writeIndex = (chorus->writeIndex + 1) % chorus->bufferSize;

    return output;
}

void freeChorus(Chorus *chorus) {
    free(chorus->buffer);
}
