
#ifndef ATENCION_H
#define ATENCION_H

#include "estructuras.h"
#include "clientes.h"




typedef struct Cliente_cola {
    int numero_turno;
    char fecha_turno[11];   /* formato: dd/mm/aaaa */
    Cliente *cliente;
    struct Cliente_cola *siguiente;
    
} Cliente_cola;


/* ---------- COLA ---------- */

typedef struct Cola {
    Cliente_cola *primer_cliente;
    Cliente_cola *ultimo_cliente;
    int contador_turnos;    /* numero del ultimo turno entregado */
} Cola;


// Funciones para manejar la cola de clientes
Cola *cola_crear(void);
int agregar_cliente_a_cola(Cola *cola, Cliente *cliente);
void encolar_cliente(Abb *arbol_clientes, Cola *cola);
void consultar_siguiente_turno(const Cola *cola);
void mostrar_cola(const Cola *cola);
void quitar_cliente_de_cola(Cola *cola, const Cliente *cliente);
Cliente *atender_primer_cliente(Cola *cola);
void liberar_cola(Cola *cola);


#endif // ATENCION_H