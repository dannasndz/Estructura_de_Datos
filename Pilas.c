#include "Bocanada.h"

typedef struct _Nodo
{
    int num;
    struct nodo *siguiente;

} Tnodo;

typedef struct _Pila
{
    Tnodo *tope;
} TPila;

int mnsj(void);
int pedir_num(void);

Tnodo *crear_nodo(int *n);
void push(int *n, TPila *pila, int *i);
int pop(TPila *pila, int *i);
void print_pila(TPila *pila, int *i);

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
            system("pause");
            break;
        case 3:
            retorno = pop(&pila, &i);
            printf("Numero eliminado: %d\n", retorno);
            system("PAUSE");
            break;
        case 4:
            print_pila(&pila,&i);
            system("pause");
            break;
        }

    } while (op != 0);

    return 0;
}

int mnsj(void)
{
    int op;
    system("CLS");
    printf("           --- MENU --- \n");
    printf("1- Crear un nodo\n");
    printf("2- Agregar nodo a la pila\n");
    printf("3- Eliminar nodo de la pila\n");
    printf("4- Imprimir pila\n");
    printf("0- SALIR\n");
    op = validar("Ingresa una opcion: ", 0, 4);
    system("CLS");
    return op;
}

int pedir_num(void)
{
    int num;
    printf("Ingrese un numero: ");
    scanf("%d", &num);

    return num;
}

Tnodo *crear_nodo(int *n)
{
    Tnodo *nodo = (Tnodo *)malloc(sizeof(Tnodo));
    nodo->num = *n;
    nodo->siguiente = NULL;

    return nodo;
}

void push(int *n, TPila *pila, int *i)
{
    Tnodo *nodo = crear_nodo(n);
    if (pila->tope == NULL) // la pila esta vacia (no hay nodos dentro de el)
    {
        pila->tope = nodo;
        printf("Nodo agregado a la pila\n");
    }
    else
    {
        nodo->siguiente = pila->tope;
        pila->tope = nodo;
        printf("Nodo agregado a la pila\n");
    }
    i++;
}

int pop(TPila *pila, int *i) // eliminar nodo de la pila
{
    if (pila->tope == NULL)
    {
        printf("La pila se encuentra vacia\n");
    }
    else
    {
        Tnodo *temp = pila->tope;
        pila->tope = pila->tope->siguiente;
        i--;
        return (temp->num);
    }
}

void print_pila(TPila *pila, int *i)
{
    if (pila->tope == NULL)
    {
        printf("No hay nodos dentro de la pila\n");
    }
    else
    {
        Tnodo *temp = pila->tope;
        while (temp != NULL)
        {
            printf("Dato [%d]: %d\n",*i, temp->num);
            temp = temp->siguiente;
        }
    }
}

