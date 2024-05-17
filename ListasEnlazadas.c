#include "Bocanada.h"

typedef struct _Alumno
{
    int *matricula;
    char ap_pa[30];
    char ap_ma[30];
    char nombre[30];
    int carrera;

} Talumno;

typedef struct _Nodo
{
    Talumno alumno;
    struct nodo *siguiente;

} Tnodo;

typedef struct _Lista
{
    Tnodo *cabeza;
} Tlista;

Tnodo *crear_nodo(Talumno *alumno);
void nodo_inicial(Tlista *lista, Talumno *alumno);
void nodo_final(Tlista *lista, Talumno *alumno);
void nodo_especifico(Tlista *lista, Talumno *alumno, int n);
void liberar_nodo(Tnodo *nodo);
int mnsj(void);
Talumno info_alumno(void);
void print_lista(Tlista *lista);

int main()
{
    int op, pos;
    Talumno alumno_nuevo;
    alumno_nuevo.matricula = NULL;
    Talumno temp;
    Tlista lista;
    lista.cabeza = NULL;
    do
    {
        system("CLS");
        op = mnsj();
        system("CLS");
        switch (op)
        {
        case 1: // crear nodo
            temp = info_alumno();
            alumno_nuevo = temp;
            break;
        case 2: // agregar nodo creado al inicio de la lista
            if (alumno_nuevo.matricula == NULL)
            {
                printf("No hay informacion para agregar al nodo\n");
            }
            else
            {
                nodo_inicial(&lista, &alumno_nuevo); 
                printf("Nodo inicial exitoso\n");
            }
            break;
        case 3: // agregar nodo nuevo en posicion especifica
            pos = validar("En que posicion desea agregar el nodo nuevo?\nIngresa una respuesta entre 0-100: ", 0, 100);
            nodo_especifico(&lista, &alumno_nuevo, pos);
            printf("Nodo en posicion especifica exitoso\n");
            break;
        case 4:                                // agregar nodo en posicion final
            nodo_final(&lista, &alumno_nuevo); 
            printf("Nodo final exitoso\n");
            break;
        case 5:
            print_lista(&lista);
            break;
        }
        system("PAUSE");
    } while (op != 0);

    return 0;
}

int mnsj(void)
{
    int op;
    system("CLS");
    printf("             --- MENU --- \n");
    printf("1- Crear un nodo\n");
    printf("2- Agregar nodo al inicio\n");
    printf("3- Agregar nodo en posicion especifica\n");
    printf("4- Agregar nodo al final\n");
    printf("5- Imprimir lista\n");
    printf("0- SALIR\n");
    op = validar("Ingresa una opcion: ", 0, 5);
    system("CLS");
    return op;
}

Talumno info_alumno(void) 
{
    Talumno persona;
    int op, mat;
    char nom[30], ap_pa[30], ap_ma[30];
    printf("Desea llenar su informacio?\n1-Si\n2-No\n");
    op = validar("Ingresa una opcion: ", 1, 2);
    system("CLS");
    if (op == 1)
    {
        printf("Matricula: ");
        scanf("%d", &mat);
        persona.matricula = &mat;
        system("CLS");
        printf("Nombre: ");
        fflush(stdin);
        gets(nom);
        strcpy(persona.nombre, nom);
        system("CLS");
        printf("Apellido paterno: ");
        fflush(stdin);
        gets(ap_pa);
        strcpy(persona.ap_pa, ap_pa);
        system("CLS");
        printf("Apellido materno: ");
        fflush(stdin);
        gets(ap_ma);
        strcpy(persona.ap_ma, ap_ma);
        system("CLS");
        persona.carrera = carreras();
        system("CLS");
        printf("Formulario lleno exitosamente!\n");
    }
    return persona;
}

Tnodo *crear_nodo(Talumno *alumno)
{
    Tnodo *nodo = (Tnodo *)malloc(sizeof(Tnodo));
    nodo->alumno.matricula = alumno->matricula;
    strcpy(nodo->alumno.nombre, alumno->nombre);
    strcpy(nodo->alumno.ap_pa, alumno->ap_pa);
    strcpy(nodo->alumno.ap_ma, alumno->ap_ma);
    nodo->alumno.carrera = alumno->carrera;
    nodo->siguiente = NULL;

    return nodo;
}

void nodo_inicial(Tlista *lista, Talumno *alumno)
{
    Tnodo *nodo = crear_nodo(alumno);
    nodo->siguiente = lista->cabeza;
    lista->cabeza = nodo;
}

void nodo_final(Tlista *lista, Talumno *alumno)
{
    Tnodo *nodo = crear_nodo(alumno);
    if (lista->cabeza == NULL)
    {
        lista->cabeza = nodo;
    }
    else
    {
        Tnodo *puntero = lista->cabeza;
        while (puntero->siguiente)
        {
            puntero = puntero->siguiente;
        }
        puntero->siguiente = nodo;
    }
}

void nodo_especifico(Tlista *lista, Talumno *alumno, int n)
{
    Tnodo *nodo = crear_nodo(alumno);
    if (lista->cabeza == NULL)
    {
        lista->cabeza = nodo;
    }
    else
    {
        Tnodo *puntero = lista->cabeza;
        int pos = 0;    
        while (pos < n-1 && puntero->siguiente)
        {
            puntero = puntero->siguiente;
            pos++;
        }
        nodo->siguiente = puntero->siguiente;
        puntero->siguiente = nodo;
    }
}

void liberar_nodo(Tnodo *nodo)
{
    free(nodo);
}

void print_lista(Tlista *lista)
{
    if (lista->cabeza == NULL)
    {
        printf("No hay nodos dentro de la lista\n");
    }
    else
    {
        Tnodo *temp = lista->cabeza;
        while (temp != NULL)
        {
            printf("Nombre: %s\n", temp->alumno.nombre);
            temp = temp->siguiente;
        }
    }
}