/*
 * clientes.h
 * Tipo Cliente y funciones necesarias para guardarlo en el ABB.
 * La cedula es la clave del ABB (identificador unico).
 */

#ifndef CLIENTES_H
#define CLIENTES_H

#include "estructuras.h"

typedef struct {
    char cedula[11];
    char nombre[100];
    char direccion[150];
    char telefono[20];
    char correo[100];
    int activo;             /* 1 = activo, 0 = inactivo */
} Cliente;

int cliente_comparar(const void *a, const void *b);
void cliente_liberar(void *dato);
void cliente_mostrar(const void *dato);
int cliente_cedula_valida(const char *cedula);
int cliente_correo_valido(const char *correo);
void preparar_clave(Cliente *clave, const char *cedula);
Cliente *buscar_cliente(const Abb *arbol, const char *cedula);

/* Operaciones CRUD sobre el ABB de clientes (usan la consola) */
void registrar_cliente(Abb *arbol);
void consultar_cliente(const Abb *arbol);
void modificar_cliente(Abb *arbol);
void eliminar_cliente(Abb *arbol);
void listar_clientes(const Abb *arbol);

#endif
