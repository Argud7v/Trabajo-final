//Franklin Tuapante, Mateo Guillen, Proyecto Final Programacion 2

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "estructuras.h" // contiene el arbol abb, y la lista ligada
#include "clientes.h" // estructura clientes y funciones de comparacion y validacion relacionadas
#include "menus.h" // submenus para las opciones del emnu principal
#include "utilidades.h" // lectura segura de texto y numeros, configuracion de la consola para mostrar ciertos caracteres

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
        printf("0. Salir\n");
        opcion = leer_entero("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                menu_clientes(clientes);
                break;
            case 2:
                printf("Este módulo todavía no está disponible.\n");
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
