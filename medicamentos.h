/*
 * medicamentos.h
 * Tipos Medicamento y Proveedor, y funciones para guardarlos en el ABB.
 * El codigo unico es la clave del ABB (identificador unico).
 */

#ifndef MEDICAMENTOS_H
#define MEDICAMENTOS_H

#include "estructuras.h"

typedef struct Medicamento {
    char codigo_unico[4];       /* 3 digitos, por ejemplo "001" */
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
int medicamento_fecha_valida(const char *fecha);
int pedir_ruc(const char *mensaje, char *destino);
Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico);

/* Operaciones CRUD sobre el ABB de medicamentos (usan la consola) */
void registrar_medicamento(Abb *arbol);
void consultar_medicamento(const Abb *arbol);
void modificar_medicamento(Abb *arbol);
void eliminar_medicamento(Abb *arbol);
void listar_medicamentos(const Abb *arbol);


#endif