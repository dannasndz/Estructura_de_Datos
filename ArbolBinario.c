#include <stdio.h>
#include <stdlib.h>
 
typedef struct _Nodo
{
    int dato;
    struct nodo *izq;
    struct nodo *der;
} Tnodo;

Tnodo *crearNodo(int dato)
{
    Tnodo *nodo = (Tnodo *)malloc(sizeof(Tnodo));
    nodo->dato = dato;
    nodo->der = NULL;
    nodo->izq = NULL;

    return nodo;
}

void insertar(Tnodo *arbol, int num)
{
    if (num > arbol->dato)
    {
        if (arbol->der == NULL)
        {
            arbol->der = crearNodo(num);
        }
        else
        {
            insertar(arbol->der, num);
        }
    }
    else
    {
        if (arbol->izq == NULL)
        {
            arbol->izq = crearNodo(num);
        }
        else
        {
            insertar(arbol->izq, num);
        }
    }
}

int postOrden(Tnodo *arbol)
{
    if (arbol != NULL)
    {
        postOrden(arbol->izq);
        postOrden(arbol->der);
        printf("%d", arbol->dato);
        return 1;
    }
    return 0;
}

int inOrden(Tnodo *arbol)
{
    if (arbol != NULL)
    {
        inOrden(arbol->izq);
        printf("%d", arbol->dato);
        inOrden(arbol->der);
        return 1;
    }
    return 0;
}

int preOrden(Tnodo *arbol)
{
    if (arbol != NULL)
    {
        printf("%d,", arbol->dato);
        preOrden(arbol->izq);
        preOrden(arbol->der);
        return 1;
    }
    return 0;
}

int mnsj(void)
{
    int op;
    printf("--- MENU ARBOL ---\n");
    printf("1- Insertar dato\n");
    printf("2- Pre Orden\n");
    printf("3- In Orden\n");
    printf("4- Post Orden\n");
    printf("0- SALIR\n");
    printf("Ingrese una opcion: ");
    scanf("%d", &op);

    return op;
}

void funciones(int op, Tnodo *arbol)
{
    int num;
    switch (op)
    {
    case 1: // insertar dato al arbol
        printf("Ingrese el dato a insertar: ");
        scanf("%d", &num);
        insertar(arbol, num);
        break;
    case 2: // imprimir ne pre orden
        if (!preOrden(arbol))
        {
            printf("El arbol se encuentra vacio\n");
        }
        break;
    case 3: // imprimir en in orden
        if (!inOrden(arbol))
        {
            printf("El arbol se encuentra vacio\n");
        }
        break;
    case 4: // imprimir en post orden
        if (!postOrden(arbol))
        {
            printf("El arbol se encuentra vacio\n");
        }
        break;
    }
}

int main()
{
    int op, num;
    Tnodo arbol;
    arbol.der = NULL;
    arbol.izq = NULL;
    
    printf("Inserte numero raiz: ");
    scanf("%d", &num);
    arbol.dato = num;

    do
    {
        system("cls"); 
        op = mnsj();
        system("cls");
        funciones(op, &arbol);
        printf("\n");
        system("pause");
    } while (op != 0);

    return 0;
}