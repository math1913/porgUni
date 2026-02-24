#include "../include/personasLDE.h"

typedef struct rep_nodo *TNodo;
struct rep_nodo
{
    TPersona persona;
    TNodo sig;
    TNodo ant;
};
struct rep_personasLDE
{
    TNodo prim;
    TNodo ult;
    nat cant;
};

TPersonasLDE crearTPersonasLDE()
{
    TPersonasLDE cabezal = new rep_personasLDE;
    cabezal->prim = NULL;
    cabezal->ult = NULL;
    cabezal->cant = 0;
    return cabezal;
}

void insertarTPersonasLDE(TPersonasLDE &personas, TPersona persona, nat pos)
{
    TNodo nuevo = new rep_nodo;
    nuevo->persona = persona;
    if (personas->cant == 0)
    {
        personas->prim = nuevo;
        personas->ult = nuevo;
        nuevo->sig = nuevo;
        nuevo->ant = nuevo;
    }
    else if ((pos > personas->cant) || (pos == 1))
    {
        personas->ult->sig = nuevo;
        personas->prim->ant = nuevo;
        nuevo->sig = personas->prim;
        nuevo->ant = personas->ult;
        if (pos > personas->cant)
            personas->ult = nuevo;
        else
            personas->prim = nuevo;
    }
    else
    {
        TNodo aux = NULL;
        if (pos <= (personas->cant / 2))
        {
            aux = personas->prim;
            for (nat i = 1; i < pos; i++)
                aux = aux->sig;
        }
        else
        {
            aux = personas->ult;
            for (nat i = personas->cant; i < pos; i++)
                aux = aux->sig;
        }
        nuevo->ant = aux->ant;
        nuevo->sig = aux;
        aux->ant->sig = nuevo;
        aux->ant = nuevo;
    }
    personas->cant++;
}

void liberarTPersonasLDE(TPersonasLDE &personasLDE)
{
    while ((personasLDE->prim != NULL) && (personasLDE->prim != personasLDE->ult))
    {
        TNodo aBorrar = personasLDE->ult;
        personasLDE->ult = personasLDE->ult->ant;
        liberarTPersona(aBorrar->persona);
        delete aBorrar;
    }
    if (personasLDE->prim != NULL)
    {
        liberarTPersona(personasLDE->prim->persona);
        delete personasLDE->prim;
    }
    delete personasLDE;
    personasLDE = NULL;
}

void imprimirTPersonasLDE(TPersonasLDE personas)
{
    TNodo aux = personas->prim;
    while ((aux != NULL) && (aux != personas->ult))
    {
        imprimirTPersona(aux->persona);
        aux = aux->sig;
    }
    if (aux != NULL)
        imprimirTPersona(aux->persona);
}

nat cantidadTPersonasLDE(TPersonasLDE personas)
{
    return personas->cant;
}

void eliminarInicioTPersonasLDE(TPersonasLDE &personas)
{
    if (personas->prim != NULL)
    {
        if (personas->prim != personas->ult)
        {
            TNodo aBorrar = personas->prim;
            personas->prim = personas->prim->sig;
            personas->prim->ant = personas->ult;
            personas->ult->sig = personas->prim;
            liberarTPersona(aBorrar->persona);
            delete aBorrar;
            aBorrar = NULL;
        }
        else
        {
            liberarTPersona(personas->prim->persona);
            delete personas->prim;
            personas->prim = NULL;
            personas->ult = NULL;
        }
        personas->cant--;
    }
}

void eliminarFinalTPersonasLDE(TPersonasLDE &personas)
{
    if (personas->ult != NULL)
    {
        if (personas->prim != personas->ult)
        {
            TNodo aBorrar = personas->ult;
            personas->ult = personas->ult->ant;
            personas->prim->ant = personas->ult;
            personas->ult->sig = personas->prim;
            liberarTPersona(aBorrar->persona);
            delete aBorrar;
            aBorrar = NULL;
        }
        else
        {
            liberarTPersona(personas->prim->persona);
            delete personas->prim;
            personas->prim = NULL;
            personas->ult = NULL;
        }
    }
    personas->cant--;
}

bool estaEnTPersonasLDE(TPersonasLDE personas, nat id)
{
    if (personas->cant == 0)
        return false;
    else
    {
        TNodo aux = personas->prim;
        while ((aux != personas->ult) && (idTPersona(aux->persona) != id))
            aux = aux->sig;
        if (aux != personas->ult)
            return true;
        else if (idTPersona(aux->persona) == id)
            return true;
        else
            return false;
    }
}

TPersona obtenerDeTPersonasLDE(TPersonasLDE personas, nat id)
{
    TNodo aux = personas->prim;
    while (idTPersona(aux->persona) != id)
        aux = aux->sig;
    return aux->persona;
}

TPersonasLDE concatenarTPersonasLDE(TPersonasLDE personas1, TPersonasLDE personas2)
{
    TPersonasLDE res = crearTPersonasLDE();
    res->cant = personas1->cant + personas2->cant;
    if ((personas1->cant != 0) && (personas2->cant != 0))
    {
        res->prim = personas1->prim;
        res->ult = personas2->ult;
        personas1->ult->sig = personas2->prim;
        personas2->prim->ant = personas1->ult;
        personas1->prim->ant = res->ult;
        personas2->ult->sig = res->prim;
    }
    else if (personas1->cant == 0)
    {
        res->prim = personas2->prim;
        res->ult = personas2->ult;
    }
    else
    {
        res->prim = personas1->prim;
        res->ult = personas1->ult;
    }
    personas1->prim = NULL;
    personas1->ult = NULL;
    personas2->prim = NULL;
    personas2->ult = NULL;
    liberarTPersonasLDE(personas1);
    liberarTPersonasLDE(personas2);
    return res;
}

void insertarInicioDeTPersonasLDE(TPersonasLDE &personas, TPersona persona)
{
    TNodo nodo = new rep_nodo;
    nodo->persona = persona;
    if (personas->prim != NULL)
    {
        personas->prim->ant = nodo;
        personas->ult->sig = nodo;
        nodo->ant = personas->ult;
        nodo->sig = personas->prim;
        personas->prim = nodo;
    }
    else
    {
        personas->prim = nodo;
        personas->ult = nodo;
        nodo->ant = personas->ult;
        nodo->sig = personas->prim;
    }
    personas->cant++;
}

void insertarFinalDeTPersonasLDE(TPersonasLDE &personas, TPersona persona)
{
    TNodo nodo = new rep_nodo;
    nodo->persona = persona;
    if (personas->prim != NULL)
    {
        personas->prim->ant = nodo;
        personas->ult->sig = nodo;
        nodo->ant = personas->ult;
        nodo->sig = personas->prim;
        personas->ult = nodo;
    }
    else
    {
        personas->prim = nodo;
        personas->ult = nodo;
        nodo->ant = personas->ult;
        nodo->sig = personas->prim;
    }
    personas->cant++;
}

TPersona obtenerInicioDeTPersonasLDE(TPersonasLDE personas)
{
    return personas->prim->persona;
}

TPersona obtenerFinalDeTPersonasLDE(TPersonasLDE personas)
{
    return personas->ult->persona;
}

void eliminarPersonaConNombreTPersonasLDE(TPersonasLDE &personas, const char nombre[100])
{
    TNodo aux = personas->prim;
    while (!(strcmp(nombreTPersona(aux->persona), nombre) == 0))
        aux = aux->sig;
    if (aux == personas->prim)
        personas->prim = aux->sig;
    if (aux == personas->ult)
        personas->ult = aux->ant;
    TNodo aBorrar = aux;
    aux = aux->ant;
    aux->sig = aBorrar->sig;
    aux->sig->ant = aux;
    liberarTPersona(aBorrar->persona);
    delete aBorrar;
    aBorrar = NULL;
    personas->cant--;
    if (personas->cant == 0)
    {
        personas->prim = NULL;
        personas->ult = NULL;
    }
}

bool estaPersonaConNombreEnTPersonasLDE(TPersonasLDE personas, const char nombre[100])
{
    if (personas->cant != 0)
    {
        TNodo aux = personas->prim->sig;
        while ((aux != personas->prim) && !(strcmp(nombreTPersona(aux->persona), nombre) == 0))
            aux = aux->sig;
        return (strcmp(nombreTPersona(aux->persona), nombre) == 0);
    }
    else
        return false;
}

TPersona obtenerPersonaConNombreTPersonasLDE(TPersonasLDE personas, const char nombre[100])
{
    TNodo aux = personas->prim;
    while (!(strcmp(nombreTPersona(aux->persona), nombre) == 0))
        aux = aux->sig;
    return (aux->persona);
}