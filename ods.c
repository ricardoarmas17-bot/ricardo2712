#include <stdio.h>
#include "triaje1.h"

int main() {
    int casos[PRIORIDADES][HORAS_MAX] = {0};
    int totales[PRIORIDADES] = {0};
    int tiempos[PRIORIDADES] = {5, 15, 60, 120};
    int horas = 0, opcion, totalGeneral, carga;

    do {
        printf("\n===== MENU TRIAJE COMUNITARIO =====\n");
        printf("1) Capturar casos\n");
        printf("2) Reporte porcentajes\n");
        printf("3) Carga y alertas\n");
        printf("4) Tabla de casos\n");
        printf("5) Salir\n");
        opcion = leer_entero_rango("Seleccione una opcion (1-5): ", 1, 5);

        switch (opcion) {
            case 1:
                printf("Ingrese numero de horas (4 a 12): ");
                scanf("%d",&horas);
                capturarCasos(casos, horas);
                break;

            case 2:
                calcularTotales(casos, totales, horas);
                totalGeneral = calcularTotalGeneral(totales);
                mostrarPorcentajes(totales, totalGeneral);
                break;

            case 3:
                calcularTotales(casos, totales, horas);
                totalGeneral = calcularTotalGeneral(totales);
                carga = calcularCarga(casos, tiempos, horas);
                printf("Carga total estimada: %d minutos.\n", carga);
                mostrarAlertas(casos, totalGeneral, horas);
                break;

            case 4:
                mostrarReporte(casos, horas);
                break;

            case 5:
                printf("Saliendo del programa...\n");
                break;

            default:
                printf("Opcion no valida.\n");
            break;
        }

    } while (opcion != 5);

    return 0;
}
