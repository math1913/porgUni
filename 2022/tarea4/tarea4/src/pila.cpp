/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/pila.h"

struct _rep_pila
{
    _rep_pila *sig;
    _rep_pila *ant;
    TInfo natreal;
    nat pos;
};

TPila crearPila()
{
    return NULL;
}

void liberarPila(TPila p)
{
    while (p != NULL)
    {
        TPila Aborrar = p->ant;
        liberarInfo(Aborrar->natreal);
        if (p == Aborrar)
        {
            p = NULL;
        }
        else
        {
            Aborrar->sig->ant = Aborrar->ant;
            Aborrar->ant->sig = Aborrar->sig;
        }
        delete Aborrar;
    }
}

nat cantidadEnPila(TPila p)
{
    if (p != NULL)
        return p->pos;
    else
        return 0;
}

TPila apilar(TInfo info, TPila p)
{
    TPila nuevo = new _rep_pila;
    nuevo->natreal = crearInfo(natInfo(info), realInfo(info));
    if (p == NULL)
    {
        nuevo->sig = nuevo;
        nuevo->ant = nuevo;
        nuevo->pos = 1;
    }
    else
    {
        nuevo->sig = p;
        nuevo->ant = p->ant;
        nuevo->sig->ant = nuevo;
        nuevo->ant->sig = nuevo;
        nuevo->pos = p->pos + 1;
    }
    p = nuevo;
    return p;
}

TInfo cima(TPila p)
{
    return p->natreal;
}

TPila desapilar(TPila p)
{
    nat a = cantidadEnPila(p);
    TPila aux = p->sig;
    liberarInfo(p->natreal);
    p->sig->ant = p->ant;
    p->ant->sig = p->sig;
    delete p;
    if (a == 1)
        p = NULL;
    else
        p = aux;
    return p;
}
