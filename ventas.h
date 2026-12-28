/*
 * ventas.h
 * Estructura de ventas y funciones de la pila de ventas de cada cliente.
 * Cada cliente guarda el tope de su pila en Cliente.tope_ventas:
 * la venta mas reciente queda arriba y se enlaza con venta_sig.
 */

#ifndef VENTAS_H
#define VENTAS_H

#include "estructuras.h"
#include "medicamentos.h"
#include "clientes.h"

/* Una linea del detalle: se guarda en la lista de la venta (clave = codigo).
   Si se usan varios lotes de un medicamento, hay una linea por lote */
typedef struct DetalleVenta {
    char codigo_medicamento[4];
    char nombre_medicamento[50];
    char codigo_lote[20];
    int cantidad;
    double precio_unitario;
} DetalleVenta;

typedef struct Venta {
    Lista *detalle;           /* los medicamentos que compra el cliente, pueden ser mas de uno */
    char numero_venta[4];     /* numero de 3 digitos */
    Cliente *cliente_venta;
    char fecha_venta[11];     /* formato: dd/mm/aaaa */
    double total;
    struct Venta *venta_sig;  /* venta anterior del mismo cliente (debajo en la pila) */
} Venta;

/* Medicamento y cantidad pedidos en una venta o reserva (clave = codigo) */
typedef struct Pedido {
    char codigo_medicamento[4];
    int cantidad;
} Pedido;

/* Se guarda en la lista de reservas del cliente (clave = codigo_reserva) */
typedef struct Reserva {
    char codigo_reserva[4];   /* 3 digitos */
    char fecha_reserva[11];   /* formato: dd/mm/aaaa */
    Lista *medicamentos;      /* lista de Pedido */
} Reserva;

/* ---------- PILA DE VENTAS DEL CLIENTE ---------- */
void apilar_venta(Cliente *cliente, Venta *venta);
void liberar_ventas_cliente(Cliente *cliente);
void liberar_reservas_cliente(Cliente *cliente);

/* ---------- OPERACIONES (usan la consola) ---------- */
void venta_mostrar(const Venta *venta);
void registrar_venta(Abb *arbol_medicamentos, Cliente *cliente);
void consultar_venta(const Abb *arbol_clientes);
void mostrar_historial_cliente(const Cliente *cliente);
void registrar_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente);
void cancelar_reserva_inventario(Cliente *cliente);
void vender_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente);

/* Devuelve 1 si el medicamento aparece en alguna venta o reserva */
int medicamento_tiene_referencias(const Abb *arbol_clientes, const char *codigo);

#endif