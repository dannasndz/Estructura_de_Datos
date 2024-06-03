#include <stdio.h>
#include <stdlib.h>

typedef struct _Nodo
{
    int num;
    struct _Nodo *siguiente;
} Tnodo;

typedef struct _Cola
{
    Tnodo *tope;
} TCola;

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

void encolar(int *dato, TCola *cola, int *i)
{
    Tnodo *nodo = crear_nodo(dato);
    if (cola->tope == NULL) // cola vacia, insertar en el tope
    {
        cola->tope = nodo;
        printf("Nodo agregado a la cola con exito\n");
    }
    else // cola con nodo en el tope, buscar el siguiente que apunte a null para insertar
    {
        Tnodo *temp = cola->tope;
        while (temp->siguiente != NULL)
        {
            temp = temp->siguiente;
        }
        temp->siguiente = nodo;
        printf("Nodo agregado a la cola con exito\n");
    }
    (*i)++;
}

int desencolar(TCola *cola, int *i, int op)
{
    if (op == 1) // eliminar nodo de la cola
    {
        if (cola->tope == NULL)
        {
            return -1;
        }
        else
        {
            Tnodo *temp = cola->tope;
            cola->tope = cola->tope->siguiente;
            int num = temp->num; // Obtener el número antes de liberar la memoria
            (*i)--;
            free(temp);
            return num;
        }
    }
    else // vaciar cola completamente
    {
        int num = -1;
        while (cola->tope != NULL)
        {
            Tnodo *temp = cola->tope;
            cola->tope = cola->tope->siguiente;
            num = temp->num; 
            free(temp);
            (*i)--;
        }
        return num;
    }
}

void printCola(TCola *cola)
{
    if (cola->tope == NULL) // cola vacia
    {
        printf("La cola se encuentra vacia\n");
    }
    else
    {
        printf("Primer elemento: [%d]", cola->tope->num);
    }
}

void elementos_cola(TCola *cola, int op)
{
    if (cola->tope == NULL)
    {
        printf("La cola se encuentra vacia\n");
    }
    else if (op == 1)
    {
        printf("La cola no esta vacia\n");
    }
    else
    {
        int i = 0;
        Tnodo *temp = cola->tope;
        while (temp != NULL)
        {
            temp = temp->siguiente;
            i++;
        }
        printf("Pila con %d elementos\n", i);
    }
}