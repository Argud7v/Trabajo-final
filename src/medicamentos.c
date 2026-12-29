/*
 * medicamentos.c
 * Funciones del tipo Medicamento: mostrar, validar y listar sobre el ABB.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <float.h>
#include "../include/medicamentos.h"
#include "../include/utilidades.h"
#include "../include/ventas.h"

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

    printf("| %-6s | %-20s | %-20s | %-12s | %8.2f | %8d |\n",
           medicamento->codigo_unico,
           medicamento->nombre_comercial,
           medicamento->principio_activo,
           texto_presentacion(medicamento->presentacion),
           medicamento->precio_unitario,
           medicamento->cantidad_existente);

    /* Debajo del medicamento se muestran sus lotes */
    if (medicamento->lista_lotes == NULL || medicamento->lista_lotes->cantidad == 0) {
        printf("|        Sin lotes registrados\n");
    } else {
        lista_mostrar(medicamento->lista_lotes, lote_mostrar);
    }
}

/* Muestra un lote como una fila con sangria bajo su medicamento */
void lote_mostrar(const void *dato)
{
    const Lotes *lote = (const Lotes *)dato;

    printf("|        Lote: %-12s Caducidad: %-10s Proveedor (RUC): %-13s Cantidad: %d\n",
           lote->codigo_lote,
           lote->fecha_caducidad,
           lote->proveedor->ruc,
           lote->cantidad);
}

/* Un lote esta caducado si su fecha es anterior a la fecha del sistema */
int lote_caducado(const Lotes *lote)
{
    char hoy[11];

    fecha_actual(hoy);
    return fecha_a_numero(lote->fecha_caducidad) < fecha_a_numero(hoy);
}

/* Suma las unidades de los lotes no caducados (las que se pueden vender) */
int medicamento_stock_disponible(const Medicamento *medicamento)
{
    const NodoLista *nodo;
    const Lotes *lote;
    int disponibles = 0;

    for (nodo = medicamento->lista_lotes->cabeza; nodo != NULL; nodo = nodo->siguiente) {
        lote = (const Lotes *)nodo->dato;
        if (!lote_caducado(lote)) {
            disponibles += lote->cantidad;
        }
    }
    return disponibles;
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
    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |  | o __|_ _. _| _   _| _  |\\/| _  _|o _ _.._ _  _ .__|_ _  _   |\n");
    printf("  |  |_|_> |_(_|(_|(_) (_|(/_ |  |(/_(_||(_(_|| | |(/_| ||_(_)_>   |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (arbol->cantidad == 0) {
        printf("No hay medicamentos registrados.\n");
        return;
    }
    printf("| Codigo | Nombre comercial     | Principio activo     | Presentacion | Precio   | Cantidad |\n");
    printf("|--------|----------------------|----------------------|--------------|----------|----------|\n");
    abb_mostrar_inorden(arbol, mostrar_si_activo);
}

/* Pide un RUC valido. Devuelve 0 si el usuario presiona Enter para cancelar */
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


/* La fecha debe tener el formato dd/mm/aaaa y existir en el calendario */
int medicamento_fecha_valida(const char *fecha)
{
    const int dias_por_mes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int i;
    int dia;
    int mes;
    int anio;
    int dias_del_mes;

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
    anio = fecha_a_numero(fecha) / 10000;
    if (mes < 1 || mes > 12) {
        return 0;
    }
    dias_del_mes = dias_por_mes[mes - 1];
    /* Febrero tiene 29 dias en los anios bisiestos */
    if (mes == 2 && ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0)) {
        dias_del_mes = 29;
    }
    return dia >= 1 && dia <= dias_del_mes;
}


int proveedor_correo_valido(const char *correo)
{
    const char *arroba = strchr(correo, '@');

    if (arroba == NULL || arroba == correo) {
        return 0;
    }
    if (strchr(arroba, '.') == NULL) {
        return 0;
    }
    return 1;
}


/* Pide la fecha de caducidad hasta que sea valida */
static void pedir_fecha(char *destino)
{
    char entrada[50];

    do {
        leer_texto_obligatorio("Fecha de caducidad (dd/mm/aaaa): ", entrada, sizeof(entrada));
        if (!medicamento_fecha_valida(entrada)) {
            printf("Fecha no valida. Use el formato dd/mm/aaaa.\n");
        }
    } while (!medicamento_fecha_valida(entrada));
    strcpy(destino, entrada);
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

/* Convierte el texto a precio. Devuelve -1 si no es un numero mayor que 0 o si es infinito */
static double texto_a_precio(const char *texto)
{
    char *fin;
    double precio = strtod(texto, &fin);

    return (*fin == '\0' && precio > 0 && precio <= DBL_MAX) ? precio : -1;
}

/* Pide el precio hasta que sea un numero mayor que 0 */
static double pedir_precio(void)
{
    char texto[30];
    double precio;

    do {
        leer_texto_obligatorio("Precio unitario: ", texto, sizeof(texto));
        precio = texto_a_precio(texto);
        if (precio < 0) {
            printf("Precio no valido. Ingrese un numero mayor que 0 (ejemplo: 2.50).\n");
        }
    } while (precio < 0);
    return precio;
}

/* Pide la cantidad hasta que sea un numero entre 0 y el maximo permitido */
static int pedir_cantidad(int maximo)
{
    int cantidad;

    do {
        cantidad = leer_entero("Cantidad del lote: ");
        if (cantidad < 0 || cantidad > maximo) {
            printf("La cantidad debe ser un numero entero entre 0 y %d.\n", maximo);
        }
    } while (cantidad < 0 || cantidad > maximo);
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

/* Pide el RUC y devuelve su proveedor. Si no esta en la lista, pide sus datos y lo agrega.
   Devuelve NULL si el usuario cancela */
static Proveedor *obtener_proveedor(Lista *proveedores)
{
    char ruc[14];
    Proveedor *proveedor;

    printf("\n  -- PROVEEDOR DEL LOTE --\n");
    if (!pedir_ruc("  RUC del proveedor (13 digitos, Enter para cancelar): ", ruc)) {
        return NULL;
    }
    proveedor = (Proveedor *)lista_buscar(proveedores, ruc);
    if (proveedor == NULL) {
        printf("  Proveedor nuevo: ingrese sus datos.\n");
        proveedor = (Proveedor *)malloc(sizeof(Proveedor));
        if (proveedor == NULL) {
            printf("No hay memoria disponible.\n");
            return NULL;
        }
        strcpy(proveedor->ruc, ruc);
        leer_texto_obligatorio("  Nombre o razon social: ", proveedor->nombre, sizeof(proveedor->nombre));
        leer_texto_obligatorio("  Telefono: ", proveedor->telefono, sizeof(proveedor->telefono));
        leer_texto_obligatorio("  Correo: ", proveedor->correo, sizeof(proveedor->correo));
        while (!proveedor_correo_valido(proveedor->correo)) {
            printf("  Correo no valido (debe tener @ y un punto despues).\n");
            leer_texto_obligatorio("  Correo: ", proveedor->correo, sizeof(proveedor->correo));
        }
        if (!lista_agregar_final(proveedores, proveedor->ruc, proveedor)) {
            printf("No se pudo registrar el proveedor.\n");
            free(proveedor);
            return NULL;
        }
    }
    printf("  Proveedor %s asociado al lote.\n", proveedor->nombre);
    return proveedor;
}

/* Pide los datos de un lote nuevo y lo agrega a la lista del medicamento.
   Suma la cantidad del lote a la cantidad existente. Devuelve 1 si se agrego */
static int agregar_lote(Medicamento *medicamento, Lista *proveedores)
{
    Lotes *lote;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                   |\\ |    _    _  |  __|_ _                    |\n");
    printf("  |                   | \\||_|(/_\\/(_) |_(_)|_(/_                   |\n");
    printf("  +----------------------------------------------------------------+\n");
    lote = (Lotes *)malloc(sizeof(Lotes));
    if (lote == NULL) {
        printf("No hay memoria disponible.\n");
        return 0;
    }
    memset(lote, 0, sizeof(Lotes)); // Inicializa todos los campos a cero

    leer_texto_obligatorio("Codigo de lote: ", lote->codigo_lote, sizeof(lote->codigo_lote));
    if (lista_buscar(medicamento->lista_lotes, lote->codigo_lote) != NULL) {
        printf("Ese lote ya esta registrado en este medicamento.\n");
        free(lote);
        return 0;
    }
    lote->proveedor = obtener_proveedor(proveedores);
    if (lote->proveedor == NULL) {
        printf("Lote cancelado.\n");
        free(lote);
        return 0;
    }
    pedir_fecha(lote->fecha_caducidad);
    lote->cantidad = pedir_cantidad(MAX_UNIDADES - medicamento->cantidad_existente);

    if (!lista_agregar_final(medicamento->lista_lotes, lote->codigo_lote, lote)) {
        printf("No se pudo agregar el lote.\n");
        free(lote);
        return 0;
    }
    medicamento->cantidad_existente += lote->cantidad;
    printf("Lote agregado correctamente.\n");
    return 1;
}

/* Hace una pregunta de si o no. Devuelve 1 si la respuesta es s */
static int confirmar(const char *mensaje)
{
    char respuesta[10];

    leer_texto(mensaje, respuesta, sizeof(respuesta));
    return strcmp(respuesta, "s") == 0 || strcmp(respuesta, "S") == 0;
}

Medicamento *buscar_medicamento(const Abb *arbol, const char *codigo_unico)
{
    return (Medicamento *)abb_buscar(arbol, codigo_unico);
}

void registrar_medicamento(Abb *arbol, Lista *proveedores)
{
    char codigo_unico[4];
    Medicamento *medicamento;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |      _                                                         |\n");
    printf("  |     |_) _  _ o __|_.__.._ |\\/| _  _|o _ _.._ _  _ .__|_ _      |\n");
    printf("  |     | \\(/_(_||_> |_|(_||  |  |(/_(_||(_(_|| | |(/_| ||_(_)     |\n");
    printf("  |            _|                                                  |\n");
    printf("  +----------------------------------------------------------------+\n");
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
    memset(medicamento, 0, sizeof(Medicamento)); // Inicializa todos los campos a cero
    strcpy(medicamento->codigo_unico, codigo_unico);
    leer_texto_obligatorio("Nombre comercial: ", medicamento->nombre_comercial, sizeof(medicamento->nombre_comercial));
    leer_texto_obligatorio("Principio activo: ", medicamento->principio_activo, sizeof(medicamento->principio_activo));
    medicamento->presentacion = pedir_presentacion();
    medicamento->precio_unitario = pedir_precio();
    medicamento->cantidad_existente = 0;
    medicamento->activo = 1;

    medicamento->lista_lotes = lista_crear();
    if (medicamento->lista_lotes == NULL) {
        printf("No hay memoria disponible.\n");
        free(medicamento);
        return;
    }

    /* Todo medicamento se registra con al menos un lote */
    printf("Debe registrar al menos un lote.\n");
    do {
        agregar_lote(medicamento, proveedores);
        if (medicamento->lista_lotes->cantidad == 0 &&
            !confirmar("Desea intentar de nuevo con el lote? (s/n): ")) {
            printf("Registro cancelado: el medicamento necesita al menos un lote.\n");
            lista_liberar(medicamento->lista_lotes);
            free(medicamento);
            return;
        }
    } while (medicamento->lista_lotes->cantidad == 0 ||
             confirmar("Desea agregar otro lote? (s/n): "));

    if (abb_insertar(arbol, medicamento->codigo_unico, medicamento)) {
        printf("Medicamento registrado correctamente.\n");
    } else {
        printf("No se pudo registrar el medicamento.\n");
        lista_liberar(medicamento->lista_lotes);
        free(medicamento);
    }
}

/* El codigo unico no se cambia porque es la clave del ABB */
void modificar_medicamento(Abb *arbol, Lista *proveedores)
{
    char codigo_unico[4];
    char entrada[50];
    Medicamento *medicamento;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |                 _                                              |\n");
    printf("  |    |\\/| _  _|o_|_o _ _.._ |\\/| _  _|o _ _.._ _  _ .__|_ _      |\n");
    printf("  |    |  |(_)(_|| | |(_(_||  |  |(/_(_||(_(_|| | |(/_| ||_(_)     |\n");
    printf("  +----------------------------------------------------------------+\n");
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

    printf("Precio actual: %.2f\n", medicamento->precio_unitario);
    leer_texto("Nuevo precio (Enter para mantener): ", entrada, sizeof(entrada));
    if (texto_a_precio(entrada) > 0) {
        medicamento->precio_unitario = texto_a_precio(entrada);
    } else if (entrada[0] != '\0') {
        printf("Precio no valido, se mantiene el anterior.\n");
    }

    /* Los lotes solo se pueden agregar; la cantidad se actualiza sola */
    printf("Cantidad existente actual: %d\n", medicamento->cantidad_existente);
    printf("Lotes actuales:\n");
    if (medicamento->lista_lotes->cantidad == 0) {
        printf("  Sin lotes registrados\n");
    } else {
        lista_mostrar(medicamento->lista_lotes, lote_mostrar);
    }
    leer_texto("Desea agregar un lote nuevo? (s/n): ", entrada, sizeof(entrada));
    if (strcmp(entrada, "s") == 0 || strcmp(entrada, "S") == 0) {
        do {
            agregar_lote(medicamento, proveedores);
        } while (confirmar("Desea agregar otro lote? (s/n): "));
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

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |         _                                                      |\n");
    printf("  |        |_)    _ _ _.._ |\\/| _  _|o _ _.._ _  _ .__|_ _         |\n");
    printf("  |        |_)|_|_>(_(_||  |  |(/_(_||(_(_|| | |(/_| ||_(_)        |\n");
    printf("  +----------------------------------------------------------------+\n");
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


/* Solo se borra si no tiene existencias, ventas ni reservas; si no, queda inactivo */
void eliminar_medicamento(Abb *arbol, const Abb *arbol_clientes)
{
    char codigo_unico[4];
    char confirmacion[10];
    Medicamento *medicamento;

    printf("\n");
    printf("  +----------------------------------------------------------------+\n");
    printf("  |       _                                                        |\n");
    printf("  |      |_|o._ _ o._  _.._ |\\/| _  _|o _ _.._ _  _ .__|_ _        |\n");
    printf("  |      |_||| | ||| |(_||  |  |(/_(_||(_(_|| | |(/_| ||_(_)       |\n");
    printf("  +----------------------------------------------------------------+\n");
    if (!pedir_codigo_unico("Codigo unico del medicamento a eliminar: ", codigo_unico)) {
        return;
    }
    medicamento = buscar_medicamento(arbol, codigo_unico);
    if (medicamento == NULL) {
        printf("No existe un medicamento con ese codigo unico.\n");
        return;
    }

    leer_texto("¿Está seguro? Escriba s para confirmar: ", confirmacion, sizeof(confirmacion));
    if (strcmp(confirmacion, "s") != 0 && strcmp(confirmacion, "S") != 0) {
        printf("Eliminación cancelada.\n");
        return;
    }

    if (medicamento->cantidad_existente > 0 ||
        medicamento_tiene_referencias(arbol_clientes, codigo_unico)) {
        medicamento->activo = 0;
        printf("Tiene existencias, ventas o reservas: se marco como inactivo.\n");
        return;
    }

    /* Primero se libera la lista de lotes, porque el ABB solo libera el medicamento */
    lista_liberar(medicamento->lista_lotes);
    medicamento->lista_lotes = NULL;

    if (abb_eliminar(arbol, codigo_unico)) {
        printf("Medicamento eliminado correctamente.\n");
    }
}


/* Libera los lotes de cada medicamento del subarbol */
static void liberar_lotes(NodoAbb *raiz)
{
    if (raiz != NULL) {
        liberar_lotes(raiz->izq);
        liberar_lotes(raiz->der);
        lista_liberar(((Medicamento *)raiz->dato)->lista_lotes);
    }
}

void liberar_medicamentos(Abb *arbol)
{
    if (arbol != NULL) {
        liberar_lotes(arbol->raiz);
        abb_liberar(arbol);
    }
}
