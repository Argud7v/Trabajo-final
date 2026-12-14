

#ifndef MEDICAMENTOS_H
#define MEDICAMENTOS_H

#include "estructuras.h"
#include "clientes.h"

typedef struct {
    int codigo_unico[4];
    char nombre_comercial[50];
    char principio_activo[50];
    int presentacion; //capsula=1, tableta=2, jarabe=3, inyectable=4  
    char codigo_lote[20];
    char codigo_proveedor[20];
    int cantidad_existente;
    char fecha_caducidad[11]; // formato: dd/mm/yyyy
    int activo; // 1=activo, 0=inactivo
} Medicamento;

typedef struct {
    char nombre[50];
    char direccion[100];
    char telefono[20];
    char correo[100];
    char ruc[14];
    char lote[20];
} Proveedor;



#endif