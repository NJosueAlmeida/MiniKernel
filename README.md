# Planificador de Procesos Round Robin multiprocesador en C

Estudiante: Nelson Josué Almeida Pozo

## Resumen del Proyecto

Este desarrollo consiste en la emulación de un núcleo básico encargado de la gestión de tareas distribuidas en paralelo. El sistema explota las capacidades de la librería de hilos POSIX para crear procesadores virtuales que consumen procesos de una estructura de datos compartida, aplicando de forma estricta las reglas de asignación de tiempo por Quantum.

## Instrucciones de Uso Técnico

Borrón de binarios y objetos:
make clean

Construcción del ejecutable:
make

Lanzamiento de la simulación:
./minikernel

## Organización del Repositorio

```text
MiniKernel/
├── include/
│   ├── pcb.h
│   ├── queue.h
│   ├── metrics.h
│   └── sync.h
├── src/
│   ├── main.c
│   ├── queue.c
│   ├── cpu.c
│   └── metrics.c
├── tests/
│   └── evidencia.txt
├── Makefile
└── README.md
```

## Modelo de Datos y Estados

### Definición del Bloque de Control (PCB)
Las propiedades y variables de contexto de cada tarea se encapsulan en el siguiente registro:

typedef struct {
    int pid;
    int burst_time;
    int remaining_time;
    int priority;
    int arrival_time;
    int state;
} pcb_t;

### Ciclo de Vida de los Procesos
Espera en Cola = 0
En Procesamiento = 1
Finalizado = 2

## Hilos de Ejecución del Sistema

### Módulo de Carga Asíncrona
Corresponde a un hilo secundario que simula las demandas del sistema operativo. Suspende su ejecución en intervalos aleatorios para luego instanciar tareas con requerimientos de ráfaga y niveles de prioridad variables, ingresándolas directamente en la cola común.

### Núcleos de Procesamiento Paralelo
Representan el hardware del sistema mediante dos hilos activos. Tienen la responsabilidad de extraer elementos de la cola de listos, actualizar la máquina de estados interna, suspenderse simulando el gasto de CPU y aplicar el desalojo por tiempo.

### Mecanismos de Control de Concurrencia
* Mutex: Exclusión mutua que blinda los punteros de la cola dinámica, garantizando que dos procesadores no remuevan el mismo nodo.
* Variables de Condición: Envían señales de reactivación a los hilos de CPU cuando el generador introduce carga, eliminando el consumo innecesario de recursos por espera activa.

## Lógica de Planificación y Resultados

### Parámetros de Round Robin
El tiempo de concesión máximo para cada ráfaga se fijó en 2 segundos. Cualquier proceso que exceda este límite es interrumpido de inmediato, reingresado al final de la estructura FIFO y despojado de la CPU mediante un cambio de contexto.

### Módulo de Validación (Carpeta tests)
La carpeta tests contiene el archivo evidencia.txt, el cual almacena una captura en texto plano de una ejecución real completa del sistema. Sirve como registro histórico para validar la consistencia de los tiempos de llegada, ráfagas, y comprobar que el cálculo de las métricas finales de Stallings sea matemáticamente correcto ante variaciones aleatorias.