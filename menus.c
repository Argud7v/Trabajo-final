/*
 * menus.c
 * Submenu de clientes: registrar, consultar, modificar, eliminar y listar.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menus.h"
#include "clientes.h"
#include "utilidades.h"

/* Crea una clave temporal con la cedula para buscar en el ABB */
static void preparar_clave(Cliente *clave, const char *cedula)
{
    memset(clave, 0, sizeof(Cliente));
    strcpy(clave->cedula, cedula);
}

static Cliente *buscar_cliente(const Abb *arbol, const char *cedula)
{
    Cliente clave;
    preparar_clave(&clave, cedula);
    return (Cliente *)abb_buscar(arbol, &clave);
}

/* Pide una cedula valida. Devuelve 0 si el usuario presiona Enter para cancelar */
static int pedir_cedula(const char *mensaje, char *destino)
{
    char entrada[50];

    while (1) {
        leer_texto(mensaje, entrada, sizeof(entrada));
        if (entrada[0] == '\0') {
            return 0;
        }
        if (cliente_cedula_valida(entrada)) {
            strcpy(destino, entrada);
            return 1;
        }
        printf("La cédula debe tener 10 dígitos. Enter vacio para cancelar.\n");
    }
}

/* Pide un texto que no puede quedar vacio */
static void pedir_obligatorio(const char *mensaje, char *destino, int tamanio)
{
    do {
        leer_texto(mensaje, destino, tamanio);
        if (destino[0] == '\0') {
            printf("Este campo es obligatorio.\n");
        }
    } while (destino[0] == '\0');
}

/* Pide el correo hasta que sea valido */
static void pedir_correo(char *destino, int tamanio)
{
    do {
        pedir_obligatorio("Correo electrónico: ", destino, tamanio);
        if (!cliente_correo_valido(destino)) {
            printf("Correo no válido (debe tener @ y un punto después).\n");
        }
    } while (!cliente_correo_valido(destino));
}

/* Muestra el valor actual y cambia el campo solo si el usuario escribe algo */
static void actualizar_texto(const char *etiqueta, char *campo, int tamanio)
{
    char entrada[200];

    printf("%s actual: %s\n", etiqueta, campo);
    leer_texto("Nuevo valor (Enter para mantener): ", entrada, sizeof(entrada));
    if (entrada[0] != '\0') {
        strncpy(campo, entrada, tamanio - 1);
        campo[tamanio - 1] = '\0';
    }
}

static void registrar_cliente(Abb *arbol)
{
    char cedula[11];
    Cliente *cliente;

    printf("\n--- REGISTRAR CLIENTE ---\n");
    if (!pedir_cedula("Cédula (10 dígitos): ", cedula)) {
        printf("Operación cancelada.\n");
        return;
    }
    if (buscar_cliente(arbol, cedula) != NULL) {
        printf("Ya existe un cliente con esa cédula.\n");
        return;
    }

    cliente = (Cliente *)malloc(sizeof(Cliente));
    if (cliente == NULL) {
        printf("No hay memoria disponible.\n");
        return;
    }
    memset(cliente, 0, sizeof(Cliente));
    strcpy(cliente->cedula, cedula);
    pedir_obligatorio("Nombre completo: ", cliente->nombre, sizeof(cliente->nombre));
    pedir_obligatorio("Dirección: ", cliente->direccion, sizeof(cliente->direccion));
    pedir_obligatorio("Teléfono: ", cliente->telefono, sizeof(cliente->telefono));
    pedir_correo(cliente->correo, sizeof(cliente->correo));
    cliente->activo = 1;

    if (abb_insertar(arbol, cliente)) {
        printf("Cliente registrado correctamente.\n");
    } else {
        printf("No se pudo registrar el cliente.\n");
        free(cliente);
    }
}

static void consultar_cliente(const Abb *arbol)
{
    char cedula[11];
    Cliente *cliente;

    printf("\n--- CONSULTAR CLIENTE ---\n");
    if (!pedir_cedula("Cédula a consultar: ", cedula)) {
        return;
    }
    cliente = buscar_cliente(arbol, cedula);
    if (cliente == NULL) {
        printf("No existe un cliente con esa cédula.\n");
    } else {
        cliente_mostrar(cliente);
    }
}

/* La cedula no se cambia porque es la clave del ABB */
static void modificar_cliente(Abb *arbol)
{
    char cedula[11];
    char entrada[200];
    Cliente *cliente;

    printf("\n--- MODIFICAR CLIENTE ---\n");
    if (!pedir_cedula("Cédula del cliente a modificar: ", cedula)) {
        return;
    }
    cliente = buscar_cliente(arbol, cedula);
    if (cliente == NULL) {
        printf("No existe un cliente con esa cédula.\n");
        return;
    }

    actualizar_texto("Nombre", cliente->nombre, sizeof(cliente->nombre));
    actualizar_texto("Dirección", cliente->direccion, sizeof(cliente->direccion));
    actualizar_texto("Teléfono", cliente->telefono, sizeof(cliente->telefono));

    printf("Correo actual: %s\n", cliente->correo);
    leer_texto("Nuevo correo (Enter para mantener): ", entrada, sizeof(entrada));
    if (entrada[0] != '\0') {
        if (cliente_correo_valido(entrada)) {
            strncpy(cliente->correo, entrada, sizeof(cliente->correo) - 1);
            cliente->correo[sizeof(cliente->correo) - 1] = '\0';
        } else {
            printf("Correo no válido, se mantiene el anterior.\n");
        }
    }

    printf("Estado actual: %s\n", cliente->activo ? "Activo" : "Inactivo");
    leer_texto("Nuevo estado (1 = activo, 0 = inactivo, Enter para mantener): ", entrada, sizeof(entrada));
    if (strcmp(entrada, "1") == 0) {
        cliente->activo = 1;
    } else if (strcmp(entrada, "0") == 0) {
        cliente->activo = 0;
    } else if (entrada[0] != '\0') {
        printf("Estado no válido, se mantiene el anterior.\n");
    }

    printf("Cliente modificado correctamente.\n");
}

static void eliminar_cliente(Abb *arbol)
{
    char cedula[11];
    char confirmacion[10];
    Cliente clave;

    printf("\n--- ELIMINAR CLIENTE ---\n");
    if (!pedir_cedula("Cédula del cliente a eliminar: ", cedula)) {
        return;
    }
    if (buscar_cliente(arbol, cedula) == NULL) {
        printf("No existe un cliente con esa cédula.\n");
        return;
    }

    leer_texto("¿Está seguro? Escriba s para confirmar: ", confirmacion, sizeof(confirmacion));
    if (strcmp(confirmacion, "s") != 0 && strcmp(confirmacion, "S") != 0) {
        printf("Eliminación cancelada.\n");
        return;
    }

    preparar_clave(&clave, cedula);
    if (abb_eliminar(arbol, &clave)) {
        printf("Cliente eliminado correctamente.\n");
    }
}

static void listar_clientes(const Abb *arbol)
{
    printf("\n--- LISTA DE CLIENTES (ordenados por cédula) ---\n");
    if (arbol->cantidad == 0) {
        printf("No hay clientes registrados.\n");
        return;
    }
    abb_mostrar_inorden(arbol, cliente_mostrar);
    printf("Total de clientes: %d\n", arbol->cantidad);
}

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
