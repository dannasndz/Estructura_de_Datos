#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANIO 20

typedef struct _Nodo
{
    char clave[50];
    char valor[50];
    struct _Nodo *sig;
} TNodo;

typedef struct
{
    TNodo *elementos[TAMANIO];
} TablaHash;

// Función de hash
unsigned int hash(char *clave)
{
    unsigned int hash = 0;
    while (*clave)
    {
        hash = (hash << 5) + *clave++;
    }
    return hash % TAMANIO;
}

TNodo *crearNodo(char clave[], char valor[])
{
    TNodo *nuevoNodo = (TNodo *)malloc(sizeof(TNodo));
    strcpy(nuevoNodo->clave, clave);
    strcpy(nuevoNodo->valor, valor);
    nuevoNodo->sig = NULL;
    return nuevoNodo;
}
// Inicializar la tabla hash
void inicializarTabla(TablaHash *tabla)
{
    for (int i = 0; i < TAMANIO; i++)
    {
        tabla->elementos[i] = NULL;
    }
}

// Insertar un nuevo elemento en la tabla hash
void insertarElemento(TablaHash *tabla, char *clave, char *valor)
{
    unsigned int indice = hash(clave);
    TNodo *nuevoNodo = crearNodo(clave, valor); 
    if (tabla->elementos[indice] == NULL)
    {
        tabla->elementos[indice] = nuevoNodo;
    }
    else
    {
        TNodo *temp = tabla->elementos[indice];
        while (temp->sig != NULL)
        {
            temp = temp->sig;
        }
        temp->sig = nuevoNodo;
    }
    printf("Elemento insertado con clave %s y valor %s\n", clave, valor);
}

// Buscar un elemento en la tabla hash
TNodo *buscarElemento(TablaHash *tabla, char *clave)
{
    unsigned int indice = hash(clave);
    TNodo *temp = tabla->elementos[indice];
    while (temp)
    {
        if (strcmp(temp->clave, clave) == 0)
        {
            return temp;
        }
        temp = temp->sig;
    }
    return NULL;
}

// Eliminar un elemento de la tabla hash
void eliminarElemento(TablaHash *tabla, char *clave)
{
    unsigned int indice = hash(clave);
    TNodo *nodo = tabla->elementos[indice];
    TNodo *anterior = NULL;
    while (nodo)
    {
        if (strcmp(nodo->clave, clave) == 0)
        {
            if (anterior)
            {
                anterior->sig = nodo->sig;
            }
            else
            {
                tabla->elementos[indice] = nodo->sig;
            }
            free(nodo);
            printf("Elemento con clave %s eliminado.\n", clave);
            return;
        }
        anterior = nodo;
        nodo = nodo->sig;
    }
    printf("Elemento no encontrado.\n");
}

// Actualizar un elemento en la tabla hash
void actualizarElemento(TablaHash *tabla, char *clave, char *nuevoValor)
{
    TNodo *nodo = buscarElemento(tabla, clave);
    if (nodo)
    {
        strcpy(nodo->valor, nuevoValor);
        printf("Elemento actualizado con nuevo valor %s\n", nuevoValor);
    }
    else
    {
        printf("Clave no encontrada.\n");
    }
}

// Listar todos los elementos de la tabla hash
void listarElementos(TablaHash *tabla)
{
    for (int i = 0; i < TAMANIO; i++)
    {
        TNodo *actual = tabla->elementos[i];
        printf("Indice %d: ", i);
        while (actual != NULL)
        {
            printf("(Clave: %s, Valor: %s) -> ", actual->clave, actual->valor);
            actual = actual->sig;
        }
        printf("NULL\n");
    }
}
