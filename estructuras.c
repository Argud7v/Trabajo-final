/*
 * estructuras.c
 * Implementacion de las estructuras genericas: ABB y lista ligada.
 */

#include <stdlib.h>
#include "estructuras.h"

/* ================= ABB ================= */

/* Crea un nodo nuevo del arbol con el dato dado */
static NodoAbb *abb_crear_nodo(void *dato)
{
    NodoAbb *nodo = (NodoAbb *)malloc(sizeof(NodoAbb));
    if (nodo != NULL) {
        nodo->dato = dato;
        nodo->izquierdo = NULL;
        nodo->derecho = NULL;
    }
    return nodo;
}

/* Libera los nodos recorriendo primero los hijos (postorden) */
static void abb_liberar_nodos(NodoAbb *nodo, FuncionLiberar liberar)
{
    if (nodo == NULL) {
        return;
    }
    abb_liberar_nodos(nodo->izquierdo, liberar);
    abb_liberar_nodos(nodo->derecho, liberar);
    if (liberar != NULL) {
        liberar(nodo->dato);
    }
    free(nodo);
}

/* Recorre el arbol en orden (de menor a mayor) */
static void abb_mostrar_nodos(const NodoAbb *nodo, FuncionMostrar mostrar)
{
    if (nodo == NULL) {
        return;
    }
    abb_mostrar_nodos(nodo->izquierdo, mostrar);
    mostrar(nodo->dato);
    abb_mostrar_nodos(nodo->derecho, mostrar);
}

Abb *abb_crear(FuncionComparar comparar, FuncionLiberar liberar)
{
    Abb *arbol = (Abb *)malloc(sizeof(Abb));
    if (arbol != NULL) {
        arbol->raiz = NULL;
        arbol->cantidad = 0;
        arbol->comparar = comparar;
        arbol->liberar = liberar;
    }
    return arbol;
}

/* Devuelve 1 si inserta, 0 si la clave ya existe o no hay memoria */
int abb_insertar(Abb *arbol, void *dato)
{
    NodoAbb **actual = &arbol->raiz;
    NodoAbb *nuevo;
    int cmp;

    while (*actual != NULL) {
        cmp = arbol->comparar(dato, (*actual)->dato);
        if (cmp == 0) {
            return 0;
        }
        if (cmp < 0) {
            actual = &(*actual)->izquierdo;
        } else {
            actual = &(*actual)->derecho;
        }
    }

    nuevo = abb_crear_nodo(dato);
    if (nuevo == NULL) {
        return 0;
    }
    *actual = nuevo;
    arbol->cantidad++;
    return 1;
}

/* Devuelve el dato encontrado o NULL si no existe */
void *abb_buscar(const Abb *arbol, const void *clave)
{
    NodoAbb *actual = arbol->raiz;
    int cmp;

    while (actual != NULL) {
        cmp = arbol->comparar(clave, actual->dato);
        if (cmp == 0) {
            return actual->dato;
        }
        if (cmp < 0) {
            actual = actual->izquierdo;
        } else {
            actual = actual->derecho;
        }
    }
    return NULL;
}

/* Devuelve 1 si elimina el dato, 0 si no existe */
int abb_eliminar(Abb *arbol, const void *clave)
{
    NodoAbb **ref = &arbol->raiz;
    NodoAbb *nodo;
    NodoAbb **sucesor;
    NodoAbb *minimo;
    int cmp;

    /* Buscar el nodo y el puntero que lo apunta */
    while (*ref != NULL) {
        cmp = arbol->comparar(clave, (*ref)->dato);
        if (cmp == 0) {
            break;
        }
        if (cmp < 0) {
            ref = &(*ref)->izquierdo;
        } else {
            ref = &(*ref)->derecho;
        }
    }

    if (*ref == NULL) {
        return 0;
    }

    nodo = *ref;
    if (nodo->izquierdo == NULL) {
        *ref = nodo->derecho;
    } else if (nodo->derecho == NULL) {
        *ref = nodo->izquierdo;
    } else {
        /* Tiene dos hijos: se usa el menor del subarbol derecho */
        sucesor = &nodo->derecho;
        while ((*sucesor)->izquierdo != NULL) {
            sucesor = &(*sucesor)->izquierdo;
        }
        minimo = *sucesor;
        *sucesor = minimo->derecho;
        minimo->izquierdo = nodo->izquierdo;
        minimo->derecho = nodo->derecho;
        *ref = minimo;
    }

    if (arbol->liberar != NULL) {
        arbol->liberar(nodo->dato);
    }
    free(nodo);
    arbol->cantidad--;
    return 1;
}

void abb_mostrar_inorden(const Abb *arbol, FuncionMostrar mostrar)
{
    abb_mostrar_nodos(arbol->raiz, mostrar);
}

/* Libera todos los nodos y el propio arbol */
void abb_liberar(Abb *arbol)
{
    if (arbol == NULL) {
        return;
    }
    abb_liberar_nodos(arbol->raiz, arbol->liberar);
    free(arbol);
}

/* ================= LISTA LIGADA ================= */

Lista *lista_crear(FuncionComparar comparar, FuncionLiberar liberar)
{
    Lista *lista = (Lista *)malloc(sizeof(Lista));
    if (lista != NULL) {
        lista->cabeza = NULL;
        lista->cantidad = 0;
        lista->comparar = comparar;
        lista->liberar = liberar;
    }
    return lista;
}

/* Agrega un dato al final. Devuelve 1 si lo logra, 0 si no */
int lista_agregar_final(Lista *lista, void *dato)
{
    NodoLista **ref = &lista->cabeza;
    NodoLista *nuevo = (NodoLista *)malloc(sizeof(NodoLista));

    if (nuevo == NULL) {
        return 0;
    }
    nuevo->dato = dato;
    nuevo->siguiente = NULL;

    while (*ref != NULL) {
        ref = &(*ref)->siguiente;
    }
    *ref = nuevo;
    lista->cantidad++;
    return 1;
}

void *lista_buscar(const Lista *lista, const void *clave)
{
    NodoLista *actual = lista->cabeza;

    while (actual != NULL) {
        if (lista->comparar(clave, actual->dato) == 0) {
            return actual->dato;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

/* Devuelve 1 si elimina el dato, 0 si no existe */
int lista_eliminar(Lista *lista, const void *clave)
{
    NodoLista **ref = &lista->cabeza;
    NodoLista *nodo;

    while (*ref != NULL && lista->comparar(clave, (*ref)->dato) != 0) {
        ref = &(*ref)->siguiente;
    }

    if (*ref == NULL) {
        return 0;
    }

    nodo = *ref;
    *ref = nodo->siguiente;
    if (lista->liberar != NULL) {
        lista->liberar(nodo->dato);
    }
    free(nodo);
    lista->cantidad--;
    return 1;
}

void lista_mostrar(const Lista *lista, FuncionMostrar mostrar)
{
    const NodoLista *actual = lista->cabeza;

    while (actual != NULL) {
        mostrar(actual->dato);
        actual = actual->siguiente;
    }
}

/* Libera todos los nodos y la propia lista */
void lista_liberar(Lista *lista)
{
    NodoLista *actual;
    NodoLista *siguiente;

    if (lista == NULL) {
        return;
    }
    actual = lista->cabeza;
    while (actual != NULL) {
        siguiente = actual->siguiente;
        if (lista->liberar != NULL) {
            lista->liberar(actual->dato);
        }
        free(actual);
        actual = siguiente;
    }
    free(lista);
}
