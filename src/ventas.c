/*
 * ventas.c
 * Registro de ventas, pila de ventas (historial) y reservas de cada cliente.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/clientes.h"
#include "../include/medicamentos.h"
#include "../include/utilidades.h"
#include "../include/ventas.h"

/* Contador para el numero de venta (001, 002, ...) */
static int contador_ventas = 0;

/* Contador para el codigo de reserva (001, 002, ...) */
static int contador_reservas = 0;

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

/* Libera las reservas del cliente con sus medicamentos */
void liberar_reservas_cliente(Cliente *cliente)
{
    NodoLista *nodo;

    if (cliente == NULL || cliente->reservas == NULL) {
        return;
    }
    for (nodo = cliente->reservas->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        lista_liberar(((Reserva *)nodo->dato)->medicamentos);
    }
    lista_liberar(cliente->reservas);
    cliente->reservas = NULL;
}

/* ---------- AUXILIARES ---------- */

static void detalle_mostrar(const void *dato)
{
    const DetalleVenta *linea = (const DetalleVenta *)dato;

    printf("   %-4s %-25s %-12s %4d x %8.2f = %9.2f\n",
           linea->codigo_medicamento, linea->nombre_medicamento, linea->codigo_lote,
           linea->cantidad, linea->precio_unitario,
           linea->cantidad * linea->precio_unitario);
}

/* Pide medicamentos y cantidades hasta que el usuario deje el codigo vacio.
   Devuelve la lista de pedidos (puede estar vacia) o NULL si no hay memoria */
static Lista *pedir_medicamentos(const Abb *arbol_medicamentos)
{
    Lista *pedidos;
    Pedido *pedido;
    Medicamento *medicamento;
    char texto[10];
    int cantidad;
    int disponibles;

    pedidos = lista_crear();
    if (pedidos == NULL) {
        printf("No hay memoria disponible.\n");
        return NULL;
    }
    while (1) {
        leer_texto("\nCodigo del medicamento (Enter para terminar): ", texto, sizeof(texto));
        if (texto[0] == '\0') {
            return pedidos;
        }
        if (!medicamento_validar_cod_unico(texto)) {
            printf("El codigo debe tener 3 digitos.\n");
            continue;
        }
        medicamento = buscar_medicamento(arbol_medicamentos, texto);
        if (medicamento == NULL || medicamento->activo == 0) {
            printf("No existe un medicamento activo con ese codigo.\n");
            continue;
        }

        pedido = (Pedido *)lista_buscar(pedidos, texto);
        disponibles = medicamento_stock_disponible(medicamento);
        if (pedido != NULL) {
            disponibles -= pedido->cantidad;
        }
        printf("%s - precio: %.2f - disponibles: %d\n", medicamento->nombre_comercial,
               medicamento->precio_unitario, disponibles);
        cantidad = leer_entero("Cantidad: ");
        if (cantidad <= 0) {
            printf("Cantidad no valida.\n");
            continue;
        }
        if (cantidad > disponibles) {
            printf("No hay suficiente stock.\n");
            continue;
        }

        if (pedido != NULL) {
            /* El medicamento ya estaba en el pedido: se suman las unidades */
            pedido->cantidad += cantidad;
            continue;
        }
        pedido = (Pedido *)malloc(sizeof(Pedido));
        if (pedido == NULL) {
            printf("No hay memoria disponible.\n");
            continue;
        }
        strcpy(pedido->codigo_medicamento, medicamento->codigo_unico);
        pedido->cantidad = cantidad;
        if (!lista_agregar_final(pedidos, pedido->codigo_medicamento, pedido)) {
            printf("No se pudo agregar el medicamento.\n");
            free(pedido);
        }
    }
}

/* Devuelve el lote no caducado con unidades que caduca primero (NULL si no hay) */
static Lotes *lote_mas_proximo(const Medicamento *medicamento)
{
    NodoLista *nodo;
    Lotes *lote;
    Lotes *proximo = NULL;

    for (nodo = medicamento->lista_lotes->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        lote = (Lotes *)nodo->dato;
        if (lote->cantidad > 0 && !lote_caducado(lote) &&
            (proximo == NULL ||
             fecha_a_numero(lote->fecha_caducidad) < fecha_a_numero(proximo->fecha_caducidad))) {
            proximo = lote;
        }
    }
    return proximo;
}

/* Descuenta las unidades de los lotes y agrega una linea al detalle por cada lote usado.
   Devuelve 0 si no se pudo completar */
static int agregar_detalle(Venta *venta, Medicamento *medicamento, int cantidad)
{
    Lotes *lote;
    DetalleVenta *linea;

    while (cantidad > 0) {
        lote = lote_mas_proximo(medicamento);
        if (lote == NULL) {
            return 0;
        }
        linea = (DetalleVenta *)malloc(sizeof(DetalleVenta));
        if (linea == NULL) {
            return 0;
        }
        strcpy(linea->codigo_medicamento, medicamento->codigo_unico);
        strcpy(linea->nombre_medicamento, medicamento->nombre_comercial);
        strcpy(linea->codigo_lote, lote->codigo_lote);
        linea->cantidad = (cantidad < lote->cantidad) ? cantidad : lote->cantidad;
        linea->precio_unitario = medicamento->precio_unitario;
        if (!lista_agregar_final(venta->detalle, linea->codigo_medicamento, linea)) {
            free(linea);
            return 0;
        }
        lote->cantidad -= linea->cantidad;
        medicamento->cantidad_existente -= linea->cantidad;
        venta->total += linea->cantidad * linea->precio_unitario;
        cantidad -= linea->cantidad;
    }
    return 1;
}

/* Devuelve a los lotes las unidades de una venta que no se pudo completar */
static void devolver_stock(const Abb *arbol_medicamentos, const Lista *detalle)
{
    NodoLista *nodo;
    DetalleVenta *linea;
    Medicamento *medicamento;
    Lotes *lote;

    for (nodo = detalle->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        linea = (DetalleVenta *)nodo->dato;
        medicamento = buscar_medicamento(arbol_medicamentos, linea->codigo_medicamento);
        lote = (Lotes *)lista_buscar(medicamento->lista_lotes, linea->codigo_lote);
        lote->cantidad += linea->cantidad;
        medicamento->cantidad_existente += linea->cantidad;
    }
}

/* Comprueba el stock de todos los pedidos y genera la venta del cliente.
   Devuelve 1 si se registro */
static int generar_venta(const Abb *arbol_medicamentos, Cliente *cliente, const Lista *pedidos)
{
    Venta *venta;
    NodoLista *nodo;
    Pedido *pedido;
    Medicamento *medicamento;

    if (contador_ventas >= 999) {
        printf("Se alcanzo el maximo de 999 ventas.\n");
        return 0;
    }
    for (nodo = pedidos->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        pedido = (Pedido *)nodo->dato;
        medicamento = buscar_medicamento(arbol_medicamentos, pedido->codigo_medicamento);
        if (medicamento == NULL || medicamento->activo == 0) {
            printf("El medicamento %s no esta activo.\n", pedido->codigo_medicamento);
            return 0;
        }
        if (pedido->cantidad > medicamento_stock_disponible(medicamento)) {
            printf("No hay suficiente stock de %s.\n", medicamento->nombre_comercial);
            return 0;
        }
    }

    venta = (Venta *)malloc(sizeof(Venta));
    if (venta == NULL) {
        printf("No hay memoria disponible.\n");
        return 0;
    }
    memset(venta, 0, sizeof(Venta));
    venta->detalle = lista_crear();
    if (venta->detalle == NULL) {
        printf("No hay memoria disponible.\n");
        free(venta);
        return 0;
    }
    venta->cliente_venta = cliente;
    fecha_actual(venta->fecha_venta);

    for (nodo = pedidos->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        pedido = (Pedido *)nodo->dato;
        medicamento = buscar_medicamento(arbol_medicamentos, pedido->codigo_medicamento);
        if (!agregar_detalle(venta, medicamento, pedido->cantidad)) {
            printf("No se pudo completar la venta.\n");
            devolver_stock(arbol_medicamentos, venta->detalle);
            lista_liberar(venta->detalle);
            free(venta);
            return 0;
        }
    }

    contador_ventas++;
    sprintf(venta->numero_venta, "%03u", (unsigned)contador_ventas % 1000);
    apilar_venta(cliente, venta);

    printf("\nVenta registrada correctamente.");
    venta_mostrar(venta);
    return 1;
}

/* ---------- VENTAS ---------- */

void venta_mostrar(const Venta *venta)
{
    printf("\nVenta N. %s   Fecha: %s\n", venta->numero_venta, venta->fecha_venta);
    printf("   Cod  Medicamento               Lote         Cant   Precio     Subtotal\n");
    lista_mostrar(venta->detalle, detalle_mostrar);
    printf("   Total: %.2f\n", venta->total);
}

void registrar_venta(Abb *arbol_medicamentos, Cliente *cliente)
{
    Lista *pedidos;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |               _                                                |\n");
    printf("  |              |_) _  _ o __|_.__.._ \\  /_ .__|_ _.              |\n");
    printf("  |              | \\(/_(_||_> |_|(_||   \\/(/_| ||_(_|              |\n");
    printf("  |                     _|                                         |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    pedidos = pedir_medicamentos(arbol_medicamentos);
    if (pedidos == NULL) {
        return;
    }
    if (pedidos->cantidad == 0) {
        printf("Venta cancelada: no se agrego ningun medicamento.\n");
    } else {
        generar_venta(arbol_medicamentos, cliente, pedidos);
    }
    lista_liberar(pedidos);
}

/* Busca una venta por su numero en las pilas de todos los clientes */
static const Venta *buscar_venta(const NodoAbb *raiz, const char *numero)
{
    const Venta *venta;

    if (raiz == NULL) {
        return NULL;
    }
    for (venta = ((const Cliente *)raiz->dato)->tope_ventas; venta != NULL; venta = venta->venta_sig) {
        if (strcmp(venta->numero_venta, numero) == 0) {
            return venta;
        }
    }
    venta = buscar_venta(raiz->izq, numero);
    return (venta != NULL) ? venta : buscar_venta(raiz->der, numero);
}

void consultar_venta(const Abb *arbol_clientes)
{
    char numero[10];
    const Venta *venta;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |              _                                                 |\n");
    printf("  |             /  _ ._  _   |_|_ _.._ \\  /_ .__|_ _.              |\n");
    printf("  |             \\_(_)| |_>|_|| |_(_||   \\/(/_| ||_(_|              |\n");
    printf("  +----------------------------------------------------------------+\n");
    leer_texto("Numero de venta (3 digitos): ", numero, sizeof(numero));
    venta = buscar_venta(arbol_clientes->raiz, numero);
    if (venta == NULL) {
        printf("No existe una venta con ese numero.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", venta->cliente_venta->nombre, venta->cliente_venta->cedula);
    venta_mostrar(venta);
}

/* Recorre la pila desde el tope: primero la compra mas reciente */
void mostrar_historial_cliente(const Cliente *cliente)
{
    const Venta *actual;
    int numero_compras = 0;
    double total_gastado = 0;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                                     _                          |\n");
    printf("  |         |_|o __|_ _ ._o _.|  _| _  /  _ ._ _ ._ .__. _         |\n");
    printf("  |         | ||_> |_(_)| |(_|| (_|(/_ \\_(_)| | ||_)|(_|_>         |\n");
    printf("  |                                              |                 |\n");
    printf("  +----------------------------------------------------------------+\n");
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

/* ---------- RESERVAS DEL CLIENTE ---------- */

static void reserva_mostrar(const void *dato)
{
    const Reserva *reserva = (const Reserva *)dato;
    const NodoLista *nodo;
    const Pedido *pedido;

    printf("Reserva %s   Fecha: %s\n", reserva->codigo_reserva, reserva->fecha_reserva);
    for (nodo = reserva->medicamentos->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        pedido = (const Pedido *)nodo->dato;
        printf("   Medicamento: %s   Cantidad: %d\n", pedido->codigo_medicamento, pedido->cantidad);
    }
}

/* Muestra las reservas del cliente y pide el codigo de una. Devuelve NULL si no existe */
static Reserva *pedir_reserva(const Cliente *cliente)
{
    char codigo[10];
    Reserva *reserva;

    if (cliente->reservas == NULL || cliente->reservas->cantidad == 0) {
        printf("El cliente no tiene reservas.\n");
        return NULL;
    }
    lista_mostrar(cliente->reservas, reserva_mostrar);
    leer_texto("Codigo de la reserva: ", codigo, sizeof(codigo));
    reserva = (Reserva *)lista_buscar(cliente->reservas, codigo);
    if (reserva == NULL) {
        printf("El cliente no tiene una reserva con ese codigo.\n");
    }
    return reserva;
}

/* Quita la reserva de la lista del cliente y libera su memoria */
static void quitar_reserva(Cliente *cliente, Reserva *reserva)
{
    char codigo[4];

    strcpy(codigo, reserva->codigo_reserva);
    lista_liberar(reserva->medicamentos);
    lista_eliminar(cliente->reservas, codigo);
}

/* La reserva no descuenta stock: se descuenta al convertirla en venta */
void registrar_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente)
{
    Reserva *reserva;
    Lista *pedidos;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |             _                     _                            |\n");
    printf("  |            |_) _  _ o __|_.__.._ |_) _  _ _ ._  _.             |\n");
    printf("  |            | \\(/_(_||_> |_|(_||  | \\(/__>(/_|\\/(_|             |\n");
    printf("  |                   _|                                           |\n");
    printf("  |                       ___                                      |\n");
    printf("  |                 _| _   | ._    _ .__|_ _.._o _                 |\n");
    printf("  |                (_|(/_ _|_| |\\/(/_| ||_(_|| |(_)                |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    if (contador_reservas >= 999) {
        printf("Se alcanzo el maximo de 999 reservas.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    if (cliente->reservas == NULL) {
        cliente->reservas = lista_crear();
        if (cliente->reservas == NULL) {
            printf("No hay memoria disponible.\n");
            return;
        }
    }
    pedidos = pedir_medicamentos(arbol_medicamentos);
    if (pedidos == NULL) {
        return;
    }
    if (pedidos->cantidad == 0) {
        printf("Reserva cancelada: no se agrego ningun medicamento.\n");
        lista_liberar(pedidos);
        return;
    }

    reserva = (Reserva *)malloc(sizeof(Reserva));
    if (reserva == NULL) {
        printf("No hay memoria disponible.\n");
        lista_liberar(pedidos);
        return;
    }
    sprintf(reserva->codigo_reserva, "%03u", (unsigned)(contador_reservas + 1) % 1000);
    fecha_actual(reserva->fecha_reserva);
    reserva->medicamentos = pedidos;
    if (!lista_agregar_final(cliente->reservas, reserva->codigo_reserva, reserva)) {
        printf("No se pudo registrar la reserva.\n");
        lista_liberar(pedidos);
        free(reserva);
        return;
    }
    contador_reservas++;
    printf("Reserva registrada correctamente.\n");
    reserva_mostrar(reserva);
}

void cancelar_reserva_inventario(Cliente *cliente)
{
    Reserva *reserva;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |              _                   _                             |\n");
    printf("  |             /  _.._  _ _ | _.._ |_) _  _ _ ._  _.              |\n");
    printf("  |             \\_(_|| |(_(/_|(_||  | \\(/__>(/_|\\/(_|              |\n");
    printf("  |                       ___                                      |\n");
    printf("  |                 _| _   | ._    _ .__|_ _.._o _                 |\n");
    printf("  |                (_|(/_ _|_| |\\/(/_| ||_(_|| |(_)                |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    reserva = pedir_reserva(cliente);
    if (reserva != NULL) {
        quitar_reserva(cliente, reserva);
        printf("Reserva cancelada correctamente.\n");
    }
}

/* Convierte una reserva en venta. Si falta stock, la reserva se mantiene */
void vender_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente)
{
    Reserva *reserva;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                                 _                              |\n");
    printf("  |              \\  /_ ._  _| _ ._ |_) _  _ _ ._  _.               |\n");
    printf("  |               \\/(/_| |(_|(/_|  | \\(/__>(/_|\\/(_|               |\n");
    printf("  |                       ___                                      |\n");
    printf("  |                 _| _   | ._    _ .__|_ _.._o _                 |\n");
    printf("  |                (_|(/_ _|_| |\\/(/_| ||_(_|| |(_)                |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    reserva = pedir_reserva(cliente);
    if (reserva == NULL) {
        return;
    }
    if (generar_venta(arbol_medicamentos, cliente, reserva->medicamentos)) {
        quitar_reserva(cliente, reserva);
    } else {
        printf("La reserva se mantiene.\n");
    }
}

/* ---------- REFERENCIAS ---------- */

/* Indica si un cliente del subarbol compro o reservo el medicamento */
static int hay_referencias(const NodoAbb *raiz, const char *codigo)
{
    const Cliente *cliente;
    const Venta *venta;
    const NodoLista *nodo;

    if (raiz == NULL) {
        return 0;
    }
    cliente = (const Cliente *)raiz->dato;
    for (venta = cliente->tope_ventas; venta != NULL; venta = venta->venta_sig) {
        if (lista_buscar(venta->detalle, codigo) != NULL) {
            return 1;
        }
    }
    if (cliente->reservas != NULL) {
        for (nodo = cliente->reservas->cabeza; nodo != NULL; nodo = nodo->siguiente) {
            if (lista_buscar(((const Reserva *)nodo->dato)->medicamentos, codigo) != NULL) {
                return 1;
            }
        }
    }
    return hay_referencias(raiz->izq, codigo) || hay_referencias(raiz->der, codigo);
}

int medicamento_tiene_referencias(const Abb *arbol_clientes, const char *codigo)
{
    return hay_referencias(arbol_clientes->raiz, codigo);
}
