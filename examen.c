#include <stdio.h>

#define MAX_CANCIONES 10
#define MAX_OYENTES 100

int canciones[MAX_CANCIONES] = {0};
int oyentes[MAX_OYENTES][3];
int ganadoras[2][2] = {-1,0,-1,0};
int ultimoOyente = 0;

void VotarCanciones() {
    int voto1, voto2, voto3 = -1;

    do {
        if (ultimoOyente >= MAX_OYENTES) {
            printf("Ya se cerró el concurso\n");
        }
        else {
            printf("Oyente %d dame tus votos: ", ultimoOyente);
            scanf("%d %d %d", &voto1 , &voto2, &voto3);
            if (voto1 != -1) {
                oyentes[ultimoOyente][0] = voto1;
                oyentes[ultimoOyente][1] = voto2;
                oyentes[ultimoOyente][2] = voto3;
                canciones[voto1] = canciones[voto1] + 3;
                canciones[voto2] = canciones[voto2] + 2;
                canciones[voto3] = canciones[voto3] + 1;
                ultimoOyente++;
            }
        }
    } while(voto1 != -1 && ultimoOyente < MAX_OYENTES);
}

int CancionesGanadoras() {
    for (int i = 0; i < MAX_CANCIONES; i++) {
        int puntos = canciones[i];
        if (puntos > ganadoras[0][1]) {
            ganadoras[1][0] = ganadoras[0][0];
            ganadoras[1][1] = ganadoras[0][1];

            ganadoras[0][0] = i;
            ganadoras[0][1] = puntos;
        }
        else if (puntos > ganadoras[1][1]) {
            ganadoras[1][0] = i;
            ganadoras[1][1] = puntos;
        }
    }
    printf("La cancion con mas votos es la numero : %d con %d votos\n\n", ganadoras[0][0], ganadoras[0][1]);
    printf("El segundo lugar es para la cancion: %d con %d votos\n\n", ganadoras[1][0], ganadoras[1][1]);
    return 0;
}

int OyentesGanadores() {
    int primero = ganadoras[0][0];
    int segundo = ganadoras[1][0];
    int oyenteGanador = -1;
    int puntosGanador = 0;

    for (int i = 0; i < MAX_OYENTES; i++) {
        int puntos = 0;
        for (int j = 0; j < 3; j++) {
            if (oyentes[i][j] == primero) {
                puntos = puntos + 30;
                }
            else if (oyentes[i][j] == segundo) {
                puntos = puntos + 20;
            }
        }
        if (puntos == 50) {
            puntos = puntos + 10;
        }

        if (puntos > puntosGanador) {
            oyenteGanador = i;
            puntosGanador = puntos;
        }
    }

    printf("El concursante ganador es: %d con %d puntos\n\n", oyenteGanador, puntosGanador);
    return 0;
}

int MostarMenu() {
    printf("1) Votar canciones\n");
    printf("2) Canciones ganadoras\n");
    printf("3) Oyentes ganadores\n");
    printf("4) Salir\n");
    printf("Indicar opcion: ");
    int opcion;
    scanf("%d", &opcion);
    return opcion;
}

int main(void) {
    int opcion;
    do {
        opcion = MostarMenu();
        if (opcion == 1) {
            VotarCanciones();
        }
        else if (opcion == 2) {
            CancionesGanadoras();
        }
        else if (opcion == 3) {
            OyentesGanadores();
        }
    } while (opcion != 4);
    return 0;
}