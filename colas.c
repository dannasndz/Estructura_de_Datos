#include "Bocanada.h"

typedef struct _Nodo
{
    int num;
    struct _Nodo *siguiente;
} Tnodo;

typedef struct _Cola
{
    Tnodo *tope;
} TCola;

Tnodo *crear_nodo(int *n);
void encolar(int *dato, TCola *cola, int *i);
int desencolar(TCola *cola, int *i, int op);
void elementos_cola(TCola *cola, int op);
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
    printf("3- Elemento del frente\n");
    printf("4- Verificar cola vacia\n");
    printf("5- Obtener tamanio\n");
    printf("6- Vaciar cola\n");
    printf("0- SALIR\n");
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