/*
 * ventas.c
 * Registro de ventas y pila de ventas (historial) de cada cliente.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "clientes.h"
#include "medicamentos.h"
#include "utilidades.h"
#include "ventas.h"

/* Contador para el numero de venta (001, 002, ...) */
static int contador_ventas = 0;

/* ---------- PILA ---------- */

/* Push: la venta nueva queda en el tope de la pila del cliente */
void apilar_venta(Cliente *cliente, Venta *venta)
{
    if (cliente == NULL || venta == NULL) {
        return;
    }
    venta->venta_sig = cliente->tope_ventas;
    cliente->tope_ventas = venta;
}

/* Libera todas las ventas de la pila del cliente (se usa antes de eliminarlo) */
void liberar_ventas_cliente(Cliente *cliente)
{
    Venta *actual;
    Venta *siguiente;

    if (cliente == NULL) {
        return;
    }
    actual = cliente->tope_ventas;
    while (actual != NULL) {
        siguiente = actual->venta_sig;
        lista_liberar(actual->detalle);
        free(actual);
        actual = siguiente;
    }
    cliente->tope_ventas = NULL;
}

/* ---------- AUXILIARES ---------- */

/* Pide un numero decimal mayor que cero. Devuelve -1 si el usuario lo deja vacio */
static double pedir_precio(const char *mensaje)
{
    char texto[30];
    char *fin;
    double valor;

    while (1) {
        leer_texto(mensaje, texto, sizeof(texto));
        if (texto[0] == '\0') {
            return -1;
        }
        valor = strtod(texto, &fin);
        if (*fin == '\0' && valor > 0) {
            return valor;
        }
        printf("Precio no valido. Ingrese un numero mayor que 0 (ejemplo: 2.50).\n");
    }
}

static void pedir_fecha_venta(char *destino, int tamanio)
{
    do {
        leer_texto_obligatorio("Fecha de la venta (dd/mm/aaaa): ", destino, tamanio);
        if (!medicamento_fecha_valida(destino)) {
            printf("Fecha no valida. Use el formato dd/mm/aaaa.\n");
        }
    } while (!medicamento_fecha_valida(destino));
}

static void detalle_mostrar(const void *dato)
{
    const DetalleVenta *linea = (const DetalleVenta *)dato;

    printf("   %-4s %-25s %4d x %8.2f = %9.2f\n",
           linea->codigo_medicamento, linea->nombre_medicamento,
           linea->cantidad, linea->precio_unitario,
           linea->cantidad * linea->precio_unitario);
}

/* Devuelve las unidades de un medicamento que ya estan en el detalle */
static int unidades_en_detalle(const Lista *detalle, const char *codigo)
{
    DetalleVenta *linea = (DetalleVenta *)lista_buscar(detalle, codigo);
    return (linea == NULL) ? 0 : linea->cantidad;
}

/* ---------- OPERACIONES ---------- */

void venta_mostrar(const Venta *venta)
{
    printf("\nVenta N. %s   Fecha: %s\n", venta->numero_venta, venta->fecha_venta);
    printf("   Cod  Medicamento               Cant   Precio     Subtotal\n");
    lista_mostrar(venta->detalle, detalle_mostrar);
    printf("   Total: %.2f\n", venta->total);
}

void registrar_venta(Abb *arbol_medicamentos, Cliente *cliente)
{
    Venta *venta;
    Medicamento *medicamento;
    DetalleVenta *linea;
    char codigo[4];
    char texto[10];
    int cantidad;
    int ya_pedidas;
    double precio;
    NodoLista *nodo;

    printf("\n--- REGISTRAR VENTA ---\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    if (contador_ventas >= 999) {
        printf("Se alcanzo el maximo de 999 ventas.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    venta = (Venta *)malloc(sizeof(Venta));
    if (venta == NULL) {
        printf("No hay memoria disponible.\n");
        return;
    }
    memset(venta, 0, sizeof(Venta));
    venta->detalle = lista_crear();
    if (venta->detalle == NULL) {
        printf("No hay memoria disponible.\n");
        free(venta);
        return;
    }
    venta->cliente_venta = cliente;
    pedir_fecha_venta(venta->fecha_venta, sizeof(venta->fecha_venta));

    /* Se agregan medicamentos hasta que el usuario deje el codigo vacio */
    while (1) {
        leer_texto("\nCodigo del medicamento (Enter para terminar): ", texto, sizeof(texto));
        if (texto[0] == '\0') {
            break;
        }
        if (!medicamento_validar_cod_unico(texto)) {
            printf("El codigo debe tener 3 digitos.\n");
            continue;
        }
        strcpy(codigo, texto);
        medicamento = buscar_medicamento(arbol_medicamentos, codigo);
        if (medicamento == NULL || medicamento->activo == 0) {
            printf("No existe un medicamento activo con ese codigo.\n");
            continue;
        }

        ya_pedidas = unidades_en_detalle(venta->detalle, codigo);
        printf("%s - disponibles: %d\n", medicamento->nombre_comercial,
               medicamento->cantidad_existente - ya_pedidas);
        cantidad = leer_entero("Cantidad: ");
        if (cantidad <= 0) {
            printf("Cantidad no valida.\n");
            continue;
        }
        if (cantidad + ya_pedidas > medicamento->cantidad_existente) {
            printf("No hay suficiente stock.\n");
            continue;
        }

        linea = (DetalleVenta *)lista_buscar(venta->detalle, codigo);
        if (linea != NULL) {
            /* El medicamento ya estaba en la venta: se suman las unidades */
            linea->cantidad += cantidad;
            printf("Se sumaron %d unidades (precio %.2f).\n", cantidad, linea->precio_unitario);
            continue;
        }

        precio = pedir_precio("Precio unitario: ");
        if (precio < 0) {
            printf("Medicamento no agregado.\n");
            continue;
        }
        linea = (DetalleVenta *)malloc(sizeof(DetalleVenta));
        if (linea == NULL) {
            printf("No hay memoria disponible.\n");
            break;
        }
        strcpy(linea->codigo_medicamento, codigo);
        strncpy(linea->nombre_medicamento, medicamento->nombre_comercial,
                sizeof(linea->nombre_medicamento) - 1);
        linea->nombre_medicamento[sizeof(linea->nombre_medicamento) - 1] = '\0';
        linea->cantidad = cantidad;
        linea->precio_unitario = precio;
        if (!lista_agregar_final(venta->detalle, codigo, linea)) {
            printf("No se pudo agregar el medicamento.\n");
            free(linea);
        }
    }

    if (venta->detalle->cantidad == 0) {
        printf("Venta cancelada: no se agrego ningun medicamento.\n");
        lista_liberar(venta->detalle);
        free(venta);
        return;
    }

    /* Se calcula el total y se descuenta el stock solo al confirmar la venta */
    venta->total = 0;
    for (nodo = venta->detalle->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        linea = (DetalleVenta *)nodo->dato;
        venta->total += linea->cantidad * linea->precio_unitario;
        medicamento = buscar_medicamento(arbol_medicamentos, linea->codigo_medicamento);
        if (medicamento != NULL) {
            medicamento->cantidad_existente -= linea->cantidad;
        }
    }

    contador_ventas++;
    sprintf(venta->numero_venta, "%03d", contador_ventas);
    apilar_venta(cliente, venta);

    printf("\nVenta registrada correctamente.");
    venta_mostrar(venta);
}

/* Recorre la pila desde el tope: primero la compra mas reciente */
void mostrar_historial_cliente(const Cliente *cliente)
{
    const Venta *actual;
    int numero_compras = 0;
    double total_gastado = 0;

    printf("\n--- HISTORIAL DE COMPRAS ---\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    if (cliente->tope_ventas == NULL) {
        printf("El cliente no tiene compras registradas.\n");
        return;
    }
    for (actual = cliente->tope_ventas; actual != NULL; actual = actual->venta_sig) {
        venta_mostrar(actual);
        numero_compras++;
        total_gastado += actual->total;
    }
    printf("\nCompras: %d   Total gastado: %.2f\n", numero_compras, total_gastado);
}
