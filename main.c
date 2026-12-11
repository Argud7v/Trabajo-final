#include <stdio.h>

int main()
{
    int op;
    // Menu principal que llama a los submenus. Submenus llaman al resto de funciones necesarias
    do
    {
        printf("Menu de gestion de Farmacia\n");
        printf("1. Gestión dinámica de clientes y medicamentos\n");
        printf("2. Sistema de atención al cliente y ventas\n");
        printf("3. Generación de estadísticas de ventas e inventario\n");
        printf("4. Control de existencias, lotes y fechas de caducidad\n");
        printf("5. Salir\n> ");
        scanf("%d", &op);

        switch(op)
        {
            case 1:
                
                break;
            case 2:
                
                break;
            case 3:
                
                break;
            case 4:
                
                break;
            case 5:
                printf("Saliendo del programa.\n");
                break;
            default:
                printf("Opcion no valida\n");
        }
    } while(op != 5);

    return 0;
}