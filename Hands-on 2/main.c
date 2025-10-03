#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Valida que un valor sea alfanumérico y comience con letra
int esValidoValor(const char *valor) {
    if (!isalpha(valor[0])) return 0; // primer carácter debe ser letra
    for (int i = 0; valor[i] != '\0'; i++) {
        if (!isalnum(valor[i])) return 0; // resto alfanumérico
    }
    return 1;
}

// Valida la estructura del JSON {"employees":[{"firstName":"...","lastName":"..."}, ...]}
int validarJSON(const char *json) {
    if (strncmp(json, "{\"employees\":", 13) != 0) return 0; // debe iniciar correctamente
    json += 13;

    if (*json != '[') return 0; // debe comenzar arreglo
    json++;

    while (*json != ']') {
        if (*json != '{') return 0;
        json++;

        if (strncmp(json, "\"firstName\":\"", 13) != 0) return 0;
        json += 13;

        char valor1[100]; int i=0;
        while (*json != '"') valor1[i++] = *json++;
        valor1[i] = '\0';
        if (!esValidoValor(valor1)) return 0;
        json++;

        if (*json != ',') return 0;
        json++;

        if (strncmp(json, "\"lastName\":\"", 12) != 0) return 0;
        json += 12;

        char valor2[100]; i=0;
        while (*json != '"') valor2[i++] = *json++;
        valor2[i] = '\0';
        if (!esValidoValor(valor2)) return 0;
        json++;

        if (*json != '}') return 0;
        json++;

        if (*json == ',') json++; // siguiente objeto
    }

    if (*json != ']') return 0;
    json++;

    if (*json != '}') return 0;
    json++;

    if (*json != '\0') return 0; // no debe haber más caracteres

    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s '<json>'\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Validación principal
    if (validarJSON(argv[1])) {
        printf("JSON válido\n");
    } else {
        printf("JSON inválido\n");
    }

    return EXIT_SUCCESS;
}
