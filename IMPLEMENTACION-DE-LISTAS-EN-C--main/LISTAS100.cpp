#include<iostream>
#include<conio.h>
#include<stdio.h>
#include<stdlib.h>
using namespace std;

struct Nodo {
    int dato;
    Nodo *enlace;
};

void insertarLista(Nodo *&, int n);
void mostrarLista(Nodo *lista);
void menu();
void buscarlista(Nodo *lista, int n);
void eliminarelemento(Nodo *&lista, int n);
int sumarElemtos(Nodo* lista);
float promedioElementos(Nodo *lista);

Nodo *lista = NULL; //de manera global

int main() {
    menu();
    getch();
    return 0;
}

void insertarLista(Nodo *&lista, int n) {
    Nodo *nuevo_nodo = new Nodo();
    nuevo_nodo->dato = n;
    
    Nodo *aux1 = lista;
    Nodo *aux2;
    
    while((aux1 != NULL) && (aux1->dato < n)) {
        aux2 = aux1;
        aux1 = aux1->enlace;
    }
    
    if(lista == aux1) {
        lista = nuevo_nodo;
    }
    else {
        aux2->enlace = nuevo_nodo;
    }
    nuevo_nodo->enlace = aux1;    
    cout << "Elemento " << n << " insertado a la lista correctamente." << endl;
}

void mostrarLista(Nodo *lista) {
    Nodo *listaActual = lista;
    cout << "lista : { ";
    while(listaActual != NULL) {
        cout << listaActual->dato << " ";
        listaActual = listaActual->enlace;
    }
    cout << " }";
}

void menu() {
    int datoIngresar;
    int opcion;
    do {
        cout << "\tOPERACIONES CON LISTAS" << endl;
        cout << "1. Insertar un elemento a la lista." << endl;
        cout << "2. Mostrar los elementos de la lista." << endl;
        cout << "3. Buscar un elemento en la lista." << endl;
        cout << "4. Eliminar un elemento de la lista." << endl;
        cout << "5. Sumar elementos de la lista." << endl;
        cout << "6. Promedio de elementos." << endl;
        cout << "7. Salir" << endl;
        cout << "Digite una opcion: ";
        cin >> opcion;
        
        switch(opcion) {
            case 1:
                cout << "Ingrese un numero para la lista...: ";
                cin >> datoIngresar;
                insertarLista(lista, datoIngresar);
                cout << endl;
                system("pause");
                break;
            case 2:
                mostrarLista(lista);
                cout << endl;
                system("pause");
                break;
            case 3:
                cout << "Digite el elemento de la lista que desea buscar: ";
                cin >> datoIngresar;
                buscarlista(lista, datoIngresar);
                cout << endl;
                system("pause");
                break;
            case 4:
                cout << "Digite el elemento que desea eliminar de la lista: ";
                cin >> datoIngresar;
                eliminarelemento(lista, datoIngresar);
                cout << endl;
                system("pause");
                break;
            case 5:
                cout << "Suma de elementos: " << sumarElemtos(lista) << endl;
                system("pause");
                break;
            case 6:
                cout << "Promedio de elementos: " << promedioElementos(lista) << endl;
                system("pause");
                break;
        }
        system("cls");
    } while(opcion != 7);
}

void buscarlista(Nodo *lista, int n) {
    bool indicador = false;
    Nodo *actualLista = lista;
    while((actualLista != NULL) && (actualLista->dato <= n)) {
        if (actualLista->dato == n) {
            indicador = true;
        }
        actualLista = actualLista->enlace;
    }
    if (indicador == true) {
        cout << "El elemento " << n << " ha sido encontrado en la lista." << endl;
    } else {
        cout << "El elemento " << n << " no ha sido encontrado en la lista." << endl;
    }
}

void eliminarelemento(Nodo *&lista, int n) {
    if(lista != NULL) {
        Nodo *borrar;
        Nodo *anterior = NULL;
        borrar = lista;
        
        while((borrar != NULL) && (borrar->dato != n)) {
            anterior = borrar;
            borrar = borrar->enlace;
        }
        if(borrar == NULL) {
            cout << "El elemento no ha sido encontrado." << endl;
        } else if(anterior == NULL) {
            lista = lista->enlace;
            delete borrar;
        } else {
            anterior->enlace = borrar->enlace;
            delete borrar;
        }
    }
}

int sumarElemtos(Nodo* lista) {
    int suma = 0;
    Nodo* actual = lista;
    while(actual != NULL) {
        suma += actual->dato;
        actual = actual->enlace;
    }
    return suma;
}

float promedioElementos(Nodo *lista) {
    // Caso base
    if(lista == NULL) {
        cout << "La lista esta vacia." << endl;
        return 0.0f;
    }
    
    // Contar el numero de elementos
    int contador = 0;
    Nodo *actual = lista;
    while(actual != NULL) {
        contador++;
        actual = actual->enlace;
    }
    
    int sumaTotal = sumarElemtos(lista);
    float promedio = static_cast<float>(sumaTotal)/contador;
    return promedio;
}