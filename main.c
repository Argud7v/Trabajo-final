/*
 * main.c
 * Menu principal del sistema de gestion de la farmacia.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "estructuras.h"
#include "clientes.h"
#include "menus.h"
#include "utilidades.h"

int main(void)
{
    Abb *clientes;
    int opcion;

    configurar_consola();

    clientes = abb_crear(cliente_comparar, cliente_liberar);
    if (clientes == NULL) {
        printf("No se pudo iniciar el sistema (sin memoria).\n");
        return 1;
    }

    do {
        printf("\n===== FARMACIA =====\n");
        printf("1. Clientes\n");
        printf("2. Medicamentos (en construcción)\n");
        printf("3. Atención al cliente y ventas (en construcción)\n");
        printf("4. Estadísticas de ventas e inventario (en construcción)\n");
        printf("0. Salir\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                menu_clientes(clientes);
                break;
            case 2:
                printf("Este módulo todavía no está disponible.\n"); // Medicamentos
                pausar();
                break;
             case 3:
                printf("Este módulo todavía no está disponible.\n"); // Atención al cliente y ventas
                pausar();
                break;
             case 4:
                printf("Este módulo todavía no está disponible.\n"); // Estadísticas de ventas e inventario
                pausar();
                break;
            case 0:
                printf("Saliendo del sistema...\n");
                break;
            default:
                printf("Opción no válida.\n");
        }
    } while (opcion != 0);

    abb_liberar(clientes);
    return 0;
}
