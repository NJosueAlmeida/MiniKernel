#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include "sync.h"

queue_t ready_queue;; //Creamos la cola de procesos listos

// Función para inicializar la cola
void queue_init(queue_t *q) {
    q->front = NULL;
    q->back = NULL;
}

// Función para agregar un proceso a la cola
void queue_push(queue_t *q, pcb_t pcb) {

    node_t *new_node = (node_t *)malloc(sizeof(node_t)); // Creamos un nuevo nodo

    new_node->pcb = pcb; //Guardamos el proceso en el nodo
    new_node->next = NULL; // El siguiente del nuevo nodo es NULL

    if (q->back== NULL) { // Si la cola está vacía
        q->front = new_node;
        q->back = new_node;
    } else { // Si la cola no está vacía
        q->back->next = new_node; // El siguiente del último proceso apunta al nuevo proceso
        q->back = new_node; // El nuevo proceso se convierte en el último proceso
    }
}

// Función para sacar un proceso de la cola
pcb_t queue_pop(queue_t *q) {
   
   node_t *temp = q->front; // Guardamos el nodo del frente de la cola
   pcb_t pcb = temp->pcb; // Guardamos el proceso del nodo del frente de

    q->front = q->front->next; // El siguiente del nodo del frente se convierte en el nuevo nodo del frente

    if (q->front == NULL) { // Si la cola queda vacía después de sacar el proceso
        q->back = NULL; // El último proceso también se convierte en NULL
    }

    free(temp); // Liberamos la memoria del nodo que se sacó de la cola
    return pcb; // Devolvemos el proceso que se sacó de la cola
}