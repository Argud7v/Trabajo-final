#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/estructuras.h"
#include "../include/clientes.h"
#include "../include/utilidades.h"
#include "../include/atencion.h"


Cola *cola_crear(void) {

    Cola *cola = (Cola *)malloc(sizeof(Cola));
    if (cola != NULL) {
        cola->primer_cliente = NULL;
        cola->ultimo_cliente = NULL;
        cola->contador_turnos = 0;
    }
    return cola;
   
}

int agregar_cliente_a_cola(Cola *cola, Cliente *cliente)
{
    if (cola == NULL || cliente == NULL) {
        return 0; // Error: cola o cliente nulo
    }

    if (cliente->activo == 0) {
        return 0; // Error: cliente inactivo
    }

    Cliente_cola *nuevo_cliente = (Cliente_cola *)malloc(sizeof(Cliente_cola));
    if (nuevo_cliente == NULL) {
        return 0; // Error: no hay memoria
    }


    if (cola->ultimo_cliente == NULL) {
        // La cola esta vacia, agregar el primer cliente
        cola->primer_cliente = nuevo_cliente;
        cola->ultimo_cliente = nuevo_cliente;
    } else {
        // Agregar al final de la cola
        cola->ultimo_cliente->siguiente = nuevo_cliente;
        cola->ultimo_cliente = nuevo_cliente;
    }
    cola->contador_turnos++;
    nuevo_cliente->numero_turno = cola->contador_turnos;
    fecha_actual(nuevo_cliente->fecha_turno);
    nuevo_cliente->cliente = cliente;
    nuevo_cliente->siguiente = NULL; // Asegurarse de que el siguiente del nuevo ultimo sea NULL

    return 1; // Exito
}

void encolar_cliente(Abb *arbol_clientes, Cola *cola)
{

    char cedula[11];
    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                 _                _                             |\n");
    printf("  |                |_._  _ _ | _.._ / |o _ .__|_ _                 |\n");
    printf("  |                |_| |(_(_)|(_||  \\_||(/_| ||_(/_                |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (!pedir_cedula("Ingrese la cédula del cliente a encolar: ", cedula)) {
        printf("Operación cancelada.\n");
        return;
    }

    //se busca que el cliente exista en el arbol de clientes y que este activo, si es asi se agrega a la cola
       Cliente *cliente = buscar_cliente(arbol_clientes, cedula);
    if (cliente != NULL) {

        if (cliente->activo == 0) {
            printf("El cliente está inactivo y no puede ser encolado.\n");
        } else if (agregar_cliente_a_cola(cola, cliente) == 1) {
            printf("Cliente encolado correctamente. Turno N. %d\n", cola->contador_turnos);
        } else {
            printf("No se pudo encolar el cliente.\n");
        }
    } else {
        printf("No existe un cliente con esa cédula.\n");
    }

}

void consultar_siguiente_turno(const Cola *cola)
{
    if (cola == NULL || cola->primer_cliente == NULL) {
        printf("No hay clientes en la cola.\n");
        return;
    }

    Cliente *cliente = cola->primer_cliente->cliente;
    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |               __                    ___                        |\n");
    printf("  |              (_ o _    o _ .__|_ _   |   ._._  _               |\n");
    printf("  |              __)|(_||_||(/_| ||_(/_  ||_|| | |(_)              |\n");
    printf("  |                   _|                                           |\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("Turno N. %d   Fecha: %s\n", cola->primer_cliente->numero_turno,
           cola->primer_cliente->fecha_turno);
    cliente_mostrar(cliente);
}


void mostrar_cola(const Cola *cola)
{
    if (cola == NULL || cola->primer_cliente == NULL) {
        printf("No hay clientes en la cola.\n");
        return;
    }

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                _                _                              |\n");
    printf("  |               /  _ | _.  _| _  / |o _ .__|_ _  _               |\n");
    printf("  |               \\_(_)|(_| (_|(/_ \\_||(/_| ||_(/__>               |\n");
    printf("  +----------------------------------------------------------------+\n");
    Cliente_cola *actual = cola->primer_cliente;
    while (actual != NULL) {
        printf("Turno N. %d   Fecha: %s\n", actual->numero_turno, actual->fecha_turno);
        cliente_mostrar(actual->cliente);
        actual = actual->siguiente;
    }
}

/* Saca de la cola todos los turnos de un cliente (se usa antes de eliminarlo) */
void quitar_cliente_de_cola(Cola *cola, const Cliente *cliente)
{
    Cliente_cola *actual;
    Cliente_cola *anterior = NULL;

    if (cola == NULL || cliente == NULL) {
        return;
    }

    actual = cola->primer_cliente;
    while (actual != NULL) {
        Cliente_cola *siguiente = actual->siguiente;
        if (actual->cliente == cliente) {
            if (anterior == NULL) {
                cola->primer_cliente = siguiente;
            } else {
                anterior->siguiente = siguiente;
            }
            if (cola->ultimo_cliente == actual) {
                cola->ultimo_cliente = anterior;
            }
            free(actual);
        } else {
            anterior = actual;
        }
        actual = siguiente;
    }
}

/* Saca al primer cliente de la cola y lo devuelve (NULL si la cola esta vacia) */
Cliente *atender_primer_cliente(Cola *cola)
{
    Cliente_cola *primero;
    Cliente *cliente;

    if (cola == NULL || cola->primer_cliente == NULL) {
        return NULL;
    }
    primero = cola->primer_cliente;
    cliente = primero->cliente;
    cola->primer_cliente = primero->siguiente;
    if (cola->primer_cliente == NULL) {
        cola->ultimo_cliente = NULL;
    }
    free(primero);
    return cliente;
}

void liberar_cola(Cola *cola)
{
    if (cola == NULL) {
        return;
    }

    Cliente_cola *actual = cola->primer_cliente;
    while (actual != NULL) {
        Cliente_cola *siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }
    free(cola);
}