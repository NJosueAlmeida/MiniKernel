#ifndef METRICS_H
#define METRICS_H

#include "pcb.h"

// Variables globales para métricas del sistema
extern int total_processes; // Contador de procesos creados
extern float total_waiting; // Contador de procesos en espera
extern float total_turnaround_time; // Suma total del tiempo de vida de los procesos

void metrics_add(pcb_t pcb, int current_time); // Función para agregar métricas de un proceso al finalizar su ejecución

void metrics_print(); // Función para imprimir las métricas del sistema 

#endif