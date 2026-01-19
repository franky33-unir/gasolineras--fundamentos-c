#ifndef UNTITLED3_GASOLINERAS_H
#define UNTITLED3_GASOLINERAS_H

#define MAX_GASOLINERAS 1000




typedef struct {
    int id;
    char provincia[50];
    char localidad[50];
    char codigo_postal[50];
    char direccion[50];
    char rotulo[50];
    char margen;
    float precio_gasolina95;
    float precio_gasolina98;
    float precio_gasoleoA;
} Gasolinera;

/* Funciones públicas */
int leerOpcionMenu(void);
int cargarGasolineras(const char *nombreFichero);
void convertirComaAPunto(char *s);


extern Gasolinera gasolineras[MAX_GASOLINERAS];
extern int total_gasolineras;
extern int MAX_GASOLINERAS;


#endif
