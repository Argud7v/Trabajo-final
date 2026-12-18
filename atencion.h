
#ifndef ATENCION_H
#define ATENCION_H

#include "estructuras.h"

typedef struct cola_cliente {

    char cedula[11];
    struct ColaCliente *siguiente;
} ColaCliente;





#endif // ATENCION_H