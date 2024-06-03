#include "Bocanada.h"
#include "Colas.h"


int mnsj(void)
{
    int op;
    system("CLS");
    printf("---------- MENU ----------- \n");
    printf("1- Agregar nodo a la cola\n");
    printf("2- Eliminar nodo de la cola\n");
    printf("3- Elemento del frente\n");
    printf("4- Verificar cola vacia\n");
    printf("5- Obtener tamanio\n");
    printf("6- Vaciar cola\n");
    printf("0- SALIR\n");
    printf("--------------------------- \n");
    op = validar("Ingresa una opcion: ", 0, 6);
    system("CLS");
    return op;
}

void funciones(int op, TCola *cola, int *i)
{
    int num;
    int retorno = 0;
    switch (op)
    {
    case 1: // encolar
        num = pedir_num();
        encolar(&num, cola, i);
        break;
    case 2: // desencolar
        retorno = desencolar(cola, i, 1);
        if (retorno == -1)
        {
            printf("La pila se encuentra vacia\n");
        }
        else
        {
            printf("Numero eliminado: %d\n", retorno);
        }
        break;
    case 3: // imprimir primer elemento
        printCola(cola);
        break;
    case 4: // verificar cola vacia
        elementos_cola(cola, 1);
        break;
    case 5: // obtener tamanio
        elementos_cola(cola, 2);
        break;
    case 6: // vaciar cola completamente
        desencolar(cola,i,2);
        break;
    }
}

int main()
{
    int op = 0, i = 0;
    TCola cola;
    cola.tope = NULL;
    do
    {
        system("cls");
        op = mnsj();
        system("cls");
        funciones(op, &cola, &i);
        printf("\n");
        system("pause");
    } while (op != 0);

    return 0;
}
