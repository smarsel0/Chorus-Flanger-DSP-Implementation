#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "signal_generator.h"
#include <time.h>

float* generateSineWave(float frequency, float sampleRate, int numSamples) {
    float *signal = (float *)malloc(numSamples * sizeof(float)); //Creacion de un vecto r con memoria dinamica mediante malloc

    //Comprobamos si se ha podido reservar memoria para el vector de la señal
    if(signal == NULL){
        printf("No se ha podido reservar espacio de memoria para la señal!\n");
        exit(1);
    }
    else{
        for(int i = 0; i < numSamples; i++) {
            signal[i] = sin(2 * M_PI * frequency * i / sampleRate); //Generacion de señal sinusoidal 
        }
    }
    
    return signal;
}

float* generateWhiteNoise(int numSamples) {
    float *signal = (float *)malloc(numSamples * sizeof(float));
    if (signal == NULL) {
        printf("No se pudo reservar espacio para la señal de ruido blanco.\n");
        exit(1);
    }

    for (int i = 0; i < numSamples; i++) {
        // Genera un valor aleatorio entre -1 y 1
        signal[i] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
    }

    return signal;
}

