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