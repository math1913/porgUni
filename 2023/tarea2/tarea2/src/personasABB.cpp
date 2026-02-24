#include "../include/personasABB.h"

struct rep_personasAbb
{
    TPersona persona;
    TPersonasABB izq;
    TPersonasABB der;
};

TPersonasABB crearTPersonasABB()
{
    return NULL;
}

bool esVacioTPersonasABB(TPersonasABB personasABB)
{
    return (personasABB == NULL);
}

void insertarTPersonasABB(TPersonasABB &personasABB, TPersona p)
{
    if (personasABB == NULL)
    {
        TPersonasABB nuevo = new rep_personasAbb;
        nuevo->persona = p;
        nuevo->der = NULL;
        nuevo->izq = NULL;
        personasABB = nuevo;
    }
    else if (idTPersona(p) > idTPersona(personasABB->persona))
        insertarTPersonasABB(personasABB->der, p);
    else
        insertarTPersonasABB(personasABB->izq, p);
}

bool esHoja(TPersonasABB personasABB)
{
    return ((personasABB->der == NULL) && (personasABB->izq == NULL));
}
void liberarTPersonasABB(TPersonasABB &personasABB)
{
    if (personasABB != NULL)
    {
        if (esHoja(personasABB))
        {
            liberarTPersona(personasABB->persona);
            delete personasABB;
            personasABB = NULL;
        }
        else
        {
            liberarTPersonasABB(personasABB->izq);
            liberarTPersonasABB(personasABB->der);
            liberarTPersona(personasABB->persona);
            delete personasABB;
            personasABB = NULL;
        }
    }
}

void imprimirTPersonasABB(TPersonasABB personasABB)
{
    if (personasABB != NULL)
    {
        if (esHoja(personasABB))
            imprimirTPersona(personasABB->persona);
        else
        {
            imprimirTPersonasABB(personasABB->izq);
            imprimirTPersona(personasABB->persona);
            imprimirTPersonasABB(personasABB->der);
        }
    }
}

nat cantidadTPersonasABB(TPersonasABB personasABB)
{
    nat cant = 0;
    if (personasABB != NULL)
    {
        if (esHoja(personasABB))
            cant = 1;
        else
            cant = (cantidadTPersonasABB(personasABB->izq) + cantidadTPersonasABB(personasABB->der) + 1);
    }
    return cant;
}

TPersona maxIdPersona(TPersonasABB personasABB)
{
    while (personasABB->der != NULL)
        personasABB = personasABB->der;
    return personasABB->persona;
}

void removerTPersonasABB(TPersonasABB &personasABB, nat id)
{
    if (idTPersona(personasABB->persona) == id)
    {
        if (esHoja(personasABB))
        {
            liberarTPersona(personasABB->persona);
            delete personasABB;
            personasABB = NULL;
        }
        else if ((personasABB->der == NULL) || (personasABB->izq == NULL))
        {
            TPersonasABB aBorrar = personasABB;
            if (personasABB->der == NULL)
                personasABB = personasABB->izq;
            else if (personasABB->izq == NULL)
                personasABB = personasABB->der;
            liberarTPersona(aBorrar->persona);
            delete aBorrar;
        }
        else
        {
            TPersona reemplazo = maxIdPersona(personasABB->izq);
            liberarTPersona(personasABB->persona);
            personasABB->persona = copiarTPersona(reemplazo);
            removerTPersonasABB(personasABB->izq, idTPersona(reemplazo));
        }
    }
    else
    {
        if (id > idTPersona(personasABB->persona))
            removerTPersonasABB(personasABB->der, id);
        else
            removerTPersonasABB(personasABB->izq, id);
    }
}

bool estaTPersonasABB(TPersonasABB personasABB, nat id)
{
    if (personasABB != NULL)
    {
        if (id == idTPersona(personasABB->persona))
            return true;
        else
        {
            if (id > idTPersona(personasABB->persona))
                if (personasABB->der != NULL)
                    return estaTPersonasABB(personasABB->der, id);
                else
                    return false;
            else
            {
                if (personasABB->izq != NULL)
                    return estaTPersonasABB(personasABB->izq, id);
                else
                    return false;
            }
        }
    }
    else
        return false;
}

TPersona obtenerDeTPersonasABB(TPersonasABB personasABB, nat id)
{
    if (id == idTPersona(personasABB->persona))
        return personasABB->persona;
    else
    {
        if (id > idTPersona(personasABB->persona))
            return obtenerDeTPersonasABB(personasABB->der, id);
        else
            return obtenerDeTPersonasABB(personasABB->izq, id);
    }
}

nat max(nat x, nat y)
{
    if (x > y)
        return x;
    else
        return y;
}
nat alturaTPersonasABB(TPersonasABB personasABB)
{
    if (personasABB == NULL)
        return 0;
    else
        return 1 + max(alturaTPersonasABB(personasABB->der), alturaTPersonasABB(personasABB->izq));
}

bool esPerfectoTPersonasABB(TPersonasABB personasABB)
{
    if (personasABB != NULL)
    {
        if (esHoja(personasABB))
            return true;
        else
        {
            if ((personasABB->der != NULL) && (personasABB->izq != NULL))
                return ((esPerfectoTPersonasABB(personasABB->der) && (esPerfectoTPersonasABB(personasABB->izq)) && alturaTPersonasABB(personasABB->der) == alturaTPersonasABB(personasABB->izq)));
            else
                return false;
        }
    }
    else
        return true;
}

TPersonasABB mayoresTPersonasABB(TPersonasABB personasABB, nat edad)
{
    TPersonasABB abb = crearTPersonasABB();
    if (personasABB != NULL)
    {
        TPersonasABB izq = mayoresTPersonasABB(personasABB->izq, edad);
        TPersonasABB der = mayoresTPersonasABB(personasABB->der, edad);
        if (edadTPersona(personasABB->persona) > edad)
        {
            insertarTPersonasABB(abb, copiarTPersona(personasABB->persona));
            abb->der = der;
            abb->izq = izq;
        }
        else
        {
            if (izq != NULL)
            {
                TPersona copia = copiarTPersona(maxIdPersona(izq));
                removerTPersonasABB(izq, idTPersona(copia));
                insertarTPersonasABB(abb, copia);
                abb->der = der;
                abb->izq = izq;
            }
            else if (der != NULL)
                abb = der;
        }
    }
    return abb;
}

TPersonasLDE aTPersonasLDE(TPersonasABB personasABB)
{
    TPersonasLDE lista = crearTPersonasLDE();
    if (personasABB != NULL)
    {
        TPersonasLDE izq = aTPersonasLDE(personasABB->izq);
        insertarTPersonasLDE(lista, copiarTPersona(personasABB->persona), 1);
        TPersonasLDE der = aTPersonasLDE(personasABB->der);
        lista = concatenarTPersonasLDE(izq, lista);
        lista = concatenarTPersonasLDE(lista, der);
    }
    return lista;
}
