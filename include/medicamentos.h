/*
 * medicamentos.h
 * Tipos Medicamento y Proveedor, y funciones para guardarlos en el ABB.
 * El codigo unico es la clave del ABB (identificador unico).
 */

#ifndef MEDICAMENTOS_H
#define MEDICAMENTOS_H

#include "estructuras.h"

#define MAX_UNIDADES 1000000    /* maximo de unidades por medicamento, sumando sus lotes */

typedef struct Medicamento {
    char codigo_unico[4];       /* 3 digitos, por ejemplo "001" */
    char nombre_comercial[50];
    char principio_activo[50];
    int presentacion;           // 1 = capsula, 2 = tableta, 3 = jarabe, 4 = inyectable 
    double precio_unitario;
    int cantidad_existente;     /* suma de las unidades de todos sus lotes */
    int activo;                 /* 1 = activo, 0 = inactivo */
    Lista *lista_lotes;            /* lista de lotes asociados al medicamento */
} Medicamento;

/* Los proveedores se guardan en una lista ligada (clave = ruc) */
typedef struct Proveedor {
    char ruc[14];               /* 13 digitos */
    char nombre[50];            /* nombre o razon social */
    char telefono[20];
    char correo[100];
} Proveedor;

/* Cada lote se guarda en la lista generica del medicamento (clave = codigo_lote) */
typedef struct Lotes{
    char codigo_lote[20];
    Proveedor *proveedor;       /* apunta a un elemento de la lista de proveedores */
    char fecha_caducidad[11];   /* formato: dd/mm/aaaa */
    int cantidad;               /* unidades de este lote */
} Lotes;


void medicamento_mostrar(const void *dato);
int medicamento_validar_cod_unico(const char *codigo);
int proveedor_validar_ruc(const char *ruc);
int medicamento_fecha_valida(const char *fecha);
int pedir_ruc(const char *mensaje, char *destino);
void lote_mostrar(const void *dato);
int lote_caducado(const Lotes *lote);
int medicamento_stock_disponible(const Medicamento *medicamento);

Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico);

/* Operaciones CRUD sobre el ABB de medicamentos (usan la consola) */
void registrar_medicamento(Abb *arbol, Lista *proveedores);
void consultar_medicamento(const Abb *arbol);
void modificar_medicamento(Abb *arbol, Lista *proveedores);
void eliminar_medicamento(Abb *arbol, const Abb *arbol_clientes);
void listar_medicamentos(const Abb *arbol);

/* Libera el arbol de medicamentos junto con sus lotes */
void liberar_medicamentos(Abb *arbol);


#endif