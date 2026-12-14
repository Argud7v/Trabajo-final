/*
 * medicamentos.c
 * Funciones del tipo Medicamento: mostrar, validar y el CRUD sobre el ABB.
 */



#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utilidades.h"
#include "clientes.h"
#include "medicamentos.h"

//prototipo de funciones
void mostrarMedicamentos(Medicamento* medicamentos, int cantidad); //Muestra los medicamentos activos
int medicamento_validar_cod_unico(const char *codigo); //Valida si el codigo unico de medicamento es valido
int proovedor_validar_ruc(const char *ruc);  // Verifica que el ruc del proovedor sea valido


//Valida si el codigo unico de medicamento es valido
int medicamento_validar_cod_unico(const char *codigo)
{
    int i;

    if (strlen(codigo) != 3) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)codigo[i])) { //verifica que el codigo solo contenga numeros
            return 0;
        }
    }
    return 1;
}

// Verifica que el ruc del proovedor sea valido
int provedor_validar_ruc(const char *ruc)
{
    int i;

    if (strlen(ruc) != 13) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)ruc[i])) { //verifica que el ruc solo contenga numeros
            return 0;
        }
    }
    return 1;
}

// pide  y valida el ruc del provedor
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

void registrar_medicamento(Abb *arbol)
{
    char codigo[11];
    Medicamento medicamento;

    printf("\n--- REGISTRAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico (10 dígitos): ", codigo)) {
        printf("Operación cancelada.\n");
        return;
    }

    /*if (buscar_cliente(arbol, cedula) != NULL) {
        printf("Ya existe un cliente con esa cédula.\n");
        return;
    }*/

    medicamento = (Medicamento *)malloc(sizeof(Medicamento));
    if (medicamento == NULL) {
        printf("No hay memoria disponible.\n");
        return;
    }
    memset(medicamento, 0, sizeof(Cliente));
    strcpy(medicamento->codigo_unico, codigo);
    leer_texto_obligatorio("Nombre comercial: ", medicamento->nombre_comercial, sizeof(medicamento->nombre_comercial));
    
    medicamentos->activo = 1;

    if (abb_insertar(arbol, medicamento->codigo_unico, codigo)) {
        printf("Medicamentos registrado correctamente.\n");
    } else {
        printf("No se pudo registrar el medicamento.\n");
        free(medicamento);
    }
}