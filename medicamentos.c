/*
 * medicamentos.c
 * Funciones del tipo Medicamento: mostrar, validar y listar sobre el ABB.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "medicamentos.h"
#include "utilidades.h"

/* Devuelve el nombre de la presentacion segun su numero */
static const char *texto_presentacion(int presentacion)
{
    switch (presentacion) {
        case 1:
            return "Capsula";
        case 2:
            return "Tableta";
        case 3:
            return "Jarabe";
        case 4:
            return "Inyectable";
        default:
            return "Desconocida";
    }
}

/* Muestra un medicamento como una fila de la tabla */
void medicamento_mostrar(const void *dato)
{
    const Medicamento *medicamento = (const Medicamento *)dato;

    printf("| %-6s | %-20s | %-20s | %-12s | %-10s | %-10s | %8d | %-10s |\n",
           medicamento->codigo_unico,
           medicamento->nombre_comercial,
           medicamento->principio_activo,
           texto_presentacion(medicamento->presentacion),
           medicamento->codigo_lote,
           medicamento->codigo_proveedor,
           medicamento->cantidad_existente,
           medicamento->fecha_caducidad);
}

/* El codigo unico tiene 3 digitos numericos */
int medicamento_validar_cod_unico(const char *codigo)
{
    int i;

    if (strlen(codigo) != 3) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)codigo[i])) { /* verifica que solo tenga numeros */
            return 0;
        }
    }
    return 1;
}

/* El RUC del proveedor tiene 13 digitos numericos */
int proveedor_validar_ruc(const char *ruc)
{
    int i;

    if (strlen(ruc) != 13) {
        return 0;
    }
    for (i = 0; i < 13; i++) {
        if (!isdigit((unsigned char)ruc[i])) { /* verifica que solo tenga numeros */
            return 0;
        }
    }
    return 1;
}

/* Muestra el medicamento solo si esta activo (se usa al recorrer el ABB) */
static void mostrar_si_activo(const void *dato)
{
    const Medicamento *medicamento = (const Medicamento *)dato;

    if (medicamento->activo) {
        medicamento_mostrar(medicamento);
    }
}

/* Muestra los medicamentos activos ordenados por codigo unico */
void listar_medicamentos(const Abb *arbol)
{
    printf("\n--- LISTADO DE MEDICAMENTOS ---\n");
    if (arbol->cantidad == 0) {
        printf("No hay medicamentos registrados.\n");
        return;
    }
    printf("| Codigo | Nombre comercial     | Principio activo     | Presentacion | Lote       | Proveedor  | Cantidad | Caducidad  |\n");
    printf("|--------|----------------------|----------------------|--------------|------------|------------|----------|------------|\n");
    abb_mostrar_inorden(arbol, mostrar_si_activo);
}

/* Pide un RUC valido. Devuelve 0 si el usuario presiona Enter para cancelar.
   Todavia no se usa: servira para registrar el proveedor */
int pedir_ruc(const char *mensaje, char *destino)
{
    char entrada[50];

    while (1) {
        leer_texto(mensaje, entrada, sizeof(entrada));
        if (entrada[0] == '\0') {
            return 0;
        }
        if (proveedor_validar_ruc(entrada)) {
            strcpy(destino, entrada);
            return 1;
        }
        printf("El ruc debe tener 13 dígitos. Enter vacio para cancelar.\n");
    }
}

/* Pide un codigo unico valido. Devuelve 0 si el usuario presiona Enter para cancelar */
static int pedir_codigo_unico(const char *mensaje, char *destino)
{
    char entrada[50];

    while (1) {
        leer_texto(mensaje, entrada, sizeof(entrada));
        if (entrada[0] == '\0') {
            return 0;
        }
        if (medicamento_validar_cod_unico(entrada)) {
            strcpy(destino, entrada);
            return 1;
        }
        printf("El codigo debe tener 3 dígitos. Enter vacio para cancelar.\n");
    }
}


/* La fecha debe tener el formato dd/mm/aaaa con dia 1-31 y mes 1-12 */
int medicamento_fecha_valida(const char *fecha)
{
    int i;
    int dia;
    int mes;

    if (strlen(fecha) != 10 || fecha[2] != '/' || fecha[5] != '/') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)fecha[i])) {
            return 0;
        }
    }
    dia = (fecha[0] - '0') * 10 + (fecha[1] - '0');
    mes = (fecha[3] - '0') * 10 + (fecha[4] - '0');
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12) {
        return 0;
    }
    return 1;
}

/* Pide la fecha de caducidad hasta que sea valida */
static void pedir_fecha(char *destino, int tamanio)
{
    do {
        leer_texto_obligatorio("Fecha de caducidad (dd/mm/aaaa): ", destino, tamanio);
        if (!medicamento_fecha_valida(destino)) {
            printf("Fecha no valida. Use el formato dd/mm/aaaa.\n");
        }
    } while (!medicamento_fecha_valida(destino));
}

/* Pide la presentacion hasta que sea un numero entre 1 y 4 */
static int pedir_presentacion(void)
{
    int presentacion;

    do {
        presentacion = leer_entero("Presentacion (1 = capsula, 2 = tableta, 3 = jarabe, 4 = inyectable): ");
        if (presentacion < 1 || presentacion > 4) {
            printf("Opcion no valida.\n");
        }
    } while (presentacion < 1 || presentacion > 4);
    return presentacion;
}

/* Pide la cantidad hasta que sea un numero mayor o igual a 0 */
static int pedir_cantidad(void)
{
    int cantidad;

    do {
        cantidad = leer_entero("Cantidad existente: ");
        if (cantidad < 0) {
            printf("La cantidad debe ser un numero mayor o igual a 0.\n");
        }
    } while (cantidad < 0);
    return cantidad;
}

/* Muestra el valor actual y cambia el campo solo si el usuario escribe algo */
static void actualizar_texto(const char *etiqueta, char *campo, int tamanio)
{
    char entrada[200];

    printf("%s actual: %s\n", etiqueta, campo);
    leer_texto("Nuevo valor (Enter para mantener): ", entrada, sizeof(entrada));
    if (entrada[0] != '\0') {
        strncpy(campo, entrada, tamanio - 1);
        campo[tamanio - 1] = '\0';
    }
}

Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico)
{
    return (Medicamento *)abb_buscar(arbol, codigo_unico);
}

void registrar_medicamento(Abb *arbol)
{
    char codigo_unico[4];
    Medicamento *medicamento;

    printf("\n--- REGISTRAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico (3 digitos): ", codigo_unico)) {
        printf("Operacion cancelada.\n");
        return;
    }
    if (buscar_medicamento(arbol, codigo_unico) != NULL) {
        printf("Ya existe un medicamento con ese codigo unico.\n");
        return;
    }

    medicamento = (Medicamento *)malloc(sizeof(Medicamento));
    if (medicamento == NULL) {
        printf("No hay memoria disponible.\n");
        return;
    }
    memset(medicamento, 0, sizeof(Medicamento));
    strcpy(medicamento->codigo_unico, codigo_unico);
    leer_texto_obligatorio("Nombre comercial: ", medicamento->nombre_comercial, sizeof(medicamento->nombre_comercial));
    leer_texto_obligatorio("Principio activo: ", medicamento->principio_activo, sizeof(medicamento->principio_activo));
    medicamento->presentacion = pedir_presentacion();
    leer_texto_obligatorio("Codigo de lote: ", medicamento->codigo_lote, sizeof(medicamento->codigo_lote));
    leer_texto_obligatorio("Codigo de proveedor: ", medicamento->codigo_proveedor, sizeof(medicamento->codigo_proveedor));
    medicamento->cantidad_existente = pedir_cantidad();
    pedir_fecha(medicamento->fecha_caducidad, sizeof(medicamento->fecha_caducidad));
    medicamento->activo = 1;

    if (abb_insertar(arbol, medicamento->codigo_unico, medicamento)) {
        printf("Medicamento registrado correctamente.\n");
    } else {
        printf("No se pudo registrar el medicamento.\n");
        free(medicamento);
    }
}

/* El codigo unico no se cambia porque es la clave del ABB */
void modificar_medicamento(Abb *arbol)
{
    char codigo_unico[4];
    char entrada[50];
    Medicamento *medicamento;

    printf("\n--- MODIFICAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico del medicamento a modificar: ", codigo_unico)) {
        return;
    }
    medicamento = buscar_medicamento(arbol, codigo_unico);
    if (medicamento == NULL) {
        printf("No existe un medicamento con ese codigo unico.\n");
        return;
    }

    actualizar_texto("Nombre comercial", medicamento->nombre_comercial, sizeof(medicamento->nombre_comercial));
    actualizar_texto("Principio activo", medicamento->principio_activo, sizeof(medicamento->principio_activo));

    printf("Presentacion actual: %s\n", texto_presentacion(medicamento->presentacion));
    leer_texto("Nueva presentacion (1 = capsula, 2 = tableta, 3 = jarabe, 4 = inyectable, Enter para mantener): ",
               entrada, sizeof(entrada));
    if (strcmp(entrada, "1") == 0 || strcmp(entrada, "2") == 0 ||
        strcmp(entrada, "3") == 0 || strcmp(entrada, "4") == 0) {
        medicamento->presentacion = entrada[0] - '0';
    } else if (entrada[0] != '\0') {
        printf("Presentacion no valida, se mantiene la anterior.\n");
    }

    actualizar_texto("Codigo de lote", medicamento->codigo_lote, sizeof(medicamento->codigo_lote));
    actualizar_texto("Codigo de proveedor", medicamento->codigo_proveedor, sizeof(medicamento->codigo_proveedor));

    printf("Cantidad actual: %d\n", medicamento->cantidad_existente);
    leer_texto("Nueva cantidad (Enter para mantener): ", entrada, sizeof(entrada));
    if (entrada[0] != '\0') {
        if (atoi(entrada) >= 0 && isdigit((unsigned char)entrada[0])) {
            medicamento->cantidad_existente = atoi(entrada);
        } else {
            printf("Cantidad no valida, se mantiene la anterior.\n");
        }
    }

    printf("Fecha de caducidad actual: %s\n", medicamento->fecha_caducidad);
    leer_texto("Nueva fecha dd/mm/aaaa (Enter para mantener): ", entrada, sizeof(entrada));
    if (entrada[0] != '\0') {
        if (medicamento_fecha_valida(entrada)) {
            strcpy(medicamento->fecha_caducidad, entrada);
        } else {
            printf("Fecha no valida, se mantiene la anterior.\n");
        }
    }

    printf("Estado actual: %s\n", medicamento->activo ? "Activo" : "Inactivo");
    leer_texto("Nuevo estado (1 = activo, 0 = inactivo, Enter para mantener): ", entrada, sizeof(entrada));
    if (strcmp(entrada, "1") == 0) {
        medicamento->activo = 1;
    } else if (strcmp(entrada, "0") == 0) {
        medicamento->activo = 0;
    } else if (entrada[0] != '\0') {
        printf("Estado no valido, se mantiene el anterior.\n");
    }

    printf("Medicamento modificado correctamente.\n");
}

//busca el medicamento por codigo unico y lo muestra si existe
void consultar_medicamento(const Abb *arbol)
{
    char codigo_unico[4];
    Medicamento *medicamento;

    printf("\n--- BUSCAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico a buscar: ", codigo_unico)) {
        return;
    }
    medicamento = buscar_medicamento(arbol, codigo_unico);
    if (medicamento == NULL) {
        printf("No existe un medicamento con ese codigo unico.\n");
    } else {
        medicamento_mostrar(medicamento);
    }
}


void eliminar_medicamento(Abb *arbol)
{
    char codigo_unico[4];
    char confirmacion[10];

    printf("\n--- ELIMINAR MEDICAMENTO ---\n");
    if (!pedir_codigo_unico("Codigo unico del medicamento a eliminar: ", codigo_unico)) {
        return;
    }
    if (buscar_medicamento(arbol, codigo_unico) == NULL) {
        printf("No existe un medicamento con ese codigo unico.\n");
        return;
    }

    leer_texto("¿Está seguro? Escriba s para confirmar: ", confirmacion, sizeof(confirmacion));
    if (strcmp(confirmacion, "s") != 0 && strcmp(confirmacion, "S") != 0) {
        printf("Eliminación cancelada.\n");
        return;
    }

    if (abb_eliminar(arbol, codigo_unico)) {
        printf("Medicamento eliminado correctamente.\n");
    }
}
