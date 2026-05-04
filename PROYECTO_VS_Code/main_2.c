
// main.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "flanger.h"
#include "chorus.h"

//La frecuencia de muestreo (SAMPLE_RATE) en el laboratorio es de 48000 Hz en vez de 44100
#define SAMPLE_RATE 44100
#define MAX_SAMPLES 2*88200  // Número de muestras para 1 segundo

// Descomentar uno de los siguientes para elegir el efecto que se ejecutará:
#define USE_FLANGER
//#define USE_CHORUS

int main() {
    // Definimos variables para los efectos
#ifdef USE_FLANGER
    Flanger flanger;
    // Inicializamos el efecto Flanger
    float depth_ms = 3.5f;      //ms
    float rate = 0.5f;          //Hz
    float feedback = 0.2f;      //
    float baseDelay_ms = 4.0f;  //ms
    float wetMix = 0.6f;        // [0.0-1.0]

    initFlanger(&flanger, depth_ms, rate, feedback, SAMPLE_RATE, baseDelay_ms, wetMix);
#elif defined USE_CHORUS
    Chorus chorus;
    // Inicializamos el efecto Chorus
    float depth_ms = 5.0f;
    float rate = 0.5f;
    float feedback = 0.5f;      // [0.0-1.0]
    float baseDelay_ms = 30.0f;
    float wetMix = 0.7f;        // [0.0-1.0]

    initChorus(&chorus, depth_ms, rate, feedback, SAMPLE_RATE, baseDelay_ms, wetMix);
#endif

    // Archivos para guardar las señales
    FILE *inputFile = fopen("./señales/input_signal.txt", "w");
    FILE *outputFile = fopen("./señales/output_signal.txt", "w");

    if (!inputFile || !outputFile) {
        printf("Error al abrir los archivos para guardar las señales.\n");
        return -1;
    }

    // Procesamos las muestras y las guardamos en los archivos
    for (int i = 0; i < MAX_SAMPLES; ++i) {
        float t = (float)i / SAMPLE_RATE;  // Tiempo en segundos
        float inputSignal = sinf(2 * M_PI * 440 * t);  // Señal de entrada: onda seno de 440 Hz
        float outputSignal;

#ifdef USE_FLANGER
        // Procesar la señal a través del flanger
        outputSignal = processFlanger(&flanger, inputSignal);
#elif defined USE_CHORUS
        // Procesar la señal a través del chorus
        outputSignal = processChorus(&chorus, inputSignal);
#endif

        // Guardar las señales en los archivos correspondientes
        fprintf(inputFile, "%f %f\n", t, inputSignal);    // Señal de entrada
        fprintf(outputFile, "%f %f\n", t, outputSignal);    // Señal procesada
    }

    // Cerramos los archivos
    fclose(inputFile);
    fclose(outputFile);

#ifdef USE_FLANGER
    // Liberar memoria asignada para el efecto flanger
    freeFlanger(&flanger);
#elif defined USE_CHORUS
    // Liberar memoria asignada para el efecto chorus
    freeChorus(&chorus);
#endif

    printf("Archivos generados correctamente: \ninput_signal.txt \noutput_signal.txt\n");

    return 0;
}


