#define _CRT_SECURE_NO_WARNINGS

#include <stdlib.h>
#include <string.h>
#include "estructuras.h"
#include "clientes.h"
#include "utilidades.h"
#include "atencion.h"


Cola *cola_crear(void)
{
    Cola *cola = (Cola *)malloc(sizeof(Cola));
    if (cola != NULL) {
        cola->primer_cliente = NULL;
        cola->ultimo_cliente = NULL;
    }
    return cola;
}


