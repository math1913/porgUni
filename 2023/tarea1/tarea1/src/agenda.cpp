#include "../include/agenda.h"

struct rep_agenda
{
    /************ Parte 5.1 ************/
    /*Escriba el código a continuación */
    TEvento arreglo[MAX_EVENTOS];
    int tope;
    /****** Fin de parte Parte 5.1 *****/
};

TAgenda crearTAgenda()
{
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    TAgenda nuevaAgenda = new rep_agenda;
    nuevaAgenda->tope = 0;
    /****** Fin de parte Parte 5.2 *****/
    return nuevaAgenda;
}

void agregarEnAgenda(TAgenda &agenda, TEvento evento)
{
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    if (agenda->tope != MAX_EVENTOS)
    {
        int i = 0;
        while ((i != agenda->tope) && (compararTFechas(fechaTEvento(evento), fechaTEvento(agenda->arreglo[i])) == 1))
            i++;
        int j = (agenda->tope - 1);
        while (j >= i)
        {
            agenda->arreglo[j + 1] = agenda->arreglo[j];
            j--;
        }
        agenda->arreglo[i] = evento;
        agenda->tope++;
    }
    /****** Fin de parte Parte 5.2 *****/
}

void liberarTAgenda(TAgenda &agenda)
{
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while (i < agenda->tope)
    {
        liberarTEvento(agenda->arreglo[i]);
        i++;
    }
    delete agenda;
    agenda = NULL;
    /****** Fin de parte Parte 5.2 *****/
}

void imprimirTAgenda(TAgenda agenda)
{
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    if (agenda != NULL)
    {
        int i = 0;
        while (i < agenda->tope)
        {
            imprimirTEvento(agenda->arreglo[i]);
            i++;
        }
    }
    /****** Fin de parte Parte 5.2 *****/
}

bool estaEnAgenda(TAgenda agenda, int id)
{
    /************ Parte 5.4 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while ((i < agenda->tope) && (idTEvento(agenda->arreglo[i]) != id))
        i++;
    return (i < agenda->tope);
    /****** Fin de parte Parte 5.4 *****/
}

TEvento obtenerDeAgenda(TAgenda agenda, int id)
{
    /************ Parte 5.5 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while (idTEvento(agenda->arreglo[i]) != id)
        i++;
    /****** Fin de parte Parte 5.5 *****/
    return agenda->arreglo[i];
}

void posponerEnAgenda(TAgenda &agenda, int id, nat n)
{
    /************ Parte 5.5 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while (idTEvento(agenda->arreglo[i]) != id)
        i++;
    TFecha fecha = fechaTEvento(agenda->arreglo[i]);
    aumentarTFecha(fecha, n);
    TEvento aux = agenda->arreglo[i];
    while ((i < agenda->tope - 1) && (compararTFechas(fechaTEvento(aux), fechaTEvento(agenda->arreglo[i + 1])) == 1))
    {
        agenda->arreglo[i] = agenda->arreglo[i + 1];
        i++;
    }
    agenda->arreglo[i] = aux;
    /****** Fin de parte Parte 5.5 *****/
}

void imprimirEventosFecha(TAgenda agenda, TFecha fecha)
{
    /************ Parte 5.7 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while ((i < agenda->tope) && (compararTFechas(fecha, fechaTEvento(agenda->arreglo[i])) == 1))
        i++;
    if ((i < agenda->tope) && (compararTFechas(fecha, fechaTEvento(agenda->arreglo[i])) == 0))
    {
        do
        {
            imprimirTEvento(agenda->arreglo[i]);
            i++;
        } while ((i < agenda->tope) && (compararTFechas(fecha, fechaTEvento(agenda->arreglo[i])) == 0));
    }
    /****** Fin de parte Parte 5.7 *****/
}

bool hayEventosFecha(TAgenda agenda, TFecha fecha)
{
    /************ Parte 5.7 ************/
    /*Escriba el código a continuación */
    /*La función debe ejecutar una versión */
    /*Iterativa del algoritmo de búsqueda  */
    /*binaria.                              */
    int izq = 0;
    int der = agenda->tope - 1;
    int mid = (der+izq)/2;
    while ((compararTFechas(fecha, fechaTEvento(agenda->arreglo[mid])) != 0) && (izq < der))
    {
        if (compararTFechas(fecha, fechaTEvento(agenda->arreglo[mid])) == 1)
            izq = mid + 1;
        else
            der = mid - 1;
        mid = (der+izq)/2;
    /****** Fin de parte Parte 5.7 *****/
    }
    return (izq < der);
}

void removerDeAgenda(TAgenda &agenda, int id)
{
    /************ Parte 5.8 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while (idTEvento(agenda->arreglo[i]) != id)
        i++;
    TEvento aBorrar = agenda->arreglo[i];
    while (i < agenda->tope - 1)
    {
        agenda->arreglo[i] = agenda->arreglo[i + 1];
        i++;
    }
    agenda->tope--;
    liberarTEvento(aBorrar);
    /****** Fin de parte Parte 5.8 *****/
}
