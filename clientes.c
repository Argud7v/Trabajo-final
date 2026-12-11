/*
 * clientes.c
 * Funciones del tipo Cliente: comparar, liberar, mostrar y validar.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "clientes.h"

/* Compara dos clientes por cedula (sirve para el ABB) */
int cliente_comparar(const void *a, const void *b)
{
    const Cliente *cliente_a = (const Cliente *)a;
    const Cliente *cliente_b = (const Cliente *)b;
    return strcmp(cliente_a->cedula, cliente_b->cedula);
}

void cliente_liberar(void *dato)
{
    free(dato);
}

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

/* Crea una clave temporal con la cedula para buscar en el ABB */
void preparar_clave(Cliente *clave, const char *cedula)
{
    memset(clave, 0, sizeof(Cliente));
    strcpy(clave->cedula, cedula);
}

/* Busca un cliente por cedula en el ABB. Devuelve NULL si no existe */
Cliente *buscar_cliente(const Abb *arbol, const char *cedula)
{
    Cliente clave;
    preparar_clave(&clave, cedula);
    return (Cliente *)abb_buscar(arbol, &clave);
}
