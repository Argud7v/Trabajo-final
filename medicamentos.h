/*
 * medicamentos.h
 * Tipos Medicamento y Proveedor, y funciones para guardarlos en el ABB.
 * El codigo unico es la clave del ABB (identificador unico).
 */

#ifndef MEDICAMENTOS_H
#define MEDICAMENTOS_H

#include "estructuras.h"

typedef struct Medicamento {
    int codigo_unico[4];
    char nombre_comercial[50];
    char principio_activo[50];
    int presentacion;           // 1 = capsula, 2 = tableta, 3 = jarabe, 4 = inyectable 
    char codigo_lote[20];
    char codigo_proveedor[20];
    int cantidad_existente;
    char fecha_caducidad[11];   /* formato: dd/mm/aaaa */
    int activo;                 /* 1 = activo, 0 = inactivo */
} Medicamento;

typedef struct {
    char nombre[50];
    char direccion[100];
    char telefono[20];
    char correo[100];
    char ruc[14];
    char lote[20];
} Proveedor;

void medicamento_mostrar(const void *dato);
int medicamento_validar_cod_unico(const char *codigo);
int proveedor_validar_ruc(const char *ruc);
void listar_medicamentos(const Abb *arbol);int medicamento_validar_cod_unico(const char *codigo);
int provedor_validar_ruc(const char *ruc);

int medicamento_codigo_valido(const char *codigo);
int proveedor_ruc_valido(const char *ruc);
static int pedir_ruc(const char *mensaje, char *destino);
static int pedir_codigo_unico(const char *mensaje, char *destino);
Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico);
void consultar_medicamento(const Abb *arbol);
void eliminar_medicamento(Abb *arbol);


//operaciones ded CRUD sobre arbol ABB


#endif