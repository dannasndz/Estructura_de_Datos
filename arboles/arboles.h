#include <stdio.h>
#include <stdlib.h>

typedef struct _Nodo
{
    int dato;
    struct _Nodo *izq;
    struct _Nodo *der;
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
        printf("%d,", arbol->dato);
        return 1;
    }
    return 0;
}

int inOrden(Tnodo *arbol)
{
    if (arbol != NULL)
    {
        inOrden(arbol->izq);
        printf("%d,", arbol->dato);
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

Tnodo *buscarNodo(Tnodo *arbol, int dato, int *pos)
{
    if (arbol == NULL)
    {
        return NULL;
    }
    (*pos)++; // contador para saber posicion
    if (arbol->dato == dato)
    {
        return arbol;
    }

    Tnodo *nodoEncontrado = buscarNodo(arbol->izq, dato, pos);
    if (nodoEncontrado == NULL)
    {
        nodoEncontrado = buscarNodo(arbol->der, dato, pos);
    }

    return nodoEncontrado;
}

Tnodo *minimoValorNodo(Tnodo *nodo)
{
    Tnodo *actual = nodo;
    while (actual && actual->izq != NULL)
    {
        actual = actual->izq;
    }
    return actual;
}

Tnodo *eliminarNodo(Tnodo *arbol, int dato)
{
    if (arbol == NULL)
    {
        return NULL;
    }
    if (dato < arbol->dato)
    {
        arbol->izq = eliminarNodo(arbol->izq, dato);
    }
    else if (dato > arbol->dato)
    {
        arbol->der = eliminarNodo(arbol->der, dato);
    }
    else
    {
        if (arbol->izq == NULL)
        {
            Tnodo *temp = arbol->der;
            free(arbol);
            return temp;
        }
        else if (arbol->der == NULL)
        {
            Tnodo *temp = arbol->izq;
            free(arbol);
            return temp;
        }
        Tnodo *temp = minimoValorNodo(arbol->der);
        arbol->dato = temp->dato;
        arbol->der = eliminarNodo(arbol->der, temp->dato);
    }
    return arbol;
}

int contarNodos(Tnodo *arbol)
{
    if (arbol == NULL)
    {
        return 0;
    }
    return 1 + contarNodos(arbol->izq) + contarNodos(arbol->der);
}

int profundidadArbol(Tnodo *arbol)
{
    if (arbol == NULL)
    {
        return 0;
    }
    int pIzq = profundidadArbol(arbol->izq);
    int pDer = profundidadArbol(arbol->der);
    if (pIzq > pDer)
    {
        return pIzq + 1;
    }
    else
    {
        return pDer + 1;
    }
}

int estaBalanceado(Tnodo *arbol)
{
    if (arbol == NULL)
    {
        return 1;
    }
    int pIzq = profundidadArbol(arbol->izq);
    int pDer = profundidadArbol(arbol->der);
    if (abs(pIzq - pDer) <= 1 && estaBalanceado(arbol->izq) && estaBalanceado(arbol->der))
    {
        return 1;
    }
    return 0;
}

int completo(Tnodo *arbol)
{
    if (arbol == NULL)
    {
        return 1;
    }
    else
    {
        if ((arbol->izq == NULL && arbol->der == NULL))
        {
            return 1;
        }
        else
        {
            if (arbol->izq != NULL && arbol->der != NULL)
            {
                return (completo(arbol->izq) && completo(arbol->der));
            }
            else
            {
                return 0;
            }
        }
    }
}

void modificarNodo(Tnodo *arbol, int valorViejo, int valorNuevo, int *pos)
{
    Tnodo *nodo = buscarNodo(arbol, valorViejo, pos);
    if (nodo != NULL)
    {
        nodo->dato = valorNuevo;
        printf("Nodo modificado en la posicion: %d\n", *(pos));
    }
    else
    {
        printf("Nodo con dato %d no encontrado.\n", valorViejo);
    }
}