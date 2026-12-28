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
    int cantidad_existente;
    int cantidad_reservada;     /* unidades apartadas por los clientes */
    int activo;                 /* 1 = activo, 0 = inactivo */
    Lista *lista_lotes;            /* lista de lotes asociados al medicamento */
} Medicamento;

/* 
typedef struct {
    char nombre[50];
    char direccion[100];
    char telefono[20];
    char correo[100];
    char ruc[14];
    char lote[20];
} Proveedor;

*/
/* Cada lote se guarda en la lista generica del medicamento (clave = codigo_lote) */
typedef struct Lotes{
    char nombre_proveedor[50];
    char ruc_proveedor[14];
    char telefono_proveedor[20];
    char correo_proveedor[100];
    char codigo_lote[20];
    char fecha_caducidad[11];   /* formato: dd/mm/aaaa */
    char codigo_proveedor[14];  /* RUC del proveedor (13 digitos) */
    int cantidad;               /* unidades de este lote */
} Lotes;


void medicamento_mostrar(const void *dato);
int medicamento_validar_cod_unico(const char *codigo);
int proveedor_validar_ruc(const char *ruc);
int medicamento_fecha_valida(const char *fecha);
int pedir_ruc(const char *mensaje, char *destino);
void lote_mostrar(const void *dato);

Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico);

/* Operaciones CRUD sobre el ABB de medicamentos (usan la consola) */
void registrar_medicamento(Abb *arbol);
void consultar_medicamento(const Abb *arbol);
void modificar_medicamento(Abb *arbol);
void eliminar_medicamento(Abb *arbol);
void listar_medicamentos(const Abb *arbol);


#endif