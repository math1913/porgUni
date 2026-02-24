/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/cadena.h"

struct _rep_cadena
{
    TInfo natreal;
    TCadena ant;
    TCadena sig;
};

TCadena crearCadena()
{
    return NULL;
}

void liberarCadena(TCadena cad)
{
    while (cad != NULL)
    {
        TCadena Aborrar = cad->ant;
        liberarInfo(Aborrar->natreal);
        if (cad == Aborrar)
        {
            cad = NULL;
        }
        else
        {
            Aborrar->sig->ant = Aborrar->ant;
            Aborrar->ant->sig = Aborrar->sig;
        }
        delete Aborrar;
    }
}

nat cantidadEnCadena(TCadena cad)
{
    nat cont = 0;
    if (cad != NULL)
    {
        cont = 1;
        TCadena aux = cad->ant;
        while (aux != cad)
        {
            cont++;
            aux = (aux->ant);
        }
    }
    return cont;
}

bool estaEnCadena(nat natural, TCadena cad)
{
    bool res = false;
    if (cad != NULL)
    {
        TCadena aux = cad->ant;
        if (aux == cad)
        {
            res = (natInfo(aux->natreal) == natural);
        }
        else
        {
            while ((aux != cad) && (natInfo(aux->natreal) != natural))
            {
                aux = (aux->ant);
            }
            res = (natInfo(aux->natreal) == natural);
        }
    }
    return res;
}

TCadena insertarAlInicio(nat natural, double real, TCadena cad)
{
    TCadena nuevo = new _rep_cadena;
    nuevo->natreal = crearInfo(natural, real);
    if (cad == NULL)
    {
        nuevo->sig = nuevo;
        nuevo->ant = nuevo;
    }
    else
    {
        nuevo->sig = cad;
        nuevo->ant = cad->ant;
        nuevo->sig->ant = nuevo;
        nuevo->ant->sig = nuevo;
    }
    cad = nuevo;
    return cad;
}

TInfo infoCadena(nat natural, TCadena cad)
{
    TCadena aux = cad;
    while (natInfo(aux->natreal) != natural)
    {
        aux = aux->sig;
    }
    return aux->natreal;
}

TInfo primeroEnCadena(TCadena cad)
{
    return cad->natreal;
}

TCadena cadenaSiguiente(TCadena cad)
{
    if (cad != NULL)
    {
        cad = cad->sig;
    }
    return cad;
}

TCadena removerDeCadena(nat natural, TCadena cad)
{
    TCadena aux = cad->sig;
    if (natInfo(cad->natreal) == natural)
    {
        bool a = (cad->sig == cad);
        liberarInfo(cad->natreal);
        cad->sig->ant = cad->ant;
        cad->ant->sig = cad->sig;
        delete cad;
        if (a)
            cad = NULL;
        else
            cad = aux;
    }
    else
    {
        while (natInfo(aux->natreal) != natural)
        {
            aux = aux->sig;
        }
        liberarInfo(aux->natreal);
        aux->sig->ant = aux->ant;
        aux->ant->sig = aux->sig;
        delete aux;
    }
    return cad;
}

void imprimirCadena(TCadena cad)
{
    if (cantidadEnCadena(cad) == 0)
    {
        printf("\n");
    }
    else
    {
        imprimirInfo(cad->natreal);
        TCadena aux = cad->sig;
        while (aux != cad)
        {
            imprimirInfo(aux->natreal);
            aux = aux->sig;
        }
        printf("\n");
    }
}

TCadena insertarAlFinal(nat natural, double real, TCadena cad)
{
    TCadena aux = cad;
    if (cad == NULL)
        cad = insertarAlInicio(natural, real, cad);
    else
        aux = insertarAlInicio(natural, real, aux);
    return cad;
}

TCadena removerPrimero(TCadena cad)
{
    cad = removerDeCadena(natInfo(primeroEnCadena(cad)), cad);
    return cad;
}

TCadena copiaCadena(TCadena cad)
{
    TCadena copia = crearCadena();
    if (cad != NULL)
    {
        TCadena aux = cadenaSiguiente(cad);
        TInfo elem;
        if (cad != cadenaSiguiente(cad))
        {
            while (cad != aux)
            {
                elem = copiaInfo(primeroEnCadena(aux));
                copia = insertarAlFinal(natInfo(elem), realInfo(elem), copia);
                aux = cadenaSiguiente(aux);
                liberarInfo(elem);
            }
        }
        elem = copiaInfo(primeroEnCadena(cad));
        copia = insertarAlInicio(natInfo(elem), realInfo(elem), copia);
        liberarInfo(elem);
    }
    return copia;
}
