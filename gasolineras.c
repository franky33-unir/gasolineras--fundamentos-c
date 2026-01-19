// Aqui manejaremos la logica y las funciones

#include "gasolineras.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>




int leerOpcionMenu() {

    char buffer[32];

    int opcion;
    int i;

    fgets(buffer,32,stdin);
    printf("Has escito: %s", buffer);

    //usamos sscanf porque leemos directamente desde un texto que ya controlamos y no desde el teclado
    //sscanf devuelve cuantas cosas ha leido, no un nuemero

    if (sscanf(buffer, "%d", &opcion) != 1) {
        return -1; //no es un entero
    }

    //En este punto ya sabemos que hemos leido un numero , pero puede ser decimal

    for (i=0; buffer[i] != '\0'; i++) {
        if (buffer[i] == '\n') { //si este caracter es enter, ignoralo y sigue
            continue;
        }
        if (buffer[i]<'0' || buffer[i] >'9') { // validamos cada posicion de buffer[i] a ver si es un numero entre el 0 y 9. Si hubiera un
            //punto o simbolo especial entonces devuelve -1 y salta al default
            return -1;
        }

    }

    return opcion;


}

int cargarGasolineras(const char *nombreFichero) {

    FILE *f;
    char linea[1024];
    char *token;
    int campo;

    f = fopen(nombreFichero, "r");
    if (f == NULL) {
        fprintf(stderr, "Error: no se pudo abrir %s\n", nombreFichero);
        return -1;
    }

    // Saltar cabecera
    fgets(linea, sizeof(linea), f);

    // Leer registros
    while (fgets(linea, sizeof(linea), f) != NULL) {

        Gasolinera g;
        memset(&g, 0, sizeof(Gasolinera));

        campo = 0;
        token = strtok(linea, ";");

        while (token != NULL) {
            switch (campo) {
                case 0: g.id = atoi(token); break;
                case 1: strncpy(g.provincia, token, sizeof(g.provincia)-1); break;
                case 2: strncpy(g.localidad, token, sizeof(g.localidad)-1); break;
                case 3: strncpy(g.codigo_postal, token, sizeof(g.codigo_postal)-1); break;
                case 4: strncpy(g.direccion, token, sizeof(g.direccion)-1); break;
                case 5: g.margen = token[0]; break;
                case 6: strncpy(g.rotulo, token, sizeof(g.rotulo)-1); break;
                case 7: convertirComaAPunto(token); g.precio_gasolina95 = atof(token); break;
                case 8: convertirComaAPunto(token); g.precio_gasolina98 = atof(token); break;
                case 9: convertirComaAPunto(token); g.precio_gasoleoA = atof(token); break;
            }

            campo++;
            token = strtok(NULL, ";");
        }

        // Añadimos este control de flujo para evitar desbordamiento de memoria

        if (total_gasolineras >= MAX_GASOLINERAS) {
            break; // salir del while de líneas
        }

        gasolineras[total_gasolineras] = g;
        total_gasolineras++;
    }

    fclose(f);
    return 0;
}


void convertirComaAPunto(char *s) {
    int i;
    for (i=0; s[i] != '\0'; i++) {
        if (s[i] == ',') {
            s[i] = '.';
        }
    }
}
