#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include"gasolineras.h"





Gasolinera gasolineras[MAX_GASOLINERAS]; //esto crea un array de GASOLINERA (EL STRUCT QUE TENEMOS EN .H) = gasolineras[0],gasolineras[1] y son una GASOLINERA (STRUCT)
int total_gasolineras = 0; // para saber cuantas gasolineras hay cargadas







int main() {



    int opcion;

    printf("Trabajo realizado por : \n");
    printf("Francisco Martos Seres con DNI 39428743G\n");

    if (cargarGasolineras("C:\\Users\\lvact\\Downloads\\gasolina.csv") == -1) {
        printf("Error cargando gasolineras\n");
        return 1;
    }
    printf("TOTAL CARGADAS: %d\n", total_gasolineras);
    printf("PRIMERA: ID=%d LOCALIDAD=%s 95=%f\n",
           gasolineras[0].id,
           gasolineras[0].localidad,
           gasolineras[0].precio_gasolina95);










    do{

    printf(" Este es el MENU. Selecciona una opcion:\n");
    printf("1. Mostrar todos los registros \n");
    printf("2. Mostrar registro por ID\n");
    printf("3. Modificar registro por ID\n");
    printf("4. Calcular precio maximo (Gasolina 95)\n");
    printf("5. Calcular precio minimo (Gasolina 95)\n");
    printf("6. Mostrar registros ordenados por precio\n");
    printf("0. Salir\n");
    printf("Seleccione una opcion: ");

    opcion = leerOpcionMenu(); //Esta funcion la utilizamos para validar la entrada del user

        if (opcion == -1) {
            printf("opcion invalida. Introduce un numero entero.\n");
            continue; //esto vuelve al menu

    }

    switch (opcion) {
            case 1:
            for (int i = 0; i < total_gasolineras; i++) {
                printf("ID: %d | PROV: %s | LOC: %s | 95: %.3f\n",
                       gasolineras[i].id,
                       gasolineras[i].provincia,
                       gasolineras[i].localidad,
                       gasolineras[i].precio_gasolina95);
            }
            break;

            case 2: {
                char buffer[64];
                int idBuscado;
                int encontrado = 0;

                printf("Introduce ID: ");
                fgets(buffer, sizeof(buffer), stdin);
                idBuscado = atoi(buffer);

                for (int i = 0; i < total_gasolineras; i++) {
                    if (gasolineras[i].id == idBuscado) {
                        printf("ID: %d\n", gasolineras[i].id);
                        printf("Provincia: %s\n", gasolineras[i].provincia);
                        printf("Localidad: %s\n", gasolineras[i].localidad);
                        printf("Codigo postal: %s\n", gasolineras[i].codigo_postal);
                        printf("Direccion: %s\n", gasolineras[i].direccion);
                        printf("Margen: %c\n", gasolineras[i].margen);
                        printf("Rotulo: %s\n", gasolineras[i].rotulo);
                        printf("Precio gasolina 95 E5: %.3f\n", gasolineras[i].precio_gasolina95);
                        printf("Precio gasolina 98 E5: %.3f\n", gasolineras[i].precio_gasolina98);
                        printf("Precio gasoleo A: %.3f\n", gasolineras[i].precio_gasoleoA);

                        encontrado = 1;
                        break;
                    }
                }

                if (!encontrado) {
                    printf("No existe una gasolinera con ese ID\n");
                }
                break;
            }




            case 3: {
                int idBuscado;
                int i;
                int encontrado = 0;
                char buffer[64];

                printf("Introduce ID a modificar: ");
                fgets(buffer, sizeof(buffer), stdin);
                idBuscado = atoi(buffer);

                for (i = 0; i < total_gasolineras; i++) {
                    if (gasolineras[i].id == idBuscado) {
                        encontrado = 1;

                        printf("Gasolinera encontrada:\n");
                        printf("ID: %d | %s | %s\n",
                               gasolineras[i].id,
                               gasolineras[i].provincia,
                               gasolineras[i].localidad);

                        printf("Precio gasolina 95 actual (%.3f). Nuevo valor: ",
                               gasolineras[i].precio_gasolina95);
                        fgets(buffer, sizeof(buffer), stdin);
                        convertirComaAPunto(buffer);
                        gasolineras[i].precio_gasolina95 = atof(buffer);

                        printf("Precio gasolina 98 actual (%.3f). Nuevo valor: ",
                               gasolineras[i].precio_gasolina98);
                        fgets(buffer, sizeof(buffer), stdin);
                        convertirComaAPunto(buffer);
                        gasolineras[i].precio_gasolina98 = atof(buffer);

                        printf("Precio gasoleo A actual (%.3f). Nuevo valor: ",
                               gasolineras[i].precio_gasoleoA);
                        fgets(buffer, sizeof(buffer), stdin);
                        convertirComaAPunto(buffer);
                        gasolineras[i].precio_gasoleoA = atof(buffer);

                        printf("Registro actualizado correctamente.\n");
                        break;
                    }
                }

                if (!encontrado) {
                    printf("No existe una gasolinera con ese ID.\n");
                }

                break;
            }






            case 4: {
                float maxPrecio = -1.0;
                int indiceMax = -1;

                for (int i = 0; i < total_gasolineras; i++) {
                    if (gasolineras[i].precio_gasolina95 >=0{
                        maxPrecio = gasolineras[i].precio_gasolina95;
                        indiceMax = i;
                    }
                }

                if (indiceMax != -1) {
                    printf("Gasolinera con PRECIO MAXIMO de Gasolina 95:\n");
                    printf("ID: %d\n", gasolineras[indiceMax].id);
                    printf("Provincia: %s\n", gasolineras[indiceMax].provincia);
                    printf("Localidad: %s\n", gasolineras[indiceMax].localidad);
                    printf("Precio gasolina 95: %.3f\n", gasolineras[indiceMax].precio_gasolina95);
                } else {
                    printf("No hay datos validos.\n");
                }

                break;
            }



            case 5: {
            float minPrecio = -1.0;
            int indiceMin = -1;

            for (int i = 0; i < total_gasolineras; i++) {
                if (gasolineras[i].precio_gasolina95 >= 0) { // ignorar -1
                    if (minPrecio < 0 || gasolineras[i].precio_gasolina95 < minPrecio) {
                        minPrecio = gasolineras[i].precio_gasolina95;
                        indiceMin = i;
                    }
                }
            }

            if (indiceMin != -1) {
                printf("Gasolinera con PRECIO MINIMO de Gasolina 95:\n");
                printf("ID: %d\n", gasolineras[indiceMin].id);
                printf("Provincia: %s\n", gasolineras[indiceMin].provincia);
                printf("Localidad: %s\n", gasolineras[indiceMin].localidad);
                printf("Precio gasolina 95: %.3f\n", gasolineras[indiceMin].precio_gasolina95);
            } else {
                printf("No hay datos validos.\n");
            }

            break;
            }




            case 6: {
            Gasolinera copia[MAX_GASOLINERAS];
            int n = total_gasolineras;

            // Copiar datos
            for (int i = 0; i < n; i++) {
                copia[i] = gasolineras[i];
            }

            // Ordenación burbuja por precio gasolina 95
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {

                    // Mandar precios -1 al final
                    if (copia[j].precio_gasolina95 < 0) {
                        Gasolinera tmp = copia[j];
                        copia[j] = copia[j + 1];
                        copia[j + 1] = tmp;
                    }
                    else if (copia[j + 1].precio_gasolina95 >= 0 &&
                             copia[j].precio_gasolina95 > copia[j + 1].precio_gasolina95) {

                        Gasolinera tmp = copia[j];
                        copia[j] = copia[j + 1];
                        copia[j + 1] = tmp;
                             }
                }
            }

            // Mostrar ordenadas
            for (int i = 0; i < n; i++) {
                if (copia[i].precio_gasolina95 >= 0) {
                    printf("ID: %d | %s | %s | 95: %.3f\n",
                           copia[i].id,
                           copia[i].provincia,
                           copia[i].localidad,
                           copia[i].precio_gasolina95);
                }
            }

            break;
            }


        case 0:

            printf("Saliendo del menu...\n");
            break;

        default:
            printf("Opcion no valida\n");

        }
    } while(opcion != 0);




    return 0;
}






