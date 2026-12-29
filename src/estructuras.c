/*
 * estructuras.c
 * Implementacion del ABB y de la lista ligada.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdlib.h>
#include <string.h>
#include "../include/estructuras.h"

/* ================= ABB ================= */

/* Funciones internas del arbol (trabajan sobre los nodos) */
static NodoAbb *crear_nodo(const char *clave, void *dato);
static NodoAbb *insertar(NodoAbb *raiz, const char *clave, void *dato, int *insertado);
static NodoAbb *encontrar_minimo(NodoAbb *nodo);
static NodoAbb *eliminar_nodo(NodoAbb *raiz, const char *clave, int *eliminado);
static void recorrido_inorden(NodoAbb *raiz, FuncionMostrar mostrar);
static void liberar_arbol(NodoAbb *raiz);

/* Crear un nuevo nodo */
static NodoAbb *crear_nodo(const char *clave, void *dato)
{
    NodoAbb *nuevo = (NodoAbb *)malloc(sizeof(NodoAbb));
    if (nuevo == NULL) {
        return NULL;
    }
    strncpy(nuevo->clave, clave, TAM_CLAVE - 1);
    nuevo->clave[TAM_CLAVE - 1] = '\0';
    nuevo->dato = dato;
    nuevo->izq = NULL;
    nuevo->der = NULL;
    return nuevo;
}

/* Insertar un dato en el ABB segun su clave */
static NodoAbb *insertar(NodoAbb *raiz, const char *clave, void *dato, int *insertado)
{
    if (raiz == NULL) {
        raiz = crear_nodo(clave, dato);
        if (raiz != NULL) {
            *insertado = 1;
        }
        return raiz;
    }
    if (strcmp(clave, raiz->clave) < 0) {
        raiz->izq = insertar(raiz->izq, clave, dato, insertado);
    } else if (strcmp(clave, raiz->clave) > 0) {
        raiz->der = insertar(raiz->der, clave, dato, insertado);
    }
    /* Si la clave ya existe no se inserta */
    return raiz;
}

/* Encuentra el nodo con menor clave en un subarbol (sucesor inorden) */
static NodoAbb *encontrar_minimo(NodoAbb *nodo)
{
    NodoAbb *actual = nodo;
    while (actual != NULL && actual->izq != NULL) {
        actual = actual->izq;
    }
    return actual;
}

/* Eliminar un nodo segun su caso: hoja, 1 hijo o 2 hijos */
static NodoAbb *eliminar_nodo(NodoAbb *raiz, const char *clave, int *eliminado)
{
    NodoAbb *temp;
    NodoAbb *sucesor;

    /* Caso base: el arbol esta vacio o el nodo no existe */
    if (raiz == NULL) {
        return NULL;
    }

    /* Busqueda recursiva */
    if (strcmp(clave, raiz->clave) < 0) {
        raiz->izq = eliminar_nodo(raiz->izq, clave, eliminado);
    } else if (strcmp(clave, raiz->clave) > 0) {
        raiz->der = eliminar_nodo(raiz->der, clave, eliminado);
    } else {
        /* Nodo encontrado: verificar los 3 casos */

        /* CASO 1: nodo hoja */
        if (raiz->izq == NULL && raiz->der == NULL) {
            free(raiz->dato);
            free(raiz);
            *eliminado = 1;
            return NULL;
        }
        /* CASO 2: solo tiene hijo derecho */
        else if (raiz->izq == NULL) {
            temp = raiz->der;
            free(raiz->dato);
            free(raiz);
            *eliminado = 1;
            return temp;
        }
        /* CASO 2: solo tiene hijo izquierdo */
        else if (raiz->der == NULL) {
            temp = raiz->izq;
            free(raiz->dato);
            free(raiz);
            *eliminado = 1;
            return temp;
        }
        /* CASO 3: tiene 2 hijos, se reemplaza por su sucesor */
        else {
            sucesor = encontrar_minimo(raiz->der);

            /* Se copian la clave y el dato del sucesor al nodo a borrar */
            free(raiz->dato);
            strcpy(raiz->clave, sucesor->clave);
            raiz->dato = sucesor->dato;

            /* El dato ya lo tiene raiz, asi que el sucesor no debe liberarlo */
            sucesor->dato = NULL;

            /* Se elimina el sucesor (es hoja o tiene 1 hijo derecho) */
            raiz->der = eliminar_nodo(raiz->der, raiz->clave, eliminado);
        }
    }
    return raiz;
}

/* Recorrido inorden: muestra los datos de menor a mayor clave */
static void recorrido_inorden(NodoAbb *raiz, FuncionMostrar mostrar)
{
    if (raiz != NULL) {
        recorrido_inorden(raiz->izq, mostrar);
        mostrar(raiz->dato);
        recorrido_inorden(raiz->der, mostrar);
    }
}

/* Liberar toda la memoria del arbol */
static void liberar_arbol(NodoAbb *raiz)
{
    if (raiz != NULL) {
        liberar_arbol(raiz->izq);
        liberar_arbol(raiz->der);
        free(raiz->dato);
        free(raiz);
    }
}

/* ---------- Funciones publicas del ABB ---------- */

Abb *abb_crear(void)
{
    Abb *arbol = (Abb *)malloc(sizeof(Abb));
    if (arbol != NULL) {
        arbol->raiz = NULL;
        arbol->cantidad = 0;
    }
    return arbol;
}

/* Devuelve 1 si inserta, 0 si la clave ya existe o no hay memoria */
int abb_insertar(Abb *arbol, const char *clave, void *dato)
{
    int insertado = 0;

    arbol->raiz = insertar(arbol->raiz, clave, dato, &insertado);
    if (insertado) {
        arbol->cantidad++;
    }
    return insertado;
}

/* Devuelve el dato encontrado o NULL si no existe */
void *abb_buscar(const Abb *arbol, const char *clave)
{
    NodoAbb *actual = arbol->raiz;

    while (actual != NULL) {
        if (strcmp(clave, actual->clave) == 0) {
            return actual->dato;
        }
        if (strcmp(clave, actual->clave) < 0) {
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }
    return NULL;
}

/* Devuelve 1 si elimina el dato, 0 si no existe */
int abb_eliminar(Abb *arbol, const char *clave)
{
    int eliminado = 0;

    arbol->raiz = eliminar_nodo(arbol->raiz, clave, &eliminado);
    if (eliminado) {
        arbol->cantidad--;
    }
    return eliminado;
}

void abb_mostrar_inorden(const Abb *arbol, FuncionMostrar mostrar)
{
    recorrido_inorden(arbol->raiz, mostrar);
}

void abb_liberar(Abb *arbol)
{
    if (arbol != NULL) {
        liberar_arbol(arbol->raiz);
        free(arbol);
    }
}

/* ================= LISTA LIGADA ================= */

Lista *lista_crear(void)
{
    Lista *lista = (Lista *)malloc(sizeof(Lista));
    if (lista != NULL) {
        lista->cabeza = NULL;
        lista->cantidad = 0;
    }
    return lista;
}

/* Agrega un dato al final. Devuelve 1 si lo logra, 0 si no hay memoria */
int lista_agregar_final(Lista *lista, const char *clave, void *dato)
{
    NodoLista *nuevo;
    NodoLista *actual;

    nuevo = (NodoLista *)malloc(sizeof(NodoLista));
    if (nuevo == NULL) {
        return 0;
    }
    strncpy(nuevo->clave, clave, TAM_CLAVE - 1);
    nuevo->clave[TAM_CLAVE - 1] = '\0';
    nuevo->dato = dato;
    nuevo->siguiente = NULL;

    if (lista->cabeza == NULL) {
        lista->cabeza = nuevo;
    } else {
        actual = lista->cabeza;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }
    lista->cantidad++;
    return 1;
}

/* Devuelve el dato encontrado o NULL si no existe */
void *lista_buscar(const Lista *lista, const char *clave)
{
    NodoLista *actual = lista->cabeza;

    while (actual != NULL) {
        if (strcmp(clave, actual->clave) == 0) {
            return actual->dato;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

/* Devuelve 1 si elimina el dato, 0 si no existe */
int lista_eliminar(Lista *lista, const char *clave)
{
    NodoLista *actual = lista->cabeza;
    NodoLista *anterior = NULL;

    while (actual != NULL && strcmp(clave, actual->clave) != 0) {
        anterior = actual;
        actual = actual->siguiente;
    }

    if (actual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        lista->cabeza = actual->siguiente;   /* era el primero */
    } else {
        anterior->siguiente = actual->siguiente;
    }
    free(actual->dato);
    free(actual);
    lista->cantidad--;
    return 1;
}

void lista_mostrar(const Lista *lista, FuncionMostrar mostrar)
{
    NodoLista *actual = lista->cabeza;

    while (actual != NULL) {
        mostrar(actual->dato);
        actual = actual->siguiente;
    }
}

/* Libera todos los nodos, sus datos y la propia lista */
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
        free(actual->dato);
        free(actual);
        actual = siguiente;
    }
    free(lista);
}
