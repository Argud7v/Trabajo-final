/*
 * stats.c
 * Reportes de ventas e inventario: se muestran en pantalla y se guardan en .txt.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "clientes.h"
#include "medicamentos.h"
#include "utilidades.h"
#include "ventas.h"
#include "stats.h"

/* Unidades vendidas de un medicamento (clave = codigo) */
typedef struct Vendido {
    char codigo_medicamento[4];
    char nombre_medicamento[50];
    int cantidad;
} Vendido;

/* ---------- AUXILIARES ---------- */

/* Escribe el mismo texto en la pantalla y en el archivo */
static void escribir(FILE *archivo, const char *formato, ...)
{
    va_list datos;

    va_start(datos, formato);
    vprintf(formato, datos);
    va_end(datos);

    va_start(datos, formato);
    vfprintf(archivo, formato, datos);
    va_end(datos);
}

/* Crea el archivo del reporte y escribe en el su titulo (en pantalla va el arte ASCII). Devuelve NULL si no se pudo crear */
static FILE *abrir_reporte(const char *nombre_archivo, const char *titulo)
{
    char hoy[11];
    FILE *archivo = fopen(nombre_archivo, "w");

    if (archivo == NULL) {
        printf("No se pudo crear el archivo %s.\n", nombre_archivo);
        return NULL;
    }
    fecha_actual(hoy);
    printf("\n");
    fprintf(archivo, "--- %s ---\n", titulo);
    escribir(archivo, "Fecha del reporte: %s\n\n", hoy);
    return archivo;
}

static void cerrar_reporte(FILE *archivo, const char *nombre_archivo)
{
    fclose(archivo);
    printf("\nReporte guardado en %s\n", nombre_archivo);
}

/* Convierte una fecha dd/mm/aaaa en un numero de dias, para poder restar fechas */
static int fecha_a_dias(const char *fecha)
{
    int numero = fecha_a_numero(fecha);
    int anio = numero / 10000;
    int mes = numero / 100 % 100;
    int dia = numero % 100;

    /* El anio se cuenta desde marzo para que febrero quede al final */
    if (mes <= 2) {
        anio--;
        mes += 12;
    }
    return 365 * anio + anio / 4 - anio / 100 + anio / 400 + (153 * (mes - 3) + 2) / 5 + dia;
}

static void pedir_fecha_reporte(const char *mensaje, char *destino)
{
    char entrada[50];

    do {
        leer_texto_obligatorio(mensaje, entrada, sizeof(entrada));
        if (!medicamento_fecha_valida(entrada)) {
            printf("Fecha no valida. Use el formato dd/mm/aaaa.\n");
        }
    } while (!medicamento_fecha_valida(entrada));
    strcpy(destino, entrada);
}

/* ---------- TOP 5 MEDICAMENTOS ---------- */

/* Suma en la lista las unidades vendidas a los clientes del subarbol.
   Devuelve 0 si no hay memoria */
static int sumar_vendidos(const NodoAbb *raiz, Lista *vendidos)
{
    const Venta *venta;
    const NodoLista *nodo;
    const DetalleVenta *linea;
    Vendido *vendido;

    if (raiz == NULL) {
        return 1;
    }
    for (venta = ((const Cliente *)raiz->dato)->tope_ventas; venta != NULL; venta = venta->venta_sig) {
        for (nodo = venta->detalle->cabeza; nodo != NULL; nodo = nodo->siguiente) {
            linea = (const DetalleVenta *)nodo->dato;
            vendido = (Vendido *)lista_buscar(vendidos, linea->codigo_medicamento);
            if (vendido == NULL) {
                vendido = (Vendido *)malloc(sizeof(Vendido));
                if (vendido == NULL) {
                    return 0;
                }
                strcpy(vendido->codigo_medicamento, linea->codigo_medicamento);
                strcpy(vendido->nombre_medicamento, linea->nombre_medicamento);
                vendido->cantidad = 0;
                if (!lista_agregar_final(vendidos, vendido->codigo_medicamento, vendido)) {
                    free(vendido);
                    return 0;
                }
            }
            vendido->cantidad += linea->cantidad;
        }
    }
    return sumar_vendidos(raiz->izq, vendidos) && sumar_vendidos(raiz->der, vendidos);
}

/* Devuelve el medicamento con mas unidades vendidas de la lista */
static Vendido *mas_vendido(const Lista *vendidos)
{
    const NodoLista *nodo;
    Vendido *actual;
    Vendido *mayor = NULL;

    for (nodo = vendidos->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        actual = (Vendido *)nodo->dato;
        if (mayor == NULL || actual->cantidad > mayor->cantidad) {
            mayor = actual;
        }
    }
    return mayor;
}

void reporte_top_medicamentos(const Abb *arbol_clientes)
{
    const char *nombre_archivo = "top_medicamentos.txt";
    FILE *archivo;
    Lista *vendidos;
    Vendido *vendido;
    char codigo[4];
    int puesto;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |        ___       _                                             |\n");
    printf("  |         | _ ._  |_  |\\/| _  _|o _ _.._ _  _ .__|_ _  _         |\n");
    printf("  |         |(_)|_)  _) |  |(/_(_||(_(_|| | |(/_| ||_(_)_>         |\n");
    printf("  |             |                                                  |\n");
    printf("  |                ._ _  _. _ \\  /_ ._  _|o _| _  _                |\n");
    printf("  |                | | |(_|_>  \\/(/_| |(_||(_|(_)_>                |\n");
    printf("  +----------------------------------------------------------------+\n");
    vendidos = lista_crear();
    if (vendidos == NULL || !sumar_vendidos(arbol_clientes->raiz, vendidos)) {
        printf("No hay memoria disponible.\n");
        lista_liberar(vendidos);
        return;
    }
    archivo = abrir_reporte(nombre_archivo, "TOP 5 MEDICAMENTOS MAS VENDIDOS");
    if (archivo == NULL) {
        lista_liberar(vendidos);
        return;
    }

    if (vendidos->cantidad == 0) {
        escribir(archivo, "No hay ventas registradas.\n");
    }
    for (puesto = 1; puesto <= 5 && vendidos->cantidad > 0; puesto++) {
        vendido = mas_vendido(vendidos);
        escribir(archivo, "%d. %-4s %-30s %6d unidades\n", puesto, vendido->codigo_medicamento,
                 vendido->nombre_medicamento, vendido->cantidad);
        /* Se quita de la lista para encontrar el siguiente */
        strcpy(codigo, vendido->codigo_medicamento);
        lista_eliminar(vendidos, codigo);
    }
    cerrar_reporte(archivo, nombre_archivo);
    lista_liberar(vendidos);
}

/* ---------- STOCK MINIMO ---------- */

/* Escribe los medicamentos activos con stock bajo. Devuelve cuantos encontro */
static int escribir_stock_bajo(const NodoAbb *raiz, FILE *archivo)
{
    const Medicamento *medicamento;
    int encontrados;
    int disponibles;

    if (raiz == NULL) {
        return 0;
    }
    encontrados = escribir_stock_bajo(raiz->izq, archivo);
    medicamento = (const Medicamento *)raiz->dato;
    disponibles = medicamento_stock_disponible(medicamento);
    if (medicamento->activo && disponibles < STOCK_MINIMO) {
        escribir(archivo, "%-4s %-30s %6d unidades\n", medicamento->codigo_unico,
                 medicamento->nombre_comercial, disponibles);
        encontrados++;
    }
    return encontrados + escribir_stock_bajo(raiz->der, archivo);
}

void reporte_stock_minimo(const Abb *arbol_medicamentos)
{
    const char *nombre_archivo = "stock_minimo.txt";
    FILE *archivo;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                                                 __             |\n");
    printf("  |    |\\/| _  _|o _ _.._ _  _ .__|_ _  _  _ _ ._  (__|_ _  _|     |\n");
    printf("  |    |  |(/_(_||(_(_|| | |(/_| ||_(_)_> (_(_)| | __)|_(_)(_|<    |\n");
    printf("  |           ___    _                                             |\n");
    printf("  |            | .__|__ ._o _ ._  _.| |\\/|o._ o._ _  _             |\n");
    printf("  |           _|_| ||(/_| |(_)|  (_|| |  ||| ||| | |(_)            |\n");
    printf("  +----------------------------------------------------------------+\n");
    archivo = abrir_reporte(nombre_archivo, "MEDICAMENTOS CON STOCK INFERIOR AL MINIMO");
    if (archivo == NULL) {
        return;
    }
    escribir(archivo, "Stock minimo: %d unidades (no se cuentan los lotes caducados)\n\n", STOCK_MINIMO);
    if (escribir_stock_bajo(arbol_medicamentos->raiz, archivo) == 0) {
        escribir(archivo, "No hay medicamentos con stock inferior al minimo.\n");
    }
    cerrar_reporte(archivo, nombre_archivo);
}

/* ---------- INGRESOS POR FECHAS ---------- */

/* Suma el total de las ventas del subarbol hechas entre las dos fechas (aaaammdd) */
static double sumar_ingresos(const NodoAbb *raiz, int desde, int hasta, int *numero_ventas)
{
    const Venta *venta;
    double ingresos = 0;
    int fecha;

    if (raiz == NULL) {
        return 0;
    }
    for (venta = ((const Cliente *)raiz->dato)->tope_ventas; venta != NULL; venta = venta->venta_sig) {
        fecha = fecha_a_numero(venta->fecha_venta);
        if (fecha >= desde && fecha <= hasta) {
            ingresos += venta->total;
            (*numero_ventas)++;
        }
    }
    return ingresos + sumar_ingresos(raiz->izq, desde, hasta, numero_ventas)
                    + sumar_ingresos(raiz->der, desde, hasta, numero_ventas);
}

void reporte_ingresos(const Abb *arbol_clientes)
{
    const char *nombre_archivo = "ingresos_ventas.txt";
    FILE *archivo;
    char desde[11];
    char hasta[11];
    int numero_ventas = 0;
    double ingresos;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |         ___                                                    |\n");
    printf("  |          | ._  _ .__  _ _  _ ._  _ ._ \\  /_ .__|_ _. _         |\n");
    printf("  |         _|_| |(_||(/__>(_)_> |_)(_)|   \\/(/_| ||_(_|_>         |\n");
    printf("  |                _|            |                                 |\n");
    printf("  +----------------------------------------------------------------+\n");
    pedir_fecha_reporte("Fecha inicial (dd/mm/aaaa): ", desde);
    pedir_fecha_reporte("Fecha final (dd/mm/aaaa): ", hasta);
    if (fecha_a_numero(desde) > fecha_a_numero(hasta)) {
        printf("La fecha inicial no puede ser posterior a la final.\n");
        return;
    }
    archivo = abrir_reporte(nombre_archivo, "INGRESOS POR VENTAS");
    if (archivo == NULL) {
        return;
    }
    ingresos = sumar_ingresos(arbol_clientes->raiz, fecha_a_numero(desde),
                              fecha_a_numero(hasta), &numero_ventas);
    escribir(archivo, "Desde: %s   Hasta: %s\n", desde, hasta);
    escribir(archivo, "Numero de ventas: %d\n", numero_ventas);
    escribir(archivo, "Total de ingresos: %.2f\n", ingresos);
    cerrar_reporte(archivo, nombre_archivo);
}

/* ---------- CADUCIDAD DE LOTES ---------- */

/* Escribe los lotes con unidades que ya caducaron (caducados = 1) o que caducan
   en DIAS_POR_CADUCAR dias o menos (caducados = 0). Devuelve cuantos encontro */
static int escribir_lotes(const NodoAbb *raiz, FILE *archivo, int caducados)
{
    const Medicamento *medicamento;
    const NodoLista *nodo;
    const Lotes *lote;
    char hoy[11];
    int dias;
    int encontrados;

    if (raiz == NULL) {
        return 0;
    }
    encontrados = escribir_lotes(raiz->izq, archivo, caducados);
    medicamento = (const Medicamento *)raiz->dato;
    fecha_actual(hoy);
    for (nodo = medicamento->lista_lotes->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        lote = (const Lotes *)nodo->dato;
        dias = fecha_a_dias(lote->fecha_caducidad) - fecha_a_dias(hoy);
        if (lote->cantidad > 0 && lote_caducado(lote) == caducados && dias <= DIAS_POR_CADUCAR) {
            escribir(archivo, "%-4s %-30s Lote: %-12s Caducidad: %s   Cantidad: %d\n",
                     medicamento->codigo_unico, medicamento->nombre_comercial,
                     lote->codigo_lote, lote->fecha_caducidad, lote->cantidad);
            encontrados++;
        }
    }
    return encontrados + escribir_lotes(raiz->der, archivo, caducados);
}

void reporte_caducidad(const Abb *arbol_medicamentos)
{
    const char *nombre_archivo = "lotes_caducidad.txt";
    FILE *archivo;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                          _                                     |\n");
    printf("  |            |  __|_ _  _ /  _. _|    _ _. _| _  _               |\n");
    printf("  |            |_(_)|_(/__> \\_(_|(_||_|(_(_|(_|(_)_> \\/            |\n");
    printf("  |                                                  /             |\n");
    printf("  |           _                        _                           |\n");
    printf("  |          |_).__   o._ _  _  _  _. /  _. _|    _ _.._           |\n");
    printf("  |          |  |(_)><|| | |(_)_> (_| \\_(_|(_||_|(_(_||            |\n");
    printf("  +----------------------------------------------------------------+\n");
    archivo = abrir_reporte(nombre_archivo, "LOTES CADUCADOS Y PROXIMOS A CADUCAR");
    if (archivo == NULL) {
        return;
    }
    escribir(archivo, "Lotes caducados:\n");
    if (escribir_lotes(arbol_medicamentos->raiz, archivo, 1) == 0) {
        escribir(archivo, "No hay lotes caducados.\n");
    }
    escribir(archivo, "\nLotes que caducan en %d dias o menos:\n", DIAS_POR_CADUCAR);
    if (escribir_lotes(arbol_medicamentos->raiz, archivo, 0) == 0) {
        escribir(archivo, "No hay lotes proximos a caducar.\n");
    }
    cerrar_reporte(archivo, nombre_archivo);
}
