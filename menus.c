/*
 * menus.c
 * Submenu de clientes: solo muestra las opciones y llama a las funciones de clientes.c.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "menus.h"
#include "clientes.h"
#include "utilidades.h"
#include "medicamentos.h"
#include "atencion.h"
#include "ventas.h"


void menu_clientes(Abb *arbol, Cola *cola)
{
    int opcion;

    do {
        printf("\n===== MENÚ CLIENTES =====\n");
        printf("1. Registrar cliente\n");
        printf("2. Consultar cliente\n");
        printf("3. Modificar cliente\n");
        printf("4. Eliminar cliente\n");
        printf("5. Listar clientes\n");
        printf("0. Volver al menú principal\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                registrar_cliente(arbol);
                break;
            case 2:
                consultar_cliente(arbol);
                break;
            case 3:
                modificar_cliente(arbol);
                break;
            case 4:
                eliminar_cliente(arbol, cola);
                break;
            case 5:
                listar_clientes(arbol);
                break;
            case 0:
                break;
            default:
                printf("Opción no válida.\n");
        }

        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}

void menu_medicamentos(Abb *arbol)
{
    int opcion;

    do {
        printf("\n===== MENÚ MEDICAMENTOS =====\n");
        printf("1. Registrar medicamento\n");
        printf("2. Consultar medicamento\n");
        printf("3. Modificar medicamento\n");
        printf("4. Eliminar medicamento\n");
        printf("5. Listar medicamentos\n");
        printf("0. Volver al menú principal\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                registrar_medicamento(arbol);
                break;
            case 2:
                consultar_medicamento(arbol);
                break;
            case 3:
                modificar_medicamento(arbol);
                break;
            case 4:
                eliminar_medicamento(arbol);
                break;
            case 5:
                listar_medicamentos(arbol);
                break;
            case 0:
                break;
            default:
                printf("Opción no válida.\n");
        }

        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}

void menu_atencion_cliente(Abb *arbol_clientes, Abb *arbol_medicamentos, Cola *cola){

    int opcion;
    Cliente *cliente_atendido;

    do {
        printf("\n===== MENÚ ATENCIÓN AL CLIENTE =====\n");
        printf("1. Atender primer cliente de la cola\n");
        printf("2. Encolar nuevo cliente\n");
        printf("3. Consultar el siguiente turno\n");
        printf("4. Mostrar cola de clientes\n");
        printf("0. Volver al menú principal\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                cliente_atendido = atender_primer_cliente(cola);
                if (cliente_atendido == NULL) {
                    printf("No hay clientes en la cola.\n");
                } else {
                    printf("\nAtendiendo a: %s (%s)\n", cliente_atendido->nombre, cliente_atendido->cedula);
                    menu_ventas(arbol_clientes, arbol_medicamentos, cliente_atendido);
                }
                break;
            case 2:
                encolar_cliente(arbol_clientes, cola);
                break;
            case 3:
                consultar_siguiente_turno(cola);
                break;
            case 4:
                mostrar_cola(cola);
                break;
            case 0:
                break;
            default:
                printf("Opción no válida.\n");
        }

        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}

void menu_ventas(Abb *arbol_clientes, Abb *arbol_medicamentos, Cliente *cliente){

    int opcion;

    do {
        printf("\n===== MENÚ DE GESTIÓN DE VENTAS =====\n");
        printf("1. Registrar venta\n");
        printf("2. Consultar ventas\n");
        printf("3. Registrar reserva de inventario\n");
        printf("4. Historial de compras\n");
        printf("0. Volver al menú principal\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                registrar_venta(arbol_medicamentos, cliente);
                break;
            case 2:
                
                break;
            case 3:
                
                break;
            case 4:
                mostrar_historial_cliente(cliente);
                break;
            case 0:
                break;
            default:
                printf("Opción no válida.\n");
        }

        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}
