#ifndef QUEUE_H
#define QUEUE_H

#include "pcb.h"

//Definimos la estructura de un nodo para la cola de procesos
typedef struct node{
    pcb_t pcb; //Proceso almacenado en el nodo
    struct node* next; //Puntero al siguiente nodo en la cola
} node_t;

//Definimos la estructura de la cola de procesos
typedef struct{
    node_t* front ; //Puntero al frente de la cola
    node_t* back; //Puntero al final de la cola
} queue_t;

//Variables globales para la cola de procesos
extern queue_t ready_queue; //Cola de procesos listos para ejecutar para todo el sistemaoperativo

void queue_init(queue_t* q); //Inicializa la cola, estableciendo los punteros front y back a NULL
void queue_push(queue_t* q, pcb_t pcb); //Agrega un proceso a la cola, creando un nuevo nodo con el PCB y actualizando los punteros de la cola
pcb_t queue_pop(queue_t* q); //Elimina y devuelve el proceso al frente de la cola, actualizando el puntero front

#endif