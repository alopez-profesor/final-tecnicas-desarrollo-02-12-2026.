#include "boveda.h"
#include <stdio.h>

#define ID_TERMINAL_INICIAL 101
#define SALDO_INICIAL 10000.0
#define CAPACIDAD_HISTORIAL 4

static void limpiar_entrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void mostrar_error(int codigo) {
    switch (codigo) {
        case ERR_NULL_POINTER:
            printf("Error: puntero nulo o boveda no inicializada.\n");
            break;
        case ERR_INVALID_RANGE:
            printf("Error: saldo insuficiente o historial lleno.\n");
            break;
        case ERR_NO_MEMORY:
            printf("Error: no se pudo reservar memoria.\n");
            break;
        case ERR_INVALID_AMOUNT:
            printf("Error: el monto debe ser mayor a 0.\n");
            break;
        default:
            printf("Error desconocido (%d).\n", codigo);
            break;
    }
}

int main(void) {
    Boveda b1;
    int opcion = 0;
    double monto = 0.0;
    double nuevo_saldo = 0.0;
    int res;

    res = crear_boveda(&b1, ID_TERMINAL_INICIAL, SALDO_INICIAL, CAPACIDAD_HISTORIAL);
    if (res != SUCCESS) {
        mostrar_error(res);
        return 1;
    }

    printf("Boveda %d iniciada con saldo %.2f\n", b1.id_terminal, b1.saldo_actual);

    do {
        printf("\n=== BOVEDA #%d | Saldo: $%.2f | Movs: %d/%d ===\n",
               b1.id_terminal, b1.saldo_actual, b1.cantidad_movimientos, b1.capacidad_maxima);
        printf("1. Extraer Monto\n");
        printf("2. Evaluar Riesgo de Monto\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1) {
            limpiar_entrada();
            opcion = -1;
            printf("Opcion invalida.\n");
            continue;
        }

        if (opcion == 1) {
            printf("Ingrese monto: ");
            if (scanf("%lf", &monto) != 1) {
                limpiar_entrada();
                printf("Monto invalido.\n");
                continue;
            }
            res = registrar_extraccion(&b1, monto, &nuevo_saldo);
            if (res == SUCCESS) {
                printf("Extraccion OK. Nuevo saldo: %.2f\n", nuevo_saldo);
            } else {
                mostrar_error(res);
            }
        } else if (opcion == 2) {
            printf("Ingrese monto: ");
            if (scanf("%lf", &monto) != 1) {
                limpiar_entrada();
                printf("Monto invalido.\n");
                continue;
            }
            res = evaluar_riesgo_operacion(monto);
            if (res == 1) {
                printf("Operacion normal (1).\n");
            } else if (res == 0) {
                printf("Alerta de auditoria (0): operacion hormiga o monto inusual.\n");
            } else {
                printf("Dato invalido (-1): el monto debe ser mayor a 0.\n");
            }
        } else if (opcion != 0) {
            printf("Opcion invalida.\n");
        }
    } while (opcion != 0);

    res = destruir_boveda(&b1);
    if (res != SUCCESS) {
        mostrar_error(res);
        return 1;
    }

    printf("Boveda cerrada correctamente.\n");
    return 0;
}
