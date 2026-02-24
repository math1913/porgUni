/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/abb.h"

struct _rep_abb
{
    TInfo natreal;
    TAbb izq;
    TAbb der;
};

TAbb LL(TAbb abb)
{
    TAbb raiz = abb->izq;
    abb->izq = raiz->der;
    raiz->der = abb;
    return raiz;
}
TAbb RR(TAbb abb)
{
    TAbb raiz = abb->der;
    abb->der = raiz->izq;
    raiz->izq = abb;
    return raiz;
}
TAbb rotar(nat clave, char tipo[2], TAbb abb)
{
    if ((abb != NULL) && !((abb->izq == NULL) && (abb->der == NULL)) && !(clave < natInfo(menorEnAbb(abb)) || clave > natInfo(mayorEnAbb(abb))))
    {
        if (clave == natInfo(abb->natreal))
        {
            if (tipo[0] == 'R')
            {
                if ((tipo[1] == 'R') && ((abb->der != NULL)))
                    abb = RR(abb);
                else if ((tipo[1] == 'L') && (abb->der != NULL) && (abb->der->izq != NULL))
                {
                    abb->der = LL(abb->der);
                    abb = RR(abb);
                }
            }
            else if (tipo[0] == 'L')
            {
                if ((tipo[1] == 'L') && ((abb->izq != NULL)))
                    abb = LL(abb);
                else if ((tipo[1] == 'R') && ((abb->izq != NULL) && (abb->izq->der != NULL)))
                {
                    abb->izq = RR(abb->izq);
                    abb = LL(abb);
                }
            }
        }
        else if (clave > natInfo(abb->natreal))
            abb->der = rotar(clave, tipo, abb->der);
        else
            abb->izq = rotar(clave, tipo, abb->izq);
    }
    return abb;
}

TAbb crearAbb()
{
    return NULL;
}

void liberarAbb(TAbb abb)
{
    if (abb != NULL)
    {
        if ((abb->izq == NULL) && (abb->der == NULL))
        {
            liberarInfo(abb->natreal);
            delete abb;
            abb = NULL;
        }
        else
        {
            liberarAbb(abb->izq);
            liberarAbb(abb->der);
            liberarInfo(abb->natreal);
            delete abb;
            abb = NULL;
        }
    }
}

bool esVacioAbb(TAbb abb)
{
    return (abb == NULL);
}

TAbb buscarSubarbol(nat clave, TAbb abb)
{
    if ((abb != NULL) && (natInfo(abb->natreal) != clave))
    {
        if (natInfo(abb->natreal) > clave)
            abb = buscarSubarbol(clave, abb->izq);
        else
            abb = buscarSubarbol(clave, abb->der);
    }
    return abb;
}

TInfo raiz(TAbb abb)
{
    return abb->natreal;
}

TAbb izquierdo(TAbb abb)
{
    return abb->izq;
}

TAbb derecho(TAbb abb)
{
    return abb->der;
}

TInfo menorEnAbb(TAbb abb)
{
    while (abb->izq != NULL)
        abb = abb->izq;
    return abb->natreal;
}

TInfo mayorEnAbb(TAbb abb)
{
    while (abb->der != NULL)
        abb = abb->der;
    return abb->natreal;
}

TAbb consAbb(TInfo dato, TAbb izq, TAbb der)
{
    TAbb raiz = new _rep_abb;
    raiz->natreal = dato;
    raiz->izq = izq;
    raiz->der = der;
    return raiz;
}

TAbb insertarEnAbb(TInfo dato, TAbb abb)
{
    if (abb == NULL)
    {
        TAbb nodo = new _rep_abb;
        nodo->natreal = dato;
        nodo->izq = NULL;
        nodo->der = NULL;
        abb = nodo;
    }
    else if (natInfo(abb->natreal) > natInfo(dato))
        abb->izq = insertarEnAbb(dato, abb->izq);
    else
        abb->der = insertarEnAbb(dato, abb->der);
    return abb;
}

TAbb removerDeAbb(nat clave, TAbb abb)
{
    if (clave == natInfo(abb->natreal))
    {
        if ((abb->izq == NULL) || (abb->der == NULL))
        {
            if (abb->izq != NULL)
            {
                TAbb aux = abb;
                abb = abb->izq;
                liberarInfo(aux->natreal);
                delete aux;
            }
            else if (abb->der != NULL)
            {
                TAbb aux = abb;
                abb = abb->der;
                liberarInfo(aux->natreal);
                delete aux;
            }
            else
            {
                liberarInfo(abb->natreal);
                delete abb;
                abb = NULL;
            }
        }
        else
        {
            TInfo reemplazo = mayorEnAbb(abb->izq);
            liberarInfo(abb->natreal);
            abb->natreal = copiaInfo(reemplazo);
            abb->izq = removerDeAbb(natInfo(reemplazo), abb->izq);
        }
    }
    else if (clave > natInfo(abb->natreal))
        abb->der = removerDeAbb(clave, abb->der);
    else if (clave < natInfo(abb->natreal))
        abb->izq = removerDeAbb(clave, abb->izq);
    return abb;
}

TAbb copiaAbb(TAbb abb)
{

    if (abb == NULL)
        return NULL;
    else
    {
        TAbb copia = new _rep_abb;
        copia->natreal = copiaInfo(abb->natreal);
        copia->der = copiaAbb(abb->der);
        copia->izq = copiaAbb(abb->izq);
        return copia;
    }
}
