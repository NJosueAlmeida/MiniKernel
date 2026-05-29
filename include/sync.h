#ifndef SYNC_H
#define SYNC_H

#include <pthread.h>

//Variable global para indicar si la CPU está activa o no
extern int active;

//Usamos un Mutex para porteger el acceso a la variable active y evitar condiciones de carrera
extern pthread_mutex_t mutex;

//Usamos una variable condicion para despertar a la CPU cuando un proceso esté listo para ejecutarse
extern pthread_cond_t cond;

#endif