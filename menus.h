/*
 * menus.h
 * Submenus del sistema de farmacia.
 */

#ifndef MENUS_H
#define MENUS_H

#include "estructuras.h"
#include "atencion.h"

/* Submenu de mantenimiento (CRUD) de clientes. El arbol lo crea y libera main */
void menu_clientes(Abb *arbol, Cola *cola);

/*Submenu CRUD de medicamentos*/
void menu_medicamentos(Abb *arbol, const Abb *arbol_clientes, Lista *proveedores);

//submenu de atencion al cliente y ventas
void menu_atencion_cliente(Abb *arbol_clientes, Abb *arbol_medicamentos, Cola *cola);

//submenu de estadisticas e inventario
void menu_estadisticas(const Abb *arbol_clientes, const Abb *arbol_medicamentos);

//submenu de ventas
void menu_ventas(Abb *arbol_clientes, Abb *arbol_medicamentos, Cliente *cliente);

#endif