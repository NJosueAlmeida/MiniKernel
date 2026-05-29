#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include "sync.h"
#include "metrics.h"
#include <pthread.h>
#include <unistd.h>
#include <time.h>

//Inicializamos las variables para la sincronización de los hilos
int active = 1; // Variable para controlar la ejecución de los hilos
int system_time = 0; // Reloj del sistema
int procesos_terminados = 0; // Contador de procesos que finalizaron por completo
pthread_mutex_t mutex; // Mutex para proteger la variable active y estructuras compartidas
pthread_cond_t cond; // Variable de condición para sincronizar los hilos

void* cpu_thread(void*arg);
void* generator_thread(void*arg); // Declaramos el hilo generador de procesos

int main(void){

    srand(time(NULL)); // Generar números aleatorios

    printf("Iniciando el sistema operativo, MiniKernel con Round Robin \n");
    printf("--------------------------------------------------\n");

    queue_init(&ready_queue); // Inicializamos la cola de procesos listos
    pthread_mutex_init(&mutex, NULL); // Inicializamos el mutex
    pthread_cond_init(&cond, NULL); // Inicializamos la variable de condición

    // Creamos los hilos para la CPU y el generador de procesos
    pthread_t cpu[2];
    pthread_t generator; // Hilo para el generador de procesos

    for (int i = 0; i < 2; i++) {
        int rc = pthread_create(&cpu[i], NULL, cpu_thread, (void*)(long)i); // Creamos un hilo para cada CPU
        
        if (rc != 0) {
            fprintf(stderr, "Error al crear el hilo de la CPU %d. Código: %d\n", i, rc); // Verificamos si hubo un error al crear el hilo
            return 1;
        }
    } 

    // Creamos el hilo generador de procesos independiente
    if (pthread_create(&generator, NULL, generator_thread, NULL) != 0) {
        fprintf(stderr, "Error al crear el hilo generador de procesos.\n");
        return 1;
    }

    printf("Generando procesos \n");
    printf("--------------------------------------------------\n");

    while(1){
        pthread_mutex_lock(&mutex); // Bloqueamos el mutex para acceder a la variable active
        if (procesos_terminados == 7) { // Si todos los procesos han terminado
            pthread_mutex_unlock(&mutex); // Desbloqueamos el mutex
            break;
        }
        pthread_mutex_unlock(&mutex); // Desbloqueamos el mutex y esperamos un segundo antes de volver a verificar
        sleep(1); 
        
        pthread_mutex_lock(&mutex);
        system_time++; // Incrementamos el reloj global del sistema cada segundo
        pthread_mutex_unlock(&mutex);
    }

    sleep(2); // Esperamos un poco antes de finalizar el programa para asegurarnos de que todos los procesos hayan terminado su ejecución 

    pthread_mutex_lock(&mutex); //Bloqueamos el mutex para acceder a la variable active
    active = 0; // Cambiamos el valor de active a 0 para indicar a los hilos de la CPU que deben terminar su ejecución
    pthread_cond_broadcast(&cond); // Señalizamos a todos los hilos de la CPU que deben terminar su ejecución
    pthread_mutex_unlock(&mutex); // Desbloqueamos el mutex

    pthread_join(generator, NULL); // Esperamos a que el hilo generador termine su ejecución
    for(int i = 0; i < 2; i++) {
        pthread_join(cpu[i], NULL); // Esperamos a que los hilos de la CPU terminen su ejecución
    }

    pthread_mutex_destroy(&mutex); // Destruimos el mutex
    pthread_cond_destroy(&cond); // Destruimos la variable de condición

    metrics_print(); // Imprimimos las métricas del sistema

    printf("MiniKernel ha finalizado su ejecución \n");
    return 0;                                                                           
}

// Implementación del hilo generador de procesos
void* generator_thread(void*arg) {
    (void)arg; // Silenciamos de manera segura el warning de parámetro no usado
    int process_count = 0; // Contador de procesos generados

    while (process_count < 7) {
        // 1. Duerme un tiempo aleatorio (por ejemplo, entre 1 y 3 segundos)
        int random_sleep = (rand() % 3) + 1;
        sleep(random_sleep);

        pcb_t new_process;  // Creamos un nuevo proceso
        new_process.pid = process_count + 1; // Asignamos un PID al nuevo proceso
        new_process.burst_time = (rand() % 9 + 1); // Tiempo de ráfaga aleatorio entre 1 y 10 segundos
        new_process.remaining_time = new_process.burst_time; // El tiempo restante es igual al tiempo de ráfaga al inicio
        new_process.priority = rand() % 4; // Prioridad aleatoria entre 0 y 3
        
        pthread_mutex_lock(&mutex); // Bloqueamos el mutex para acceder a variables compartidas
        new_process.arrival_time = system_time; // El tiempo de llegada es el reloj actual del sistema
        new_process.state = READY; // El estado inicial del proceso es READY

        queue_push(&ready_queue, new_process); // Agregamos el nuevo proceso a la cola de procesos listos
        printf("Proceso %d generated: Burst Time = %d, Priority = %d, Arrival Time = %d \n", new_process.pid, new_process.burst_time, new_process.priority, new_process.arrival_time);

        pthread_cond_signal(&cond); // Señalizamos a la CPU que hay un nuevo proceso listo para ejecutar
        pthread_mutex_unlock(&mutex); // Desbloqueamos el mutex

        process_count++; // Incrementamos el contador de procesos generados
    }

    return NULL;
}