clc;
clear;

% Cargar las señales
input_data = load('../señales/input_signal.txt');       % Señal de entrada
output_data = load('../señales/output_signal.txt');     % Señal procesada

% Extraer las columnas (tiempo y señal)
t = input_data(:, 1);               % Tiempo
input_signal = input_data(:, 2);    % Señal de entrada
output_signal = output_data(:, 2);  % Señal procesada

Fs = 44100;  % Frecuencia de muestreo

% Graficar las señales en el tiempo
figure;
subplot(2, 1, 1);
plot(t, input_signal);
title('Señal de Entrada');
xlabel('Tiempo (s)');
ylabel('Amplitud');

subplot(2, 1, 2);
plot(t, output_signal);
title('Señal Procesada con Flanger');
xlabel('Tiempo (s)');
ylabel('Amplitud');

% -------------------------------
% ANÁLISIS EN FRECUENCIA (FFT)
% -------------------------------

N = length(input_signal);  % Número de muestras
f = linspace(0, Fs/2, N/2); % Vector de frecuencias

% Calcular la FFT de cada señal
FFT_input = fft(input_signal);
FFT_output = fft(output_signal);

% Convertir magnitud a dB
FFT_input_dB = 20 * log10(abs(FFT_input(1:N/2)));
FFT_output_dB = 20 * log10(abs(FFT_output(1:N/2)));

% Graficar la respuesta en frecuencia
figure;
subplot(2, 1, 1);
plot(f, FFT_input_dB);
title('Espectro de la Señal de Entrada');
xlabel('Frecuencia (Hz)');
ylabel('Magnitud (dB)');
grid on;

subplot(2, 1, 2);
plot(f, FFT_output_dB);
title('Espectro de la Señal Procesada con Flanger');
xlabel('Frecuencia (Hz)');
ylabel('Magnitud (dB)');
grid on;

% -------------------------------
% REPRODUCIR LAS SEÑALES
% -------------------------------

% Normalizar señales si es necesario
output_signal = output_signal / max(abs(output_signal));  % Normalizar
input_signal = input_signal / max(abs(input_signal));  % Normalizar

% Reproducir la señal procesada (Flanger)
disp('Reproduciendo la señal procesada con el flanger...');
sound(output_signal, Fs);

% Opcional: escuchar la señal original
%sound(input_signal, Fs); 
