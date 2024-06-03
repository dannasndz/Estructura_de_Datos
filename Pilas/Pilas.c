#include "Bocanada.h"
#include "Pilas.h"

int mnsj(void)
{
    int op;
    system("CLS");
    printf("--------- MENU --------- \n");
    printf("1- Crear un nodo\n");
    printf("2- Push\n");
    printf("3- Pop\n");
    printf("4- Verificar pila vacia\n");
    printf("5- Vaciar pila\n");
    printf("6- Tamanio de pila\n");
    printf("7- Imprimir pila\n");
    printf("0- SALIR\n");
    printf("------------------------ \n");
    op = validar("Ingresa una opcion: ", 0, 7);
    system("CLS");
    return op;
}

int main()
{
    int op = 0, i = 0;
    int num = 0, retorno = 0;
    TPila pila;
    pila.tope = NULL;

    do
    {
        system("CLS");
        op = mnsj();
        switch (op)
        {
        case 1: // agregar info para el nodo
            num = pedir_num();
            break;
        case 2: // agregar nodo a la pila
            push(&num, &pila, &i);
            break;
        case 3: // eliminar nodo de la pila
            retorno = pop(&pila, &i, 1);
            if (retorno == -1)
            {
                printf("La pila se encuentra vacia\n");
            }
            else
            {
                printf("Numero eliminado: %d\n", retorno);
            }
            break;
        case 4: // verificar si la pila esta vacia
            elementos_pila(&pila, 1);
            break;
        case 5: // vaciar pila
            pop(&pila, &i, 2);
            printf("Pila vaciada\n");                                                                                           
            break;
        case 6: // tamanio pila
            elementos_pila(&pila, 2);
            break;
        case 7: // imprimir pila
            print_pila(&pila);
            break;
        }
        system("pause");

    } while (op != 0);

    return 0;
}
