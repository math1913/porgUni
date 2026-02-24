/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/iterador.h"

struct nodo
{
    nat natural;
    nodo *sig;
    nodo *ant;
};

struct _rep_iterador
{
    nodo *prim;
    nodo *act;
    nodo *ult;
};

TIterador crearIterador()
{
    TIterador cabezal = new _rep_iterador;
    cabezal->prim = NULL;
    cabezal->act = NULL;
    cabezal->ult = NULL;
    return cabezal;
}

void liberarIterador(TIterador iter)
{
    if (iter->prim != NULL)
    {
        while (iter->ult != iter->prim)
        {
            iter->ult = iter->ult->ant;
            delete iter->ult->sig;
            iter->ult->sig = NULL;
        }
        delete iter->prim;
        iter->prim = NULL;
        iter->ult = NULL;
    }
    delete iter;
}

bool estaDefinidaActual(TIterador iter)
{
    return (iter->act != NULL);
}

void agregarAIterador(nat elem, TIterador const iter)
{
    nodo *nuevo = new nodo;
    nuevo->natural = elem;
    nuevo->sig = NULL;
    if (iter->prim == NULL)
    {
        iter->prim = nuevo;
        nuevo->ant = NULL;
    }
    else
    {
        nuevo->ant = iter->ult;
        iter->ult->sig = nuevo;
    }
    iter->ult = nuevo;
}

void reiniciarIterador(TIterador const iter)
{
    if (iter->prim != NULL)
    {
        iter->act = iter->prim;
    }
}

void avanzarIterador(TIterador const iter)
{
    if (estaDefinidaActual(iter))
    {
        iter->act = iter->act->sig;
    }
}

nat actualEnIterador(TIterador iter)
{
    return iter->act->natural;
}
