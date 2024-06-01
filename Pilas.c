#include "Bocanada.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct _Nodo
{
    int num;
    struct _Nodo *siguiente;
} Tnodo;

typedef struct _Pila
{
    Tnodo *tope;
} TPila;

int mnsj(void);
int pedir_num(void);

Tnodo *crear_nodo(int *n);
void push(int *n, TPila *pila, int *i);
int pop(TPila *pila, int *i, int op);
void elementos_pila(TPila *pila, int op);
void print_pila(TPila *pila);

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
            break;
        case 6: // tamanio pila
            elementos_pila(&pila, 2);
            printf("Pila vaciada\n");
            break;
        case 7: // imprimir pila
            print_pila(&pila);
            break;
        }
        system("pause");

    } while (op != 0);

    return 0;
}

int mnsj(void)
{
    int op;
    system("CLS");
    printf("           --- MENU --- \n");
    printf("1- Crear un nodo\n");
    printf("2- Push\n");
    printf("3- Pop\n");
    printf("4- Verificar pila vacia\n");
    printf("5- Vaciar pila\n");
    printf("6- Tamanio de pila\n");
    printf("7- Imprimir pila\n");
    printf("0- SALIR\n");
    op = validar("Ingresa una opcion: ", 0, 7);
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
    (*i)++;
}

int pop(TPila *pila, int *i, int op)
{
    if (op == 1) // eliminar nodo de la pila
    {
        if (pila->tope == NULL)
        {
            return -1;
        }
        else
        {
            Tnodo *temp = pila->tope;
            pila->tope = pila->tope->siguiente;
            (*i)--;
            int num = temp->num;
            free(temp);
            return num;
        }
    }
    else // vaciar pila completamente
    {
        int num = -1;
        while (pila->tope != NULL)
        {
            Tnodo *temp = pila->tope;
            pila->tope = pila->tope->siguiente;
            num = temp->num;
            free(temp);
            (*i)--;
        }
        return num;
    }
}

void elementos_pila(TPila *pila, int op)
{
    if (pila->tope == NULL)
    {
        printf("La pila se encuentra vacia\n");
    }
    else if (op == 1)
    {
        printf("La pila no esta vacia.\n");
    }
    else
    {
        int i = 0;
        Tnodo *temp = pila->tope;
        while (temp != NULL)
        {
            temp = temp->siguiente;
            i++;
        }
        printf("Pila con %d elementos\n", i);
    }
}

void print_pila(TPila *pila)
{
    int i = 1;
    if (pila->tope == NULL)
    {
        printf("No hay nodos dentro de la pila\n");
    }
    else
    {
        Tnodo *temp = pila->tope;
        while (temp != NULL)
        {
            printf("Dato [%d]: %d\n", i, temp->num);
            temp = temp->siguiente;
            i++;
        }
    }
}