/*
 * medicamentos.c
 * Funciones del tipo Medicamento: mostrar, validar y listar sobre el ABB.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "medicamentos.h"

/* Devuelve el nombre de la presentacion segun su numero */
static const char *texto_presentacion(int presentacion)
{
    switch (presentacion) {
        case 1:
            return "Capsula";
        case 2:
            return "Tableta";
        case 3:
            return "Jarabe";
        case 4:
            return "Inyectable";
        default:
            return "Desconocida";
    }
}

/* Muestra un medicamento como una fila de la tabla */
void medicamento_mostrar(const void *dato)
{
    const Medicamento *medicamento = (const Medicamento *)dato;

    printf("| %-6s | %-20s | %-20s | %-12s | %-10s | %-10s | %8d | %-10s |\n",
           medicamento->codigo_unico,
           medicamento->nombre_comercial,
           medicamento->principio_activo,
           texto_presentacion(medicamento->presentacion),
           medicamento->codigo_lote,
           medicamento->codigo_proveedor,
           medicamento->cantidad_existente,
           medicamento->fecha_caducidad);
}

/* El codigo unico tiene 3 digitos numericos */
int medicamento_validar_cod_unico(const char *codigo)
{
    int i;

    if (strlen(codigo) != 3) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)codigo[i])) { /* verifica que solo tenga numeros */
            return 0;
        }
    }
    return 1;
}

/* El RUC del proveedor tiene 13 digitos numericos */
int proveedor_validar_ruc(const char *ruc)
{
    int i;

    if (strlen(ruc) != 13) {
        return 0;
    }
    for (i = 0; i < 13; i++) {
        if (!isdigit((unsigned char)ruc[i])) { /* verifica que solo tenga numeros */
            return 0;
        }
    }
    return 1;
}

/* Muestra el medicamento solo si esta activo (se usa al recorrer el ABB) */
static void mostrar_si_activo(const void *dato)
{
    const Medicamento *medicamento = (const Medicamento *)dato;

    if (medicamento->activo) {
        medicamento_mostrar(medicamento);
    }
}

/* Muestra los medicamentos activos ordenados por codigo unico */
void listar_medicamentos(const Abb *arbol)
{
    printf("\n--- LISTADO DE MEDICAMENTOS ---\n");
    if (arbol->cantidad == 0) {
        printf("No hay medicamentos registrados.\n");
        return;
    }
    printf("| Codigo | Nombre comercial     | Principio activo     | Presentacion | Lote       | Proveedor  | Cantidad | Caducidad  |\n");
    printf("|--------|----------------------|----------------------|--------------|------------|------------|----------|------------|\n");
    abb_mostrar_inorden(arbol, mostrar_si_activo);
}

int medicamento_codigo_valido(const char *codigo)
{
    int i;

    if (strlen(codigo) != 3) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)codigo[i])) { //verifica que el codigo solo tenga numeros
            return 0;
        }
    }
    return 1;
}

int proveedor_ruc_valido(const char *ruc)
{
    int i;

    if (strlen(ruc) != 3) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)ruc[i])) { //verifica que el ruc solo tenga numeros
            return 0;
        }
    }
    return 1;
}

static int pedir_ruc(const char *mensaje, char *destino)
{
    char entrada[50];

    while (1) {
        leer_texto(mensaje, entrada, sizeof(entrada));
        if (entrada[0] == '\0') {
            return 0;
        }
        if (proovedor_validar_ruc(entrada)) {
            strcpy(destino, entrada);
            return 1;
        }
        printf("El ruc debe tener 13 dígitos. Enter vacio para cancelar.\n");
    }
}

static int pedir_codigo_unico(const char *mensaje, char *destino)
{
    char entrada[50];

    while (1) {
        leer_texto(mensaje, entrada, sizeof(entrada));
        if (entrada[0] == '\0') {
            return 0;
        }
        if (medicamento_validar_cod_unico(entrada)) {
            strcpy(destino, entrada);
            return 1;
        }
        printf("El codigo debe tener 3 dígitos. Enter vacio para cancelar.\n");
    }
}


Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico)
{
    return (Medicamento *)abb_buscar(arbol, codigo_unico);
}

//busca el medicamento por codigo unico y lo muestra si existe
void consultar_medicamento(const Abb *arbol)
{
    char codigo_unico[4];
    Medicamento *medicamento;

    printf("\n--- BUSCAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico a buscar: ", codigo_unico)) {
        return;
    }
    medicamento = buscar_medicamento(arbol, codigo_unico);
    if (medicamento == NULL) {
        printf("No existe un medicamento con ese codigo unico.\n");
    } else {
        medicamento_mostrar(medicamento);
    }
}


void eliminar_medicamento(Abb *arbol)
{
    char codigo_unico[4];
    char confirmacion[10];

    printf("\n--- ELIMINAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico del medicamento a eliminar: ", codigo_unico)) {
        return;
    }
    if (buscar_medicamento(arbol, codigo_unico) == NULL) {
        printf("No existe un medicamento con ese codigo unico.\n");
        return;
    }

    leer_texto("¿Está seguro? Escriba s para confirmar: ", confirmacion, sizeof(confirmacion));
    if (strcmp(confirmacion, "s") != 0 && strcmp(confirmacion, "S") != 0) {
        printf("Eliminación cancelada.\n");
        return;
    }

    if (abb_eliminar(arbol, codigo_unico)) {
        printf("Medicamento eliminado correctamente.\n");
    }
}
