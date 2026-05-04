#ifndef SIGNAL_GENERATOR_H
#define SIGNAL_GENERATOR_H

#ifdef __cplusplus   // Si estamos en un fichero C++ esta linea de codigo se ejecutara de lo contrario se ignorará
extern "C" {        // No cambies los nombres de las funciones
#endif

float* generateSineWave(float frequency, float sampleRate, int numSamples);
float* generateWhiteNoise(int numSamples);


#ifdef __cplusplus   // Si estamos en un fichero C++ esta linea de codigo se ejecutara de lo contrario se ignorará
                     /*Cuando escribes código en C++ (en un archivo .cpp), el compilador modifica los nombres de las funciones de manera interna.
                     Esto se llama name mangling y sirve para permitir características como la sobrecarga de funciones (tener varias funciones 
                     con el mismo nombre, pero diferentes parámetros).  */
} //Cerramos el extern "C"{
#endif

#endif //SIGNAL_GENERATOR_H