#include "TablaHash.h"

int mnsj()
{
    int op;
    printf("\n------------ MENU ------------\n");
    printf("1- Insertar un nuevo elemento\n");
    printf("2- Buscar un elemento\n");
    printf("3- Eliminar un elemento\n");
    printf("4- Actualizar un elemento\n");
    printf("5- Listar todos los elementos\n");
    printf("0- Salir\n");
    printf("-------------------------------\n");
    printf("Ingrese una opcion: ");
    scanf("%d", &op);
    return op;
}

void funciones(int op, TablaHash *tabla)
{
    char clave[50], valor[50];
    switch (op)
    {
    case 1: // Insertar un nuevo elemento
        printf("Ingrese la clave: ");
        scanf("%s", clave);
        printf("Ingrese el valor: ");
        scanf("%s", valor);
        insertarElemento(tabla, clave, valor);
        break;
    case 2: // Buscar un elemento
        printf("Ingrese la clave a buscar: ");
        scanf("%s", clave);
        TNodo *nodo = buscarElemento(tabla, clave);
        if (nodo)
        {
            printf("Elemento encontrado: Clave: %s, Valor: %s\n", nodo->clave, nodo->valor);
        }
        else
        {
            printf("Elemento no encontrado.\n");
        }
        break;
    case 3: // Eliminar un elemento
        printf("Ingrese la clave del elemento a eliminar: ");
        scanf("%s", clave);
        eliminarElemento(tabla, clave);
        break;
    case 4: // Actualizar un elemento
        printf("Ingrese la clave del elemento a actualizar: ");
        scanf("%s", clave);
        printf("Ingrese el nuevo valor: ");
        scanf("%s", valor);
        actualizarElemento(tabla, clave, valor);
        break;
    case 5: // Listar todos los elementos
        listarElementos(tabla);
        break;
    }
}

int main()
{
    TablaHash tabla;
    inicializarTabla(&tabla);
    int op;
    do
    {
        system("cls");
        op = mnsj();
        system("cls");
        funciones(op, &tabla);
        printf("\n");
        system("pause");
    } while (op != 0);

    return 0;
}