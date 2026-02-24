#include "../include/agendaLS.h"

struct rep_agendaLS
{
    TEvento evento;
    TAgendaLS sig;
};

TAgendaLS crearAgendaLS()
{
    return NULL;
}

void agregarEnAgendaLS(TAgendaLS &agenda, TEvento evento)
{
    TAgendaLS nuevo = new rep_agendaLS;
    nuevo->evento = evento;
    nuevo->sig = NULL;
    if (agenda != NULL)
    {
        if (compararTFechas(fechaTEvento(evento), fechaTEvento(agenda->evento)) == 1)
        {
            TAgendaLS aux = agenda;
            while ((aux->sig != NULL) && (compararTFechas(fechaTEvento(evento), fechaTEvento(aux->sig->evento)) == 1))
                aux = aux->sig;
            TAgendaLS siguiente = aux->sig;
            aux->sig = nuevo;
            nuevo->sig = siguiente;
        }
        else
        {
            nuevo->sig = agenda;
            agenda = nuevo;
        }
    }
    else
        agenda = nuevo;
}

void imprimirAgendaLS(TAgendaLS agenda)
{
    TAgendaLS aux = agenda;
    while (aux != NULL)
    {
        imprimirTEvento(aux->evento);
        aux = aux->sig;
    }
}

void liberarAgendaLS(TAgendaLS &agenda)
{
    while (agenda != NULL)
    {
        TAgendaLS ABorrar = agenda;
        agenda = agenda->sig;
        ABorrar->sig = NULL;
        liberarTEvento(ABorrar->evento);
        delete ABorrar;
        ABorrar = NULL;
    }
}

bool esVaciaAgendaLS(TAgendaLS agenda)
{
    return (agenda == NULL);
}

TAgendaLS copiarAgendaLS(TAgendaLS agenda)
{
    TAgendaLS copia = crearAgendaLS();
    TAgendaLS aux = agenda;
    while (aux != NULL)
    {
        agregarEnAgendaLS(copia, copiarTEvento(aux->evento));
        aux = aux->sig;
    }
    return copia;
}

bool estaEnAgendaLS(TAgendaLS agenda, int id)
{
    TAgendaLS aux = agenda;
    while ((aux != NULL) && (idTEvento(aux->evento) != id))
        aux = aux->sig;
    return (aux != NULL);
}

TEvento obtenerDeAgendaLS(TAgendaLS agenda, int id)
{
    TAgendaLS aux = agenda;
    while (idTEvento(aux->evento) != id)
        aux = aux->sig;
    return aux->evento;
}

void posponerEnAgendaLS(TAgendaLS &agenda, int id, nat n)
{
    TAgendaLS aux = agenda;
    if (idTEvento(agenda->evento) != id)
    {
        while (idTEvento(aux->sig->evento) != id)
            aux = aux->sig;
        TAgendaLS APos = aux->sig;
        TFecha fechaEvento = fechaTEvento(APos->evento);
        aumentarTFecha(fechaEvento, n);
        if ((aux->sig->sig != NULL) && (compararTFechas(fechaTEvento(APos->evento), fechaTEvento(aux->sig->sig->evento)) == 1))
        {
            aux->sig = aux->sig->sig;
            aux = aux->sig;
        }
        while ((aux->sig != NULL) && (compararTFechas(fechaTEvento(APos->evento), fechaTEvento(aux->sig->evento)) == 1))
            aux = aux->sig;
        if (APos != aux->sig)
        {
            APos->sig = aux->sig;
            aux->sig = APos;
        }
    }
    else
    {
        TAgendaLS APos = agenda;
        agenda = agenda->sig;
        TFecha fechaEvento = fechaTEvento(APos->evento);
        aumentarTFecha(fechaEvento, n);
        while ((aux->sig != NULL) && (compararTFechas(fechaTEvento(APos->evento), fechaTEvento(aux->sig->evento)) == 1))
            aux = aux->sig;
        APos->sig = aux->sig;
        aux->sig = APos;
    }
}

void imprimirEventosFechaLS(TAgendaLS agenda, TFecha fecha)
{
    TAgendaLS aux = agenda;
    while ((aux != NULL) && (compararTFechas(fecha, fechaTEvento(aux->evento)) != 0))
        aux = aux->sig;
    while ((aux != NULL) && (compararTFechas(fecha, fechaTEvento(aux->evento)) == 0))
    {
        imprimirTEvento(aux->evento);
        aux = aux->sig;
    }
}

bool hayEventosFechaLS(TAgendaLS agenda, TFecha fecha)
{
    TAgendaLS aux = agenda;
    while ((aux != NULL) && (compararTFechas(fecha, fechaTEvento(aux->evento)) != 0))
        aux = aux->sig;
    return (aux != NULL);
}

void removerDeAgendaLS(TAgendaLS &agenda, int id)
{
    if (agenda->sig == NULL)
        liberarAgendaLS(agenda);
    else
    {
        TAgendaLS aux = agenda;
        if (idTEvento(aux->evento) == id)
        {
            agenda = agenda->sig;
            liberarTEvento(aux->evento);
            delete aux;
            aux = NULL;
        }
        else
        {
            while (idTEvento(aux->sig->evento) != id)
                aux = aux->sig;
            TAgendaLS aBorrar = aux->sig;
            aux->sig = aBorrar->sig;
            liberarTEvento(aBorrar->evento);
            delete aBorrar;
            aBorrar = NULL;
        }
    }
}

TEvento primerEventoAgendaLS(TAgendaLS agenda)
{
    return (agenda->evento);
}
