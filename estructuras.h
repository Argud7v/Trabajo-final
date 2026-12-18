/*
 * estructuras.h
 * Libreria de estructuras de datos: ABB y lista ligada.
 * Cada nodo guarda una clave de texto (por ejemplo la cedula)
 * y un puntero al dato. Las claves se comparan con strcmp.
 * Los datos deben crearse con malloc, porque la libreria los libera con free.
 */

#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#define TAM_CLAVE 30

/* Funcion que recibe la libreria para mostrar un dato */
typedef void (*FuncionMostrar)(const void *dato);

/* ---------- ARBOL ABB ---------- */

typedef struct NodoAbb {
    char clave[TAM_CLAVE];
    void *dato;
    struct NodoAbb *izq;
    struct NodoAbb *der;
} NodoAbb;

typedef struct {
    NodoAbb *raiz;
    int cantidad;
} Abb;

Abb *abb_crear(void);
int abb_insertar(Abb *arbol, const char *clave, void *dato);
void *abb_buscar(const Abb *arbol, const char *clave);
int abb_eliminar(Abb *arbol, const char *clave);
void abb_mostrar_inorden(const Abb *arbol, FuncionMostrar mostrar);
void abb_liberar(Abb *arbol);

/* ---------- LISTA LIGADA ---------- */

typedef struct NodoLista {
    char clave[TAM_CLAVE];
    void *dato;
    struct NodoLista *siguiente;
} NodoLista;

typedef struct {
    NodoLista *cabeza;
    int cantidad;
} Lista;

Lista *lista_crear(void);
int lista_agregar_final(Lista *lista, const char *clave, void *dato);
void *lista_buscar(const Lista *lista, const char *clave);
int lista_eliminar(Lista *lista, const char *clave);
void lista_mostrar(const Lista *lista, FuncionMostrar mostrar);
void lista_liberar(Lista *lista);

// La cola y sus funciones de uso estan definidas en atencion.h y.c
// La pila y sus funciones de uso estan definidas en ventas.h y .c

#endif
