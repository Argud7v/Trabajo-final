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

void menu_clientes(Abb *arbol)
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
                eliminar_cliente(arbol);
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