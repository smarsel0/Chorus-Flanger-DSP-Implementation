#ifndef CHORUS_H
#define CHORUS_H

#ifdef __cplusplus   // Si estamos en un fichero C++ esta linea de codigo se ejecutara de lo contrario se ignorará
extern "C" {        // No cambies los nombres de las funciones
#endif

// Definición de la estructura Chorus
typedef struct {
    float *buffer;       // Buffer circular para almacenar muestras
    int bufferSize;      // Tamaño del buffer
    int writeIndex;      // Índice de escritura actual en el buffer
    float rate;          // Frecuencia del LFO (Hz)
    float depth;         // Profundidad del retardo (en ms)
    float sampleRate;    // Frecuencia de muestreo (Hz)
    float phase1;        // Fase actual del LFO
    float phase2;        // Fase actual del LFO
    int baseDelay;       // Retardo base (en muestras)
    int maxDelay;        // Retardo máximo (en muestras)
    float feedback;      // Cantidad de realimentación
    float wetMix;        // Parámetro para mezcla wet/dry
} Chorus;

// Funciones del Chorus
void initChorus(Chorus *chorus, float depth_ms, float rate, float feedback, float sampleRate, float baseDelay_ms, float wetMix);
float processChorus(Chorus *chorus, float input);
void freeChorus(Chorus *chorus);

#ifdef __cplusplus   // Si estamos en un fichero C++ esta linea de codigo se ejecutara de lo contrario se ignorará
                     /*Cuando escribes código en C++ (en un archivo .cpp), el compilador modifica los nombres de las funciones de manera interna.
                     Esto se llama name mangling y sirve para permitir características como la sobrecarga de funciones (tener varias funciones 
                     con el mismo nombre, pero diferentes parámetros).  */
} //Cerramos el extern "C"{
#endif

#endif // CHORUS_H
