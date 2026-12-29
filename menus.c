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
#include "stats.h"


void menu_clientes(Abb *arbol, Cola *cola)
{
    int opcion;

    do {
        printf("\n");
        printf("  +================================================================+\n");
        printf("  |                                                                |\n");
        printf("  |                 ____ _ _            _                          |\n");
        printf("  |                / ___| (_) ___ _ __ | |_ ___  ___               |\n");
        printf("  |               | |   | | |/ _ \\ '_ \\| __/ _ \\/ __|              |\n");
        printf("  |               | |___| | |  __/ | | | ||  __/\\__ \\              |\n");
        printf("  |                \\____|_|_|\\___|_| |_|\\__\\___||___/              |\n");
        printf("  |                                                                |\n");
        printf("  +----------------------------------------------------------------+\n");
        printf("  |                                                                |\n");
        printf("  |   [1] Registrar cliente                                        |\n");
        printf("  |   [2] Consultar cliente                                        |\n");
        printf("  |   [3] Modificar cliente                                        |\n");
        printf("  |   [4] Eliminar cliente                                         |\n");
        printf("  |   [5] Listar clientes                                          |\n");
        printf("  |                                                                |\n");
        printf("  |   ----------------------------------------------------------   |\n");
        printf("  |   [0] Volver al menú principal                                 |\n");
        printf("  |                                                                |\n");
        printf("  +================================================================+\n");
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

void menu_medicamentos(Abb *arbol, const Abb *arbol_clientes, Lista *proveedores)
{
    int opcion;

    do {
        printf("\n");
        printf("  +======================================================================+\n");
        printf("  |                                                                      |\n");
        printf("  |    __  __          _ _                                _              |\n");
        printf("  |   |  \\/  | ___  __| (_) ___ __ _ _ __ ___   ___ _ __ | |_ ___  ___   |\n");
        printf("  |   | |\\/| |/ _ \\/ _` | |/ __/ _` | '_ ` _ \\ / _ \\ '_ \\| __/ _ \\/ __|  |\n");
        printf("  |   | |  | |  __/ (_| | | (_| (_| | | | | | |  __/ | | | || (_) \\__ \\  |\n");
        printf("  |   |_|  |_|\\___|\\__,_|_|\\___\\__,_|_| |_| |_|\\___|_| |_|\\__\\___/|___/  |\n");
        printf("  |                                                                      |\n");
        printf("  +----------------------------------------------------------------------+\n");
        printf("  |                                                                      |\n");
        printf("  |   [1] Registrar medicamento                                          |\n");
        printf("  |   [2] Consultar medicamento                                          |\n");
        printf("  |   [3] Modificar medicamento                                          |\n");
        printf("  |   [4] Eliminar medicamento                                           |\n");
        printf("  |   [5] Listar medicamentos                                            |\n");
        printf("  |                                                                      |\n");
        printf("  |   ----------------------------------------------------------------   |\n");
        printf("  |   [0] Volver al menú principal                                       |\n");
        printf("  |                                                                      |\n");
        printf("  +======================================================================+\n");
        printf("\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                registrar_medicamento(arbol, proveedores);
                break;
            case 2:
                consultar_medicamento(arbol);
                break;
            case 3:
                modificar_medicamento(arbol, proveedores);
                break;
            case 4:
                eliminar_medicamento(arbol, arbol_clientes);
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
        printf("\n");
        printf("  +================================================================+\n");
        printf("  |                                                                |\n");
        printf("  |           _   _                  _                     _       |\n");
        printf("  |          / \\ | |_ ___ _ __   ___(_) ___  _ __     __ _| |      |\n");
        printf("  |         / _ \\| __/ _ \\ '_ \\ / __| |/ _ \\| '_ \\   / _` | |      |\n");
        printf("  |        / ___ \\ ||  __/ | | | (__| | (_) | | | | | (_| | |      |\n");
        printf("  |       /_/   \\_\\__\\___|_| |_|\\___|_|\\___/|_| |_|  \\__,_|_|      |\n");
        printf("  |                                                                |\n");
        printf("  |                    ___| (_) ___ _ __ | |_ ___                  |\n");
        printf("  |                   / __| | |/ _ \\ '_ \\| __/ _ \\                 |\n");
        printf("  |                  | (__| | |  __/ | | | ||  __/                 |\n");
        printf("  |                   \\___|_|_|\\___|_| |_|\\__\\___|                 |\n");
        printf("  |                                                                |\n");
        printf("  +----------------------------------------------------------------+\n");
        printf("  |                                                                |\n");
        printf("  |   [1] Atender primer cliente de la cola                        |\n");
        printf("  |   [2] Encolar nuevo cliente                                    |\n");
        printf("  |   [3] Consultar el siguiente turno                             |\n");
        printf("  |   [4] Mostrar cola de clientes                                 |\n");
        printf("  |                                                                |\n");
        printf("  |   ----------------------------------------------------------   |\n");
        printf("  |   [0] Volver al menú principal                                 |\n");
        printf("  |                                                                |\n");
        printf("  +================================================================+\n");
        printf("\n");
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
        printf("\n");
        printf("  +================================================================+\n");
        printf("  |                                                                |\n");
        printf("  |                 __     __         _                            |\n");
        printf("  |                 \\ \\   / /__ _ __ | |_ __ _ ___                 |\n");
        printf("  |                  \\ \\ / / _ \\ '_ \\| __/ _` / __|                |\n");
        printf("  |                   \\ V /  __/ | | | || (_| \\__ \\                |\n");
        printf("  |                    \\_/ \\___|_| |_|\\__\\__,_|___/                |\n");
        printf("  |                                                                |\n");
        printf("  +----------------------------------------------------------------+\n");
        printf("  |                                                                |\n");
        printf("  |   [1] Registrar venta                                          |\n");
        printf("  |   [2] Registrar reserva de inventario                          |\n");
        printf("  |   [3] Historial de compras                                     |\n");
        printf("  |   [4] Cancelar reserva de inventario                           |\n");
        printf("  |   [5] Vender reserva de inventario                             |\n");
        printf("  |   [6] Consultar venta por numero                               |\n");
        printf("  |                                                                |\n");
        printf("  |   ----------------------------------------------------------   |\n");
        printf("  |   [0] Volver al menú anterior                                  |\n");
        printf("  |                                                                |\n");
        printf("  +================================================================+\n");
        printf("\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                registrar_venta(arbol_medicamentos, cliente);
                break;
            case 2:
                registrar_reserva_inventario(arbol_medicamentos, cliente);
                break;
            case 3:
                mostrar_historial_cliente(cliente);
                break;
            case 4:
                cancelar_reserva_inventario(cliente);
                break;
            case 5:
                vender_reserva_inventario(arbol_medicamentos, cliente);
                break;
            case 6:
                consultar_venta(arbol_clientes);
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

void menu_estadisticas(const Abb *arbol_clientes, const Abb *arbol_medicamentos)
{
    int opcion;

    do {
        printf("\n");
        printf("  +================================================================+\n");
        printf("  |                                                                |\n");
        printf("  |       _____     _            _ _     _   _                     |\n");
        printf("  |      | ____|___| |_ __ _  __| (_)___| |_(_) ___ __ _ ___       |\n");
        printf("  |      |  _| / __| __/ _` |/ _` | / __| __| |/ __/ _` / __|      |\n");
        printf("  |      | |___\\__ \\ || (_| | (_| | \\__ \\ |_| | (_| (_| \\__ \\      |\n");
        printf("  |      |_____|___/\\__\\__,_|\\__,_|_|___/\\__|_|\\___\\__,_|___/      |\n");
        printf("  |                                                                |\n");
        printf("  +----------------------------------------------------------------+\n");
        printf("  |                                                                |\n");
        printf("  |   [1] Top 5 medicamentos mas vendidos                          |\n");
        printf("  |   [2] Medicamentos con stock inferior al minimo                |\n");
        printf("  |   [3] Ingresos por ventas entre fechas                         |\n");
        printf("  |   [4] Lotes caducados y proximos a caducar                     |\n");
        printf("  |                                                                |\n");
        printf("  |   ----------------------------------------------------------   |\n");
        printf("  |   [0] Volver al menu principal                                 |\n");
        printf("  |                                                                |\n");
        printf("  +================================================================+\n");
        printf("\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                reporte_top_medicamentos(arbol_clientes);
                break;
            case 2:
                reporte_stock_minimo(arbol_medicamentos);
                break;
            case 3:
                reporte_ingresos(arbol_clientes);
                break;
            case 4:
                reporte_caducidad(arbol_medicamentos);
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
