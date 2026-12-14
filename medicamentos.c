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
#include "medicamentos.h"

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
int proovedor_validar_ruc(const char *ruc)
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

