/*
 * estructuras.h
 * Libreria de estructuras de datos genericas.
 * Guarda cualquier tipo de dato mediante punteros void*.
 * Cada estructura recibe funciones para comparar, liberar y mostrar.
 */

#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

/* Tipos de funciones que recibe la libreria */
typedef int  (*FuncionComparar)(const void *a, const void *b);
typedef void (*FuncionLiberar)(void *dato);
typedef void (*FuncionMostrar)(const void *dato);

/* ---------- ARBOL ABB ---------- */

typedef struct NodoAbb {
    void *dato;
    struct NodoAbb *izquierdo;
    struct NodoAbb *derecho;
} NodoAbb;

typedef struct {
    NodoAbb *raiz;
    int cantidad;
    FuncionComparar comparar;
    FuncionLiberar liberar;
} Abb;

Abb *abb_crear(FuncionComparar comparar, FuncionLiberar liberar);
int abb_insertar(Abb *arbol, void *dato);
void *abb_buscar(const Abb *arbol, const void *clave);
int abb_eliminar(Abb *arbol, const void *clave);
void abb_mostrar_inorden(const Abb *arbol, FuncionMostrar mostrar);
void abb_liberar(Abb *arbol);

/* ---------- LISTA LIGADA ---------- */

typedef struct NodoLista {
    void *dato;
    struct NodoLista *siguiente;
} NodoLista;

typedef struct {
    NodoLista *cabeza;
    int cantidad;
    FuncionComparar comparar;
    FuncionLiberar liberar;
} Lista;

Lista *lista_crear(FuncionComparar comparar, FuncionLiberar liberar);
int lista_agregar_final(Lista *lista, void *dato);
void *lista_buscar(const Lista *lista, const void *clave);
int lista_eliminar(Lista *lista, const void *clave);
void lista_mostrar(const Lista *lista, FuncionMostrar mostrar);
void lista_liberar(Lista *lista);

#endif
