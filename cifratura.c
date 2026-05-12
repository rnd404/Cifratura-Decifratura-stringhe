//Si desidera realizzare un programma in C che implementi una semplice cifratura/decifratura di stringhe di testo. Il
//programma accetta un argomento a riga di comando, che sarà la parola utilizzata come chiave di cifratura. Ad
//esempio, una invocazione valida del programma è la seguente:
//$ ./crypt chiave
//Il programma funziona come segue. In primo luogo, viene calcolato il numero di bit impostati a 1 nella
//rappresentazione ASCII della chiave. Tale numero viene memorizzato in una variabile a 8 bit—in caso di overflow,
//il risultato rimane comunque corretto e utilizzabile. Questa variabile rappresenta la chiave di cifratura effettiva.
//Successivamente, il programma richiede all'utente di inserire da tastiera una frase da cifrare o decifrare. A ciascun
//carattere della stringa inserita, viene applicata la chiave effettiva utilizzando l'operatore XOR, ovvero 
//input[i] XOR chiave effettiva 
//La nuova stringa ottenuta viene stampata a schermo. Al termine di queste operazioni, il programma termina

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char conta_bit_impostati(const char *chiave) {
    unsigned char count = 0;

    for (size_t i = 0; i < strlen(chiave); ++i) {
        unsigned char c = (unsigned char) chiave[i];

        while (c) {
            count += c & 1;
            c >>= 1;
        }
    }

    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <chiave>\n", argv[0]);
        return 1;
    }

    unsigned char chiave_cifratura = conta_bit_impostati(argv[1]);

    char input[256];

    printf("Inserisci una frase da cifrare/decifrare: ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Errore nella lettura dell'input\n");
        return 1;
    }

    size_t len = strlen(input);

    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
        --len;
    }

    /*
     * Applichiamo la chiave di cifratura a ciascun carattere
     * della stringa tramite operatore XOR.
     */
    for (size_t i = 0; i < len; ++i) {
        input[i] ^= chiave_cifratura;
    }

    printf("Risultato: %s\n", input);

    return 0;
}