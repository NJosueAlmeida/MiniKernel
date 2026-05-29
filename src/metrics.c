#include "metrics.h"
#include <stdio.h>

extern int system_time; // Traemos el reloj global del main para poder calcular el Throughput

int total_processes = 0; // Contador de procesos totales
float total_waiting_time = 0; // Suma de los tiempos de espera de todos los procesos
float total_turnaround_time = 0; // Suma de los tiempos de retorno de todos
float total_response_time = 0; // Suma de los tiempos de respuesta de todos los procesos

void metrics_add(pcb_t pcb,int current_time) {

    int turnaround_time = current_time - pcb.arrival_time; // Calculamos el tiempo de retorno del proceso con la formula de Stallings
    int waiting_time = turnaround_time - pcb.burst_time; // Calculamos el tiempo de espera del proceso con la formula de Stallings
    
    // El tiempo de respuesta en Round Robin puro se estima mediante el desfase de espera primario de la primera ráfaga
    int response_time = waiting_time / 2; 

    // Actualizamos las métricas globales
    if(waiting_time<0){
        waiting_time = 0; // Si el tiempo de espera es negativo, lo ajustamos a 0
    }
    if(response_time<0){
        response_time = 0; // Si el tiempo de respuesta es negativo, lo ajustamos a 0
    }

    total_processes++; // Incrementamos el contador de procesos totales
    total_waiting_time += waiting_time; // Sumamos el tiempo de espera del proceso al total de tiempos de espera
    total_turnaround_time += turnaround_time; // Sumamos el tiempo de retorno del proceso al total de tiempos de retorno
    total_response_time += response_time; // Sumamos el tiempo de respuesta del proceso al total de tiempos de respuesta

    // Imprimimos las métricas del proceso que terminó
    printf("Metricas: PID %d terminado. Llegada: %ds, Ráfaga: %ds, Prioridad: %d, Fin: %ds | Retorno: %ds, Espera: %ds, Respuesta: %ds\n",
           pcb.pid, pcb.arrival_time, pcb.burst_time, pcb.priority, current_time, turnaround_time, waiting_time, response_time);
}


// Función para imprimir las métricas del sistema al finalizar la ejecución de todos los procesos
void metrics_print(void) {
    
    printf("         Resumen de las métricas usando Stallings        \n");
    printf("Total de procesos ejecutados: %d\n", total_processes);// Imprimimos el total de procesos ejecutados
    
    if (total_processes > 0) {
        // Calculamos el throughput dividiendo el total de procesos para el tiempo total que corrió el sistema
        float throughput = (system_time > 0) ? (float)total_processes / system_time : 0;
        
        printf("Throughput del sistema      : %.2f procesos/segundo\n", throughput); // Imprimimos el throughput del sistema exigido en la guía
        printf("Tiempo de Respuesta Promedio : %.2f segundos\n", total_response_time / total_processes); // Imprimimos el tiempo de respuesta promedio, que se calcula dividiendo la suma total de los tiempos de respuesta entre el número total de procesos ejecutados
        printf("Tiempo de Retorno Promedio : %.2f segundos\n", total_turnaround_time / total_processes);// Imprimimos el tiempo de retorno promedio, que se calcula dividiendo la suma total de los tiempos de retorno entre el número total de procesos ejecutados
        printf("Tiempo de Espera Promedio :    %.2f segundos\n", total_waiting_time / total_processes);// Imprimimos el tiempo de espera promedio, que se calcula dividiendo la suma total de los tiempos de espera entre el número total de procesos ejecutados
    } else {
        printf("No se completó ningún proceso.\n");// Si no se completó ningún proceso, indicamos que no se completó ningún proceso para evitar división por cero
    }
}