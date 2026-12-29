/*
 * main.c
 * Menu principal del sistema de gestion de la farmacia.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "../include/estructuras.h"
#include "../include/clientes.h"
#include "../include/menus.h"
#include "../include/utilidades.h"
#include "../include/medicamentos.h"
#include "../include/atencion.h"

int main(void)
{
    Abb *clientes;
    Abb *medicamentos;
    Cola *cola_atencion;
    Lista *proveedores;
    int opcion;
    
    configurar_consola();

    clientes = abb_crear();
    medicamentos = abb_crear();
    cola_atencion = cola_crear();
    proveedores = lista_crear();
    if (clientes == NULL) {
        printf("No se pudo iniciar el sistema (sin memoria).\n");
        return 1;
    }
    if (medicamentos == NULL) {
        printf("No se pudo iniciar el sistema (sin memoria).\n");
        return 1;
    }
    if (cola_atencion == NULL) {
        printf("No se pudo iniciar el sistema (sin memoria).\n");
        return 1;
    }
    if (proveedores == NULL) {
        printf("No se pudo iniciar el sistema (sin memoria).\n");
        return 1;
    }

    do {
        limpiarPantalla();
        printf("\n");
        printf("  +======================================================================================+\n");
        printf("  |                                                                                      |\n");
        printf("  |  ░██████████                                                 ░██████  ░██            |\n");
        printf("  |  ░██                                                        ░██   ░██                |\n");
        printf("  |  ░██         ░██████   ░██░████ ░█████████████   ░██████   ░██        ░██ ░██████    |\n");
        printf("  |  ░█████████       ░██  ░███     ░██   ░██   ░██       ░██  ░██        ░██      ░██   |\n");
        printf("  |  ░██         ░███████  ░██      ░██   ░██   ░██  ░███████  ░██        ░██ ░███████   |\n");
        printf("  |  ░██        ░██   ░██  ░██      ░██   ░██   ░██ ░██   ░██   ░██   ░██ ░██░██   ░██   |\n");
        printf("  |  ░██         ░█████░██ ░██      ░██   ░██   ░██  ░█████░██   ░██████  ░██ ░█████░██  |\n");
        printf("  |                                                                                      |\n");
        printf("  +--------------------------------------------------------------------------------------+\n");
        printf("  |                                    MENÚ PRINCIPAL                                    |\n");
        printf("  +--------------------------------------------------------------------------------------+\n");
        printf("  |                                                                                      |\n");
        printf("  |   [1] Clientes                                                                       |\n");
        printf("  |   [2] Medicamentos                                                                   |\n");
        printf("  |   [3] Atención al cliente y ventas                                                   |\n");
        printf("  |   [4] Estadísticas de ventas e inventario                                            |\n");
        printf("  |                                                                                      |\n");
        printf("  |   --------------------------------------------------------------------------------   |\n");
        printf("  |   [0] Salir                                                                          |\n");
        printf("  |                                                                                      |\n");
        printf("  +======================================================================================+\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                menu_clientes(clientes, cola_atencion);
                break;
            case 2:
                menu_medicamentos(medicamentos, clientes, proveedores);
                break;
             case 3:
                menu_atencion_cliente(clientes, medicamentos, cola_atencion);
                break;
             case 4:
                menu_estadisticas(clientes, medicamentos);
                break;
            case 0:
                printf("Saliendo del sistema...\n");
                break;
            default:
                printf("Opción no válida.\n");
                pausar();
        }
    } while (opcion != 0);

    liberar_cola(cola_atencion);
    liberar_clientes(clientes);
    liberar_medicamentos(medicamentos);
    lista_liberar(proveedores);
    return 0;
}