#include "../include/evento.h"

struct rep_evento
{
    int id;
    char descripcion[MAX_DESCRIPCION];
    TFecha fecha;
};

TEvento crearTEvento(int id, const char descripcion[100], TFecha fecha)
{
    TEvento evento = new rep_evento;
    evento->id = id;
    strcpy(evento->descripcion, descripcion);
    evento->fecha = fecha;
    return evento;
}

int idTEvento(TEvento evento)
{
    return evento->id;
}

TFecha fechaTEvento(TEvento evento)
{
    return evento->fecha;
}

void imprimirTEvento(TEvento evento)
{
    printf("Evento %d: %s\nFecha: ", evento->id, evento->descripcion);
    imprimirTFecha(evento->fecha);
}

void liberarTEvento(TEvento &evento)
{
    liberarTFecha(evento->fecha);
    delete evento;
    evento = nullptr;
}

void posponerTEvento(TEvento &evento, int dias)
{
    aumentarTFecha(evento->fecha, dias);
}