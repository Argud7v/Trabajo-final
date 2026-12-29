/*
 * utilidades.c
 * Implementacion de las funciones de lectura y apoyo.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/utilidades.h"

#ifdef _WIN32
#include <windows.h>
#endif

void configurar_consola(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

/* Quita el salto de linea que deja fgets al final del texto */
static void quitar_salto(char *texto)
{
    size_t largo = strlen(texto);
    while (largo > 0 && (texto[largo - 1] == '\n' || texto[largo - 1] == '\r')) {
        texto[largo - 1] = '\0';
        largo--;
    }
}

void leer_texto(const char *mensaje, char *destino, int tamanio)
{
    int caracter;

    printf("%s", mensaje);
    if (fgets(destino, tamanio, stdin) == NULL) {
        /* Se cerro la entrada (fin de archivo): se termina para evitar bucles */
        printf("\nEntrada cerrada. Saliendo del sistema.\n");
        exit(0);
    }
    if (strchr(destino, '\n') == NULL) {
        /* La linea era mas larga que el espacio: se descarta el resto */
        while ((caracter = getchar()) != '\n' && caracter != EOF) {
        }
    }
    quitar_salto(destino);
}

int leer_entero(const char *mensaje)
{
    char linea[50];
    int valor;

    leer_texto(mensaje, linea, sizeof(linea));
    if (sscanf(linea, "%d", &valor) != 1) {
        return -1;
    }
    return valor;
}

void leer_texto_obligatorio(const char *mensaje, char *destino, int tamanio)
{
    do {
        leer_texto(mensaje, destino, tamanio);
        if (destino[0] == '\0') {
            printf("Este campo es obligatorio.\n");
        }
    } while (destino[0] == '\0');
}

void fecha_actual(char *destino)
{
    time_t ahora = time(NULL);

    strftime(destino, 11, "%d/%m/%Y", localtime(&ahora));
}

int fecha_a_numero(const char *fecha)
{
    int dia = 0;
    int mes = 0;
    int anio = 0;

    sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio);
    return anio * 10000 + mes * 100 + dia;
}

void pausar(void)
{
    char basura[10];
    printf("\nPresione Enter para continuar...");
    leer_texto("", basura, sizeof(basura));
}

void limpiarPantalla()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}