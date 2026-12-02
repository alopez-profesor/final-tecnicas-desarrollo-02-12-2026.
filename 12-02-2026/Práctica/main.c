#include <stdio.h>
#include "boveda.h"

void mostrar_error_operacion(const int codigo) {
	if (codigo == ERR_NULL_POINTER) {
		printf("Error: puntero nulo detectado.\n");
	} else if (codigo == ERR_INVALID_RANGE) {
		printf("Error: saldo insuficiente o historial completo.\n");
	} else if (codigo == ERR_INVALID_AMOUNT) {
		printf("Error: el monto debe ser mayor a cero.\n");
	} else if (codigo == ERR_NO_MEMORY) {
		printf("Error: sin memoria disponible.\n");
	} else {
		printf("Error inesperado");
	}
}


int main(void) {
	Boveda boveda_principal;
	Boveda *ptr_boveda = &boveda_principal;
	int opcion = 0;
	int estado = 0;
	
	if (ptr_boveda == NULL) {
		printf("Error: puntero nulo detectado.\n");
		return 1;
	}
	
	estado = crear_boveda(ptr_boveda, ID_TERMINAL_INICIAL, SALDO_INICIAL_DEFECTO, CAPACIDAD_HISTORIAL_INICIAL);
	if (estado < 0) {
		mostrar_error_operacion(estado);
		return 1;
	}
	
	printf("Boveda %d iniciada con saldo %.2f\n", ptr_boveda->id_terminal, ptr_boveda->saldo_actual);
	
	do {
		printf("\n=== BOVEDA #%d | Saldo: $%.2f | Movs: %d/%d ===\n", ptr_boveda->id_terminal, ptr_boveda->saldo_actual, ptr_boveda->cantidad_movimientos, ptr_boveda->capacidad_maxima);
		printf("1. Extraer Monto\n");
		printf("2. Evaluar Riesgo de Monto\n");
		printf("0. Salir\n");
		printf("Opcion: ");
		scanf("%d", &opcion);
		
		if (opcion == 1) {
			double monto = 0.0;
			double saldo_resultante = 0.0;
			double *ptr_saldo = &saldo_resultante;
			
			printf("Ingrese monto: ");
			scanf("%lf", &monto);
			
			if (ptr_boveda == NULL || ptr_saldo == NULL) {
				printf("Error: puntero nulo detectado.\n");
			} else {
				estado = registrar_extraccion(ptr_boveda, monto, ptr_saldo);
				if (estado == 0) {
					printf("Extraccion realizada. Saldo: %.2f\n", *ptr_saldo);
				} else {
					mostrar_error_operacion(estado);
				}
			}
		} else if (opcion == 2) {
			double monto = 0.0;
			int riesgo = 0;
			
			printf("Ingrese monto: ");
			scanf("%lf", &monto);
			
			riesgo = evaluar_riesgo_operacion(monto);
			printf("Estado riesgo: %d\n", riesgo);
			
			if (riesgo == -1) {
				printf("Monto invalido.\n");
			} else if (riesgo == 1) {
				printf("Monto aceptable, sin riesgo detectado.\n");
			} else {
				printf("ALERTA: Riesgo potencial detectado en el monto.");
			}
			
		} else if (opcion != 0) {
			printf("Opcion invalida.\n");
		}
	} while (opcion != 0);
	
	if (ptr_boveda != NULL) {
		destruir_boveda(ptr_boveda);
	}
	
	return 0;
}