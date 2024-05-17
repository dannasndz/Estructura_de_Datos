#include "Bocanada.h"

typedef struct _Nodo
{
    int num;
    struct nodo *siguiente;
} Tnodo;

typedef struct _Cola
{
    Tnodo *tope;
} TCola;

Tnodo *crear_nodo(int *n);
void encolar(int *dato, TCola *cola, int *i);
int desencolar(TCola *cola, int *i);
void printCola(TCola *cola);

int pedir_num(void);
int mnsj(void);
void funciones(int op, TCola *cola, int *i);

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

// encolar, desencolar, checar su tamanio y verificar si esta vacio

int pedir_num(void)
{
    int num;
    printf("Ingrese un numero: ");
    scanf("%d", &num);

    return num;
}

int mnsj(void)
{
    int op;
    system("CLS");
    printf("           --- MENU --- \n");
    printf("1- Agregar nodo a la cola\n");
    printf("2- Eliminar nodo de la cola\n");
    printf("3- Imprimir cola\n");
    printf("0- SALIR\n");
    op = validar("Ingresa una opcion: ", 0, 3);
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
        retorno = desencolar(cola, i);
        printf("Numero %d eliminado", retorno);
        break;
    case 3: // imprimir
        printCola(cola);
        break;
    }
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

int desencolar(TCola *cola, int *i)
{
    if (cola->tope == NULL)
    {
        printf("La cola se encuentra vacia\n");
    }
    else
    {
        Tnodo *temp = cola->tope;
        cola->tope = cola->tope->siguiente;
        (*i)--;
        return (temp->num);
    }
}

void printCola(TCola *cola)
{
    int i=0;
    if (cola->tope == NULL) // cola vacia
    {
        printf("La cola se encuentra vacia\n");
    }
    else
    {
        Tnodo *temp = cola->tope;
        while (temp != NULL)
        {
            printf("Dato en cola [%d]: %d\n", i++, temp->num);
            temp = temp->siguiente;
        }
    }
}

// para desencolar, se elimina el primer elemento,
// ahora el tope sera  el siguiente del tope anterior