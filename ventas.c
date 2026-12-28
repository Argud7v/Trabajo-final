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

static void pedir_fecha_venta(char *destino)
{
    char entrada[50];

    do {
        leer_texto_obligatorio("Fecha de la venta (dd/mm/aaaa): ", entrada, sizeof(entrada));
        if (!medicamento_fecha_valida(entrada)) {
            printf("Fecha no valida. Use el formato dd/mm/aaaa.\n");
        }
    } while (!medicamento_fecha_valida(entrada));
    strcpy(destino, entrada);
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

/* Convierte una fecha dd/mm/aaaa al numero aaaammdd para poder compararla */
static int fecha_a_numero(const char *fecha)
{
    int dia = 0;
    int mes = 0;
    int anio = 0;

    sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio);
    return anio * 10000 + mes * 100 + dia;
}

/* Descuenta las unidades vendidas de los lotes: primero el que caduca antes */
static void descontar_lotes(Medicamento *medicamento, int cantidad)
{
    NodoLista *nodo;
    Lotes *lote;
    Lotes *lote_proximo;
    int unidades;

    while (cantidad > 0) {
        lote_proximo = NULL;
        for (nodo = medicamento->lista_lotes->cabeza; nodo != NULL; nodo = nodo->siguiente) {
            lote = (Lotes *)nodo->dato;
            if (lote->cantidad > 0 &&
                (lote_proximo == NULL ||
                 fecha_a_numero(lote->fecha_caducidad) < fecha_a_numero(lote_proximo->fecha_caducidad))) {
                lote_proximo = lote;
            }
        }
        if (lote_proximo == NULL) {
            return;
        }
        unidades = (cantidad < lote_proximo->cantidad) ? cantidad : lote_proximo->cantidad;
        lote_proximo->cantidad -= unidades;
        cantidad -= unidades;
    }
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
    pedir_fecha_venta(venta->fecha_venta);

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
        if (cantidad > medicamento->cantidad_existente - ya_pedidas) {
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
            descontar_lotes(medicamento, linea->cantidad);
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

/* ---------- RESERVAS DEL CLIENTE ---------- */

/* Pide el codigo de un medicamento reservado por el cliente.
   Devuelve la reserva o NULL si no existe */
static Reserva *pedir_reserva(const Cliente *cliente)
{
    char texto[10];
    Reserva *reserva;

    if (cliente->reservas == NULL || cliente->reservas->cantidad == 0) {
        printf("El cliente no tiene reservas.\n");
        return NULL;
    }
    leer_texto("Codigo del medicamento: ", texto, sizeof(texto));
    if (!medicamento_validar_cod_unico(texto)) {
        printf("El codigo debe tener 3 digitos.\n");
        return NULL;
    }
    reserva = (Reserva *)lista_buscar(cliente->reservas, texto);
    if (reserva == NULL) {
        printf("El cliente no tiene reservas de este medicamento.\n");
    }
    return reserva;
}

/* Aparta unidades para el cliente: dejan de estar disponibles para otras ventas */
void registrar_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente)
{
    char texto[10];
    Medicamento *medicamento;
    Reserva *reserva;
    int cantidad;

    printf("\n--- REGISTRAR RESERVA DE INVENTARIO ---\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    leer_texto("Codigo del medicamento: ", texto, sizeof(texto));
    if (!medicamento_validar_cod_unico(texto)) {
        printf("El codigo debe tener 3 digitos.\n");
        return;
    }
    medicamento = buscar_medicamento(arbol_medicamentos, texto);
    if (medicamento == NULL || medicamento->activo == 0) {
        printf("No existe un medicamento activo con ese codigo.\n");
        return;
    }

    printf("%s - disponibles: %d\n", medicamento->nombre_comercial,
           medicamento->cantidad_existente);
    cantidad = leer_entero("Cantidad a reservar: ");
    if (cantidad <= 0) {
        printf("Cantidad no valida.\n");
        return;
    }
    if (cantidad > medicamento->cantidad_existente) {
        printf("No hay suficiente stock.\n");
        return;
    }

    if (cliente->reservas == NULL) {
        cliente->reservas = lista_crear();
        if (cliente->reservas == NULL) {
            printf("No hay memoria disponible.\n");
            return;
        }
    }
    reserva = (Reserva *)lista_buscar(cliente->reservas, medicamento->codigo_unico);
    if (reserva != NULL) {
        /* Ya tenia una reserva de este medicamento: se suman las unidades */
        reserva->cantidad += cantidad;
    } else {
        reserva = (Reserva *)malloc(sizeof(Reserva));
        if (reserva == NULL) {
            printf("No hay memoria disponible.\n");
            return;
        }
        strcpy(reserva->codigo_medicamento, medicamento->codigo_unico);
        reserva->cantidad = cantidad;
        if (!lista_agregar_final(cliente->reservas, reserva->codigo_medicamento, reserva)) {
            printf("No se pudo registrar la reserva.\n");
            free(reserva);
            return;
        }
    }

    /* Se descuenta el stock de inmediato; los lotes se descuentan al vender */
    medicamento->cantidad_existente -= cantidad;
    medicamento->cantidad_reservada += cantidad;
    printf("Reserva registrada correctamente.\n");
}

void cancelar_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente)
{
    Medicamento *medicamento;
    Reserva *reserva;
    int cantidad;

    printf("\n--- CANCELAR RESERVA DE INVENTARIO ---\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    reserva = pedir_reserva(cliente);
    if (reserva == NULL) {
        return;
    }
    medicamento = buscar_medicamento(arbol_medicamentos, reserva->codigo_medicamento);
    if (medicamento == NULL) {
        printf("No existe un medicamento con ese codigo.\n");
        return;
    }

    printf("%s - reservadas: %d\n", medicamento->nombre_comercial, reserva->cantidad);
    cantidad = leer_entero("Cantidad a cancelar: ");
    if (cantidad <= 0 || cantidad > reserva->cantidad) {
        printf("Cantidad no valida.\n");
        return;
    }

    /* Se devuelve el stock al inventario */
    medicamento->cantidad_existente += cantidad;
    medicamento->cantidad_reservada -= cantidad;
    reserva->cantidad -= cantidad;
    if (reserva->cantidad == 0) {
        lista_eliminar(cliente->reservas, medicamento->codigo_unico);
    }
    printf("Reserva cancelada correctamente.\n");
}

/* Convierte en venta toda la reserva de un medicamento */
void vender_reserva_inventario(Abb *arbol_medicamentos, Cliente *cliente)
{
    Medicamento *medicamento;
    Reserva *reserva;
    Venta *venta;
    DetalleVenta *linea;
    double precio;

    printf("\n--- VENDER RESERVA DE INVENTARIO ---\n");
    if (cliente == NULL) {
        printf("No hay un cliente en atencion.\n");
        return;
    }
    if (contador_ventas >= 999) {
        printf("Se alcanzo el maximo de 999 ventas.\n");
        return;
    }
    printf("Cliente: %s (%s)\n", cliente->nombre, cliente->cedula);

    reserva = pedir_reserva(cliente);
    if (reserva == NULL) {
        return;
    }
    medicamento = buscar_medicamento(arbol_medicamentos, reserva->codigo_medicamento);
    if (medicamento == NULL || medicamento->activo == 0) {
        printf("No existe un medicamento activo con ese codigo.\n");
        return;
    }

    printf("%s - reservadas: %d\n", medicamento->nombre_comercial, reserva->cantidad);
    precio = pedir_precio("Precio unitario (Enter para cancelar): ");
    if (precio < 0) {
        printf("Venta cancelada: la reserva se mantiene.\n");
        return;
    }

    venta = (Venta *)malloc(sizeof(Venta));
    linea = (DetalleVenta *)malloc(sizeof(DetalleVenta));
    if (venta == NULL || linea == NULL) {
        printf("No hay memoria disponible.\n");
        free(venta);
        free(linea);
        return;
    }
    memset(venta, 0, sizeof(Venta));
    strcpy(linea->codigo_medicamento, medicamento->codigo_unico);
    strcpy(linea->nombre_medicamento, medicamento->nombre_comercial);
    linea->cantidad = reserva->cantidad;
    linea->precio_unitario = precio;

    venta->detalle = lista_crear();
    if (venta->detalle == NULL ||
        !lista_agregar_final(venta->detalle, linea->codigo_medicamento, linea)) {
        printf("No hay memoria disponible.\n");
        lista_liberar(venta->detalle);
        free(linea);
        free(venta);
        return;
    }
    venta->cliente_venta = cliente;
    venta->total = linea->cantidad * linea->precio_unitario;
    pedir_fecha_venta(venta->fecha_venta);

    /* El stock ya se desconto al reservar: aqui solo salen las unidades de los lotes */
    medicamento->cantidad_reservada -= linea->cantidad;
    descontar_lotes(medicamento, linea->cantidad);
    lista_eliminar(cliente->reservas, medicamento->codigo_unico);

    contador_ventas++;
    sprintf(venta->numero_venta, "%03d", contador_ventas);
    apilar_venta(cliente, venta);

    printf("\nVenta registrada correctamente.");
    venta_mostrar(venta);
}
