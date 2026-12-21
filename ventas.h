/*
 * ventas.h 
 * Estructura d ventas, y funciones para guardarlos en el pila.
 * El codigo unico es la clave del ABB (identificador unico).
 */

#ifndef VENTAS_H
#define VENTAS_H

#include "estructuras.h"
#include "medicamentos.h"
#include "clientes.h"
#include "atencion.h"

typedef struct Venta
{
    Lista *detalle;  //los medicamentos que va a comprar el cliente, pueden ser mas de uno
    int numero_venta;
    Cliente *cliente_venta;
    char fecha_venta[11]; 
} Venta;

#endif