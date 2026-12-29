/*
 * clientes.h
 * Tipo Cliente y funciones necesarias para guardarlo en el ABB.
 * La cedula es la clave del ABB (identificador unico).
 */

#ifndef CLIENTES_H
#define CLIENTES_H

#include "estructuras.h"

struct Venta; /* definida en ventas.h */

typedef struct {
    char cedula[11];
    char nombre[100];
    char direccion[150];
    char telefono[20];
    char correo[100];
    int activo;             /* 1 = activo, 0 = inactivo */
    struct Venta *tope_ventas;  /* tope de la pila de ventas del cliente (NULL = sin compras) */
    Lista *reservas;        /* reservas del cliente (NULL = sin reservas) */
} Cliente;

void cliente_mostrar(const void *dato);
int cliente_cedula_valida(const char *cedula);
int cliente_correo_valido(const char *correo);
Cliente *buscar_cliente(const Abb *arbol, const char *cedula);
int pedir_cedula(const char *mensaje, char *destino);

struct Cola; /* definida en atencion.h */

/* Operaciones CRUD sobre el ABB de clientes (usan la consola) */
void registrar_cliente(Abb *arbol);
void consultar_cliente(const Abb *arbol);
void modificar_cliente(Abb *arbol, struct Cola *cola);
void eliminar_cliente(Abb *arbol, struct Cola *cola);
void listar_clientes(const Abb *arbol);

/* Libera el arbol de clientes junto con sus ventas y reservas */
void liberar_clientes(Abb *arbol);

#endif
