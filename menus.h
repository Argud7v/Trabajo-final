/*
 * menus.h
 * Submenus del sistema de farmacia.
 */

#ifndef MENUS_H
#define MENUS_H

#include "estructuras.h"

/* Submenu de mantenimiento (CRUD) de clientes. El arbol lo crea y libera main */
void menu_clientes(Abb *arbol);
/*Submenu CRUD de medicamentos*/
void menu_medicamentos(Abb *arbol);

#endif
