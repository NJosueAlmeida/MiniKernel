#ifndef PCB_H
#define PCB_H


//Definimos los estados posibles de un proceso
 
typedef enum{
    READY,  //Esta preparado para la ejecucion
    RUNNING, //Esta siendo ejecutado
    TERMINATED //Ha terminado su ejecucion
} state_t; //Definimos la estructura del PCB 

//Process Control Block
//Guarda los datos necesarios para la gestión de un proceso en el sistema operativo
typedef struct{
    int pid; //Identificador del proceso
    int burst_time; //Tiempo de ráfaga del proceso, el tiempo requerido en la CPU
    state_t state; //Estado del proceso
    int priority; //Prioridad del proceso
    int arrival_time; //Tiempo de llegada del proceso 
    int remaining_time; //Tiempo restante para la ejecución del proceso
} pcb_t;

#endif