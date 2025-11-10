#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "md5.h"

#if __has_include("fileutil.h")
#include "fileutil.h"
#endif

#define PASS_LEN 50     // Maximum length any password will be.
#define HASH_LEN 33     // Length of hash plus one for null.


int main(int argc, char *argv[])
{
    if (argc < 3) 
    {
        printf("Usage: %s hash_file dictionary_file\n", argv[0]);
        exit(1);
    }

    // TODO: Read the hashes file into an array.
    //   Use either a 2D array or an array of arrays.
    //   Use the loadFile function from fileutil.c
    //   Uncomment the appropriate statement.
    int size;
    //char (*hashes)[HASH_LEN] = loadFile(argv[1], &size);
    //char **hashes = loadFile(argv[1], &size);
    char **hashes = loadFileAA(argv[1], &size);
    if (!hashes) {
        printf("Failed to load hashes from '%s'\n", argv[1]);
        exit(2);
    }

    // CHALLENGE1: Sort the hashes using qsort.
    
    // TODO
    // Open the password file for reading.
    FILE *df = fopen(argv[2], "r");
    if (!df) {
        printf("Failed to open dictionary '%s'\n", argv[2]);
        freeAA(hashes, size);
        exit(3);
    }

    // TODO
    // For each password, hash it, then use the array search
    // function from fileutil.h to find the hash.
    // If you find it, display the password and the hash.
    // Keep track of how many hashes were found.
    // CHALLENGE1: Use binary search instead of linear search.
    char passbuf[PASS_LEN];
    int cracked = 0;

    while (fgets(passbuf, sizeof(passbuf), df) != NULL) {
        passbuf[strcspn(passbuf, "\n")] = '\0';
        if (passbuf[0] == '\0') continue;

        char *hex = md5(passbuf, (int)strlen(passbuf));
        if (!hex) continue;

        // linear search exact
        int idx = linearSearchExact(hashes, size, hex);
        if (idx >= 0) {
            // display matched hash called plaintext
            printf("%s : %s\n", hex, passbuf);
            cracked++;

            free(hashes[idx]);
            hashes[idx] = NULL;
        }

        free(hex);
    }

    // TODO
    // When done with the file:
    //   Close the file
    fclose(df);

    //   Display the number of hashes found.
    printf("Cracked %d hashes\n", cracked);

    //   Free up memory.
    freeAA(hashes, size);

    return 0;

}
