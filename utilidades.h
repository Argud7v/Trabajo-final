/*
 * utilidades.h
 * Funciones de apoyo para leer datos desde teclado y mostrar mensajes.
 */

#ifndef UTILIDADES_H
#define UTILIDADES_H

/* Configura la consola de Windows para usar UTF-8 (muestra tildes) */
void configurar_consola(void);

/* Muestra el mensaje y lee una linea de texto en destino */
void leer_texto(const char *mensaje, char *destino, int tamanio);

/* Muestra el mensaje y lee un numero entero. Devuelve -1 si no es valido */
int leer_entero(const char *mensaje);

/* Pide un texto que no puede quedar vacio */
void leer_texto_obligatorio(const char *mensaje, char *destino, int tamanio);

/* Copia en destino la fecha del sistema (dd/mm/aaaa, 11 caracteres) */
void fecha_actual(char *destino);

/* Convierte una fecha dd/mm/aaaa al numero aaaammdd para poder compararla */
int fecha_a_numero(const char *fecha);

/* Espera a que el usuario presione Enter */
void pausar(void);

/*Limpia la pantalla para que no se amontone el texto*/
void limpiarPantalla();

#endif
