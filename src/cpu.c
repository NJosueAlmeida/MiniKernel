#include  "queue.h"
#include "metrics.h"
#include <stdio.h>
#include "sync.h"
#include <unistd.h>
#include <pthread.h>

extern int system_time; // Traemos el reloj global del main
extern int procesos_terminados; // Traemos el contador de terminados del main

void* cpu_thread(void*arg){
    int cpu_id = (int)(long)arg; // Obtenemos el ID de la CPU a partir del argumento

    while (active) { // Bucle infinito para que la CPU siga ejecutándose
        pcb_t current_process; // Variable para almacenar el proceso actual que se va a ejecutar
        int has_process = 0; // Variable para indicar si hay un proceso listo para ejecutar

        //Sección crítica para acceder a la cola de procesos listos
        pthread_mutex_lock(&mutex); // Bloqueamos el mutex para acceder a la cola de procesos listos
        while (ready_queue.front == NULL && active) { // Si no hay procesos listos, esperamos a que haya uno
            pthread_cond_wait(&cond, &mutex); // Esperamos a que se señalice que hay un nuevo proceso listo
        }

        if (!active && ready_queue.front == NULL) { // Si el sistema ya no está activo y no hay procesos listos, salimos del bucle
            pthread_mutex_unlock(&mutex);
            break;
        }

       if(ready_queue.front != NULL) { // Si hay un proceso listo para ejecutar
            current_process = queue_pop(&ready_queue); // Sacamos el proceso de la cola de procesos listos
            has_process = 1; // Indicamos que hay un proceso listo para ejecutar
        }
        pthread_mutex_unlock(&mutex); // Desbloqueamos el mutex

        if (has_process) { // Si hay un proceso listo para ejecutar
            current_process.state = RUNNING; // Cambiamos el estado del proceso a RUNNING
            printf("CPU %d ejecutando proceso PID %d con ráfaga de %d segundos\n", cpu_id, current_process.pid, current_process.burst_time);
            
            int run_time = (current_process.remaining_time >2)? 2 : current_process.remaining_time; // El tiempo de ejecución es el mínimo entre el tiempo restante del proceso y el quantum de 2 segundos
            sleep(run_time); // Simulamos la ejecución del proceso durante el tiempo de ejecución

            current_process.remaining_time -= run_time; // Restamos el tiempo de ejecución al tiempo restante del proceso

            if(current_process.remaining_time == 0){
                current_process.state = TERMINATED; // Si el tiempo restante del proceso es 0, cambiamos su estado a TERMINATED
                
                pthread_mutex_lock(&mutex);
                procesos_terminados++; // Incrementamos el contador seguro
                pthread_mutex_unlock(&mutex);
                
                metrics_add(current_process, system_time); // Agregamos las métricas del proceso que terminó
            }else{
                current_process.state = READY; // Si el proceso no ha terminado, cambiamos su estado a READY
                printf("CPU %d ha ejecutado el proceso PID %d por %d segundos, tiempo restante: %d segundos\n", cpu_id, current_process.pid, run_time, current_process.remaining_time);

                pthread_mutex_lock(&mutex); // Bloqueamos el mutex para acceder a la cola de procesos listos
                queue_push(&ready_queue, current_process); // Volvemos a agregar el proceso a
                pthread_mutex_unlock(&mutex); // Desbloqueamos el mutex
            }
            
            // Separador simple al final del turno de procesamiento
            printf("--------------------------------------------------\n");
        }

    }

    printf("CPU %d hilo terminado su ejecución \n", cpu_id);
    return NULL; // Retornamos NULL al finalizar la ejecución del hilo de la CPU
}