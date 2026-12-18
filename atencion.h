
#ifndef ATENCION_H
#define ATENCION_H

#include "estructuras.h"
#include "clientes.h"

typedef struct colaCliente {

    char cedula[11];
    struct colaCliente *siguiente;
} colaCliente;


/* ---------- COLA ---------- */

typedef struct {
    Cliente *primer_cliente;
    Cliente *ultimo_cliente;
} Cola;

Cola *cola_crear(void);

#endif // ATENCION_H