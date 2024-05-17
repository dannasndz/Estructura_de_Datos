
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int validar(char mensj[], int ri, int rf)
{
    int num;
    char cadena[20];
    do
    {
        printf("%s", mensj);
        fflush(stdin);
        gets(cadena);
        if (cadena[0] >= 'a')
        {
            printf("Error\n");
        }
        else
        {
            if (cadena[0] >= 'A')
            {
                printf("Error\n");
            }
            else
            {
                num = atoi(cadena); // cambia a numeros la cadena
            }
        }
    } while (num < ri || num > rf);

    return num; // retorna el valor que haya tomado num, entre los rangos dados por el usuario
}

int carreras(void)
{
    int op;

    printf("1- Ingenieria Civil\n");
    printf("2- Ingenieria Electronica\n");
    printf("3- Ingeniero en Software\n");
    op = validar("Ingresa una opcion: ", 1, 3);

    return op;
}