/*
 * stats.h
 * Reportes de ventas e inventario: se muestran en pantalla y se guardan en .txt.
 */

#ifndef STATS_H
#define STATS_H

#include "estructuras.h"

#define STOCK_MINIMO 10         /* unidades */
#define DIAS_POR_CADUCAR 30

void reporte_top_medicamentos(const Abb *arbol_clientes);
void reporte_stock_minimo(const Abb *arbol_medicamentos);
void reporte_ingresos(const Abb *arbol_clientes);
void reporte_caducidad(const Abb *arbol_medicamentos);

#endif
