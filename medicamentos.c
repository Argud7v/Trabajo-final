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


//funcion para mostrar los medicamentos activos
void mostrarMedicamentos(Medicamento* medicamentos, int cantidad) {

    printf("Listado de Medicamentos:\n");
    printf("------------------------------------------------------------\n");
    printf("| Código Unico | Nombre Comercial | Principio Activo |  Presentación | Codigo de lote |Codigo de Proveedor | Cantidad | Fecha de Caducidad | Actvo |\n");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        if (medicamentos[i].activo) { // Mostrar solo medicamentos activos
            printf("| %d | %s | %s | %d | %s | %s | %d | %s | %d |\n",
                medicamentos[i].codigo_unico[0], // Asumiendo que el código único es un entero
                medicamentos[i].nombrenombre_comercial,
                medicamentos[i].principio_activo, medicamentos[i].presentacion, medicamentos[i].codigo_lote, medicamentos[i].codigo_proveedor, 
                medicamentos[i].cantidad_existente, medicamentos[i].fecha_caducidad);
        }
    }
    printf("------------------------------------------------------------\n");
}