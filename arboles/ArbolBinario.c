#include "arboles.h"

int mnsj(void)
{
    int op;
    printf("--- MENU ARBOL ---\n");
    printf("1- Insertar dato\n");
    printf("2- Buscar nodo\n");
    printf("3- Eliminar nodo\n");
    printf("4- Pre Orden\n");
    printf("5- In Orden\n");
    printf("6- Post Orden\n");
    printf("7- Contar nodos\n");
    printf("8- Profundidad\n");
    printf("9- Arbol completo\n");
    printf("10- Arbol balanceado\n");
    printf("11- Modificar nodo\n");
    printf("0- SALIR\n");
    printf("Ingrese una opcion: ");
    scanf("%d", &op);
    return op;
}

void funciones(int op, Tnodo *arbol)
{
    int num, num2, pos = 0;
    switch (op)
    {
    case 1: // insertar dato al arbol
        printf("Ingrese el dato a insertar: ");
        scanf("%d", &num);
        insertar(arbol, num);
        break;
    case 2: // buscar nodo especifico
        printf("Ingrese el dato a buscar: ");
        scanf("%d", &num);
        Tnodo *res = buscarNodo(arbol, num, &pos);
        if (res == NULL)
        {
            printf("No se encontro el dato.\n");
        }
        else
        {
            printf("Nodo encontrado en la posicion %d\n", pos);
        }
        break;
    case 3: // eliminar nodo
        printf("Ingrese el dato a eliminar: ");
        scanf("%d", &num);
        arbol = eliminarNodo(arbol, num);
        break;
    case 4: // imprimir ne pre orden
        if (!preOrden(arbol))
        {
            printf("El arbol se encuentra vacio\n");
        }
        break;
    case 5: // imprimir en in orden
        if (!inOrden(arbol))
        {
            printf("El arbol se encuentra vacio\n");
        }
        break;
    case 6: // imprimir en post orden
        if (!postOrden(arbol))
        {
            printf("El arbol se encuentra vacio\n");
        }
        break;
    case 7: // nodos en el arbol
        printf("La cantidad de nodos en el arbol es: %d\n", contarNodos(arbol));
        break;
    case 8: // profudidad
        printf("La profundidad del arbol es: %d\n", profundidadArbol(arbol));
        break;
    case 9: // saber si el arbol es completo
        if ((completo(arbol)))
        {
            printf("El arbol es completo.\n");
        }
        else
        {
            printf("El arbol no es completo.\n");
        }
        break;
    case 10: // saber si el arbol esta balanceado
        if (estaBalanceado(arbol))
        {
            printf("El arbol se encuentra balanceado.\n");
        }
        else
        {
            printf("El arbol no esta balanceado.\n");
        }
        break;
    case 11: // modificar un nodo del arbol
        pos = 0;
        printf("Ingrese el dato del nodo a modificar: ");
        scanf("%d", &num);
        printf("Ingrese el nuevo dato para el nodo: ");
        scanf("%d", &num2);
        modificarNodo(arbol, num, num2, &pos);
        break;
        system("pause");
    }
}

int main()
{
    int op, num;
    Tnodo arbol;
    arbol.der = NULL;
    arbol.izq = NULL;

    printf("Inserte numero arbol: ");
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