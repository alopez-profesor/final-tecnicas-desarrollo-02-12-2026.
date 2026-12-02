#include "boveda.h"
#include <stdlib.h>

int crear_boveda(Boveda *const bov, const int id_terminal, const double saldo_inicial, const int capacidad_maxima) {
    if (bov == NULL) {
        return ERR_NULL_POINTER;
    }
    if (capacidad_maxima <= 0) {
        return ERR_INVALID_RANGE;
    }
    if (saldo_inicial < 0.0) {
        return ERR_INVALID_AMOUNT;
    }

    bov->historial_movimientos = calloc((size_t)capacidad_maxima, sizeof(double));
    if (bov->historial_movimientos == NULL) {
        return ERR_NO_MEMORY;
    }

    bov->id_terminal = id_terminal;
    bov->saldo_actual = saldo_inicial;
    bov->cantidad_movimientos = 0;
    bov->capacidad_maxima = capacidad_maxima;

    return SUCCESS;
}

int registrar_extraccion(Boveda *const bov, const double monto, double *const nuevo_saldo) {
    if (bov == NULL || nuevo_saldo == NULL || bov->historial_movimientos == NULL) {
        return ERR_NULL_POINTER;
    }
    if (monto <= 0.0) {
        return ERR_INVALID_AMOUNT;
    }
    if (bov->cantidad_movimientos >= bov->capacidad_maxima || monto > bov->saldo_actual) {
        return ERR_INVALID_RANGE;
    }

    bov->saldo_actual -= monto;
    bov->historial_movimientos[bov->cantidad_movimientos] = -monto;
    bov->cantidad_movimientos++;
    *nuevo_saldo = bov->saldo_actual;

    return SUCCESS;
}

int evaluar_riesgo_operacion(const double monto) {
    if (monto <= 0.0) {
        return -1;
    }
    if (monto >= MONTO_MINIMO_OPERABLE) {
        if (monto <= MONTO_MAXIMO_SIN_ALERTA) {
            return 1;
        }
    }
    return 0;
}

int destruir_boveda(Boveda *const bov) {
    if (bov == NULL) {
        return ERR_NULL_POINTER;
    }

    free(bov->historial_movimientos);
    bov->historial_movimientos = NULL;
    bov->id_terminal = 0;
    bov->saldo_actual = 0.0;
    bov->cantidad_movimientos = 0;
    bov->capacidad_maxima = 0;

    return SUCCESS;
}
