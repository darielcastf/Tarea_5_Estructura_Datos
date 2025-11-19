#include "Vellonera.h"
#include <fstream>
#include <string>
#include <vector>
#include <iostream>

using namespace std;

Vellonera::Vellonera(): _repetir(false), _primera(NULL) , _ultima(NULL),  _actual(NULL)
{
}

void Vellonera::Agregar(Cancion* cancion)
{
    // Si la lista está vacía
    if(_primera == NULL)
    {
        _primera = cancion;
        _ultima = cancion;
        _actual = cancion;
        cancion->SetSiguiente(NULL);
        cancion->SetAnterior(NULL);
    }
    else
    {
        // Agregar al final de la lista
        _ultima->SetSiguiente(cancion);
        cancion->SetAnterior(_ultima);
        cancion->SetSiguiente(NULL);
        _ultima = cancion;
    }
    
    // Ordenar las canciones después de agregar
    OrdenarCanciones();
}

void Vellonera::OrdenarCanciones()
{    
    // Bubble sort para lista doblemente enlazada
    if(_primera == NULL || _primera->GetSiguiente() == NULL)
        return;
    
    bool intercambio = true;
    
    while(intercambio)
    {
        intercambio = false;
        Cancion* actual = _primera;
        
        while(actual != NULL && actual->GetSiguiente() != NULL)
        {
            Cancion* siguiente = actual->GetSiguiente();
            
            // Comparar duraciones (menor a mayor)
            if(actual->GetDuracion().GetTiempoTotal() > siguiente->GetDuracion().GetTiempoTotal())
            {
                // Intercambiar datos de las canciones
                string tempTitulo = actual->GetTitulo();
                string tempArtista = actual->GetArtista();
                tiempo tempDuracion = actual->GetDuracion();
                
                actual->SetTitulo(siguiente->GetTitulo());
                actual->SetArtista(siguiente->GetArtista());
                actual->SetDuracion(siguiente->GetDuracion());
                
                siguiente->SetTitulo(tempTitulo);
                siguiente->SetArtista(tempArtista);
                siguiente->SetDuracion(tempDuracion);
                
                intercambio = true;
            }
            
            actual = actual->GetSiguiente();
        }
    }
}

void Vellonera::CancionSiguiente()
{
    if(_actual == NULL)
    {
        cout << "No hay canciones en la vellonera" << endl;
        return;
    }
    
    // Si hay una siguiente canción
    if(_actual->GetSiguiente() != NULL)
    {
        _actual = _actual->GetSiguiente();
        cout << "Avanzando a: " << _actual->GetTitulo() << endl;
    }
    // Si está en la última y la repetición está activada
    else if(_repetir)
    {
        _actual = _primera;
        cout << "Volviendo al inicio: " << _actual->GetTitulo() << endl;
    }
    else
    {
        cout << "Ya está en la última canción" << endl;
    }
}

void Vellonera::CancionAnterior()
{
    if(_actual == NULL)
    {
        cout << "No hay canciones en la vellonera" << endl;
        return;
    }
    
    // Si hay una canción anterior
    if(_actual->GetAnterior() != NULL)
    {
        _actual = _actual->GetAnterior();
        cout << "Retrocediendo a: " << _actual->GetTitulo() << endl;
    }
    // Si está en la primera y la repetición está activada
    else if(_repetir)
    {
        _actual = _ultima;
        cout << "Yendo al final: " << _actual->GetTitulo() << endl;
    }
    else
    {
        cout << "Ya está en la primera canción" << endl;
    }
}

bool Vellonera::Eliminar(int indice)
{
    if(_primera == NULL || indice < 0)
        return false;
    
    Cancion* temp = _primera;
    int contador = 0;
    
    // Buscar la canción en el índice especificado
    while(temp != NULL && contador < indice)
    {
        temp = temp->GetSiguiente();
        contador++;
    }
    
    // Si no se encontró el índice
    if(temp == NULL)
        return false;
    
    // Caso 1: Eliminar el único nodo
    if(_primera == _ultima)
    {
        _primera = NULL;
        _ultima = NULL;
        _actual = NULL;
    }
    // Caso 2: Eliminar el primer nodo
    else if(temp == _primera)
    {
        _primera = _primera->GetSiguiente();
        _primera->SetAnterior(NULL);
        
        if(_actual == temp)
            _actual = _primera;
    }
    // Caso 3: Eliminar el último nodo
    else if(temp == _ultima)
    {
        _ultima = _ultima->GetAnterior();
        _ultima->SetSiguiente(NULL);
        
        if(_actual == temp)
            _actual = _ultima;
    }
    // Caso 4: Eliminar un nodo intermedio
    else
    {
        Cancion* anterior = temp->GetAnterior();
        Cancion* siguiente = temp->GetSiguiente();
        
        anterior->SetSiguiente(siguiente);
        siguiente->SetAnterior(anterior);
        
        if(_actual == temp)
            _actual = siguiente;
    }
    
    delete temp;
    return true;
}