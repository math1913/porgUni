/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/cola.h"

struct _rep_cola
{
    _rep_cola *sig;
    _rep_cola *ant;
    TInfo natreal;
    nat cont;
};

TCola crearCola()
{
    return NULL;
}

void liberarCola(TCola c)
{
    while (c != NULL)
    {
        TCola Aborrar = c->ant;
        liberarInfo(Aborrar->natreal);
        if (c == Aborrar)
        {
            c = NULL;
        }
        else
        {
            Aborrar->sig->ant = Aborrar->ant;
            Aborrar->ant->sig = Aborrar->sig;
        }
        delete Aborrar;
    }
}

nat cantidadEnCola(TCola c)
{
    if (c != NULL)
        return c->ant->cont;
    else
        return 0;
}

TCola encolar(TInfo info, TCola c)
{
    TCola nuevo = new _rep_cola;
    nuevo->natreal = crearInfo(natInfo(info), realInfo(info));
    if (c == NULL)
    {
        nuevo->sig = nuevo;
        nuevo->ant = nuevo;
        nuevo->cont = 1;
        c = nuevo;
    }
    else
    {
        nuevo->sig = c;
        nuevo->ant = c->ant;
        nuevo->sig->ant = nuevo;
        nuevo->ant->sig = nuevo;
        nuevo->cont = nuevo->ant->cont + 1;
    }
    return c;
}

TInfo frente(TCola c)
{
    return c->natreal;
}

TCola desencolar(TCola c)
{
    nat a = cantidadEnCola(c);
    TCola aux = c->sig;
    c->sig->ant = c->ant;
    c->ant->sig = c->sig;
    liberarInfo(c->natreal);
    delete c;
    if (a == 1)
        c = NULL;
    else
    {
        c = aux;
        c->ant->cont--;
    }
    return c;
}
