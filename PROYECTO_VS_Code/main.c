
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>
#include "flanger.h"
#include "chorus.h"

//La frecuencia de muestreo (SAMPLE_RATE) en el laboratorio es de 48000 Hz en vez de 44100
#define SAMPLE_RATE 44100

// Descomentar uno de los siguientes para elegir el efecto que se ejecutará:
#define USE_FLANGER
//#define USE_CHORUS

int main() {
    // Definimos variables para los efectos
#ifdef USE_FLANGER
    Flanger flanger;
    // Inicializamos el efecto Flanger
    float depth_ms = 1.5f;      // ms
    float rate = 0.5f;          // Hz
    float feedback = 0.2f;      // [0.0-1.0]
    float baseDelay_ms = 5.0f;  // ms
    float wetMix = 0.5f;        // [0.0-1.0]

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

    // Abrir el archivo de audio .wav
    SF_INFO sfinfo;
    SNDFILE *audioFile = sf_open("./señales_entrada/dry_guitar.wav", SFM_READ, &sfinfo);
    if (!audioFile) {
        printf("Error al abrir el archivo de audio.\n");
        return -1;
    }

    // Verificar que la frecuencia de muestreo sea compatible
    if (sfinfo.samplerate != SAMPLE_RATE) {
        printf("El archivo de audio no tiene la frecuencia de muestreo correcta.\n");
        return -1;
    }

    // Obtener el número total de muestras en el archivo
    int totalSamples = (int)sfinfo.frames;

    // Buffer para almacenar las muestras de audio
    float *inputSignal = (float *)malloc(totalSamples * sizeof(float));
    float *outputSignal = (float *)malloc(totalSamples * sizeof(float));

    if (!inputSignal || !outputSignal) {
        printf("Error al asignar memoria para las muestras de audio.\n");
        return -1;
    }

    // Leer las muestras del archivo de audio
    sf_read_float(audioFile, inputSignal, totalSamples);

    // Procesamos las muestras y las guardamos en los archivos
    for (int i = 0; i < totalSamples; ++i) {
        float t = (float)i / SAMPLE_RATE;  // Tiempo en segundos

#ifdef USE_FLANGER
        // Procesar la señal a través del flanger
        outputSignal[i] = processFlanger(&flanger, inputSignal[i]);
#elif defined USE_CHORUS
        // Procesar la señal a través del chorus
        outputSignal[i] = processChorus(&chorus, inputSignal[i]);
#endif

        // Guardar las señales en los archivos correspondientes
        fprintf(inputFile, "%f %f\n", t, inputSignal[i]);    // Señal de entrada
        fprintf(outputFile, "%f %f\n", t, outputSignal[i]);  // Señal procesada
    }

    // Cerramos los archivos
    fclose(inputFile);
    fclose(outputFile);
    sf_close(audioFile);

    // Liberar memoria asignada para las muestras de audio
    free(inputSignal);
    free(outputSignal);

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