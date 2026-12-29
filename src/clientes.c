/*
 * clientes.c
 * Funciones del tipo Cliente: mostrar, validar y el CRUD sobre el ABB.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/clientes.h"
#include "../include/utilidades.h"
#include "../include/atencion.h"
#include "../include/ventas.h"

void cliente_mostrar(const void *dato)
{
    const Cliente *cliente = (const Cliente *)dato;

    printf("Cédula: %s\n", cliente->cedula);
    printf("Nombre: %s\n", cliente->nombre);
    printf("Dirección: %s\n", cliente->direccion);
    printf("Teléfono: %s\n", cliente->telefono);
    printf("Correo: %s\n", cliente->correo);
    printf("Estado: %s\n", cliente->activo ? "Activo" : "Inactivo");
    printf("--------------------------------\n");
}

/* La cedula ecuatoriana tiene 10 digitos numericos */
int cliente_cedula_valida(const char *cedula)
{
    int i;

    if (strlen(cedula) != 10) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)cedula[i])) { //verifica que la cedula solo tenga numeros
            return 0;
        }
    }
    return 1;
}

/* El correo debe tener un @ y un punto despues del @ */
int cliente_correo_valido(const char *correo)
{
    const char *arroba = strchr(correo, '@');

    if (arroba == NULL || arroba == correo) {
        return 0;
    }
    if (strchr(arroba, '.') == NULL) {
        return 0;
    }
    return 1;
}

/* Busca un cliente por cedula en el ABB. Devuelve NULL si no existe */
Cliente *buscar_cliente(const Abb *arbol, const char *cedula)
{
    return (Cliente *)abb_buscar(arbol, cedula);
}

/* ---------- Ayudantes privados de la consola ---------- */

/* Pide una cedula valida. Devuelve 0 si el usuario presiona Enter para cancelar */
int pedir_cedula(const char *mensaje, char *destino)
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

/* Pide el correo hasta que sea valido */
static void pedir_correo(char *destino, int tamanio)
{
    do {
        leer_texto_obligatorio("Correo electrónico: ", destino, tamanio);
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

/* ---------- CRUD de clientes ---------- */

void registrar_cliente(Abb *arbol)
{
    char cedula[11];
    Cliente *cliente;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |              _                     _                           |\n");
    printf("  |             |_) _  _ o __|_.__.._ / |o _ .__|_ _               |\n");
    printf("  |             | \\(/_(_||_> |_|(_||  \\_||(/_| ||_(/_              |\n");
    printf("  |                    _|                                          |\n");
    printf("  +----------------------------------------------------------------+\n");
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
    leer_texto_obligatorio("Nombre completo: ", cliente->nombre, sizeof(cliente->nombre));
    leer_texto_obligatorio("Dirección: ", cliente->direccion, sizeof(cliente->direccion));
    leer_texto_obligatorio("Teléfono: ", cliente->telefono, sizeof(cliente->telefono));
    pedir_correo(cliente->correo, sizeof(cliente->correo));
    cliente->activo = 1;
    cliente->tope_ventas = NULL;

    if (abb_insertar(arbol, cliente->cedula, cliente)) {
        printf("Cliente registrado correctamente.\n");
    } else {
        printf("No se pudo registrar el cliente.\n");
        free(cliente);
    }
}

void consultar_cliente(const Abb *arbol)
{
    char cedula[11];
    Cliente *cliente;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |              _                      _                          |\n");
    printf("  |             /  _ ._  _   |_|_ _.._ / |o _ .__|_ _              |\n");
    printf("  |             \\_(_)| |_>|_|| |_(_||  \\_||(/_| ||_(/_             |\n");
    printf("  +----------------------------------------------------------------+\n");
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

/* La cedula no se cambia porque es la clave del ABB.
   Si el cliente queda inactivo, se quitan sus turnos de la cola */
void modificar_cliente(Abb *arbol, Cola *cola)
{
    char cedula[11];
    char entrada[200];
    Cliente *cliente;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                          _          _                          |\n");
    printf("  |             |\\/| _  _|o_|_o _ _.._ / |o _ .__|_ _              |\n");
    printf("  |             |  |(_)(_|| | |(_(_||  \\_||(/_| ||_(/_             |\n");
    printf("  +----------------------------------------------------------------+\n");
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
        quitar_cliente_de_cola(cola, cliente);
    } else if (entrada[0] != '\0') {
        printf("Estado no válido, se mantiene el anterior.\n");
    }

    printf("Cliente modificado correctamente.\n");
}

/* Si tiene compras o reservas no se borra, para no perder las ventas: queda inactivo */
void eliminar_cliente(Abb *arbol, Cola *cola)
{
    Cliente *cliente;
    char cedula[11];
    char confirmacion[10];

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                _                  _                            |\n");
    printf("  |               |_|o._ _ o._  _.._ / |o _ .__|_ _                |\n");
    printf("  |               |_||| | ||| |(_||  \\_||(/_| ||_(/_               |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (!pedir_cedula("Cédula del cliente a eliminar: ", cedula)) {
        return;
    }
    cliente = buscar_cliente(arbol, cedula);
    if (cliente == NULL) {
        printf("No existe un cliente con esa cédula.\n");
        return;
    }

    leer_texto("¿Está seguro? Escriba s para confirmar: ", confirmacion, sizeof(confirmacion));
    if (strcmp(confirmacion, "s") != 0 && strcmp(confirmacion, "S") != 0) {
        printf("Eliminación cancelada.\n");
        return;
    }

    quitar_cliente_de_cola(cola, cliente);
    if (cliente->tope_ventas != NULL ||
        (cliente->reservas != NULL && cliente->reservas->cantidad > 0)) {
        cliente->activo = 0;
        printf("Tiene compras o reservas: se marco como inactivo.\n");
        return;
    }
    liberar_reservas_cliente(cliente);
    if (abb_eliminar(arbol, cedula)) {
        printf("Cliente eliminado correctamente.\n");
    }
}

void listar_clientes(const Abb *arbol)
{
    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                                  _                             |\n");
    printf("  |              | o __|_ _.  _| _  / |o _ .__|_ _  _              |\n");
    printf("  |              |_|_> |_(_| (_|(/_ \\_||(/_| ||_(/__>              |\n");
    printf("  |                                                                |\n");
    printf("  |                      ordenados por cedula                      |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (arbol->cantidad == 0) {
        printf("No hay clientes registrados.\n");
        return;
    }
    abb_mostrar_inorden(arbol, cliente_mostrar);
    printf("Total de clientes: %d\n", arbol->cantidad);
}


/* Libera las ventas y reservas de cada cliente del subarbol */
static void liberar_datos_clientes(NodoAbb *raiz)
{
    if (raiz != NULL) {
        liberar_datos_clientes(raiz->izq);
        liberar_datos_clientes(raiz->der);
        liberar_ventas_cliente((Cliente *)raiz->dato);
        liberar_reservas_cliente((Cliente *)raiz->dato);
    }
}

void liberar_clientes(Abb *arbol)
{
    if (arbol != NULL) {
        liberar_datos_clientes(arbol->raiz);
        abb_liberar(arbol);
    }
}
