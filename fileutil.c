#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fileutil.h"

// DIRECTIONS
// Choose whether you are doing the 2D array or
// the array of arrays.
// For the 2D array,
//    implement loadFile2D, substringSearch2D, and free2D.
// For the array of arrays, 
//    implement loadFileAA, substringSearchAA, and freeAA.


// Load the text file from the given filename.
// Return a pointer to the array of strings.
// Sets the value of size to be the number of valid
// entries in the array (not the total array length).
char ** loadFileAA(char *filename, int *size){
    FILE *in = fopen(filename, "r");
    if (!in)
    {
        perror("Can't open file");
        exit(1);
    }
	
	// TODO
	// Allocate memory for an array of strings (arr).
	char **arr = NULL;
    char line[COLS];
    int count = 0;

	// Read the file line by line.
	while (fgets(line, COLS, in) != NULL) {

   		//   Trim newline.
		line[strcspn(line, "\r\n")] = '\0';
		if (line[0] == '\0') continue;

		//   Allocate memory for the string (str).
		char *str = malloc(strlen(line) + 1);
        if (str == NULL){
            printf("Error allocating memory.\n");
            freeAA(arr, count);
            fclose(in);
            return NULL;
        }
        strcpy(str, line);

	//   Expand array if necessary (realloc).
	char **temp = realloc(arr, (count + 1) * sizeof(char *));
        if (temp == NULL)
        {
            printf("Error resizing array.\n");
            free(str);
            freeAA(arr, count);
            fclose(in);
            return NULL;
        }
        arr = temp;

	//   Copy each line into the string (use strcpy).
	//   Attach the string to the large array (assignment =).
	arr[count] = str;
        count++;
    }

    // Close the file.
	fclose(in);

	// The size should be the number of entries in the array.
	*size = count;
	
	// Return pointer to the array of strings.
	return arr;
}

char (*loadFile2D(char *filename, int *size))[COLS] {
	FILE *in = fopen(filename, "r");
	if (!in)
	{
	    perror("Can't open file");
	    exit(1);
	}
	
	// TODO
	// Allocate memory for an 2D array, using COLS as the width.
	// Read the file line by line into a buffer.
    //   Trim newline.
	//   Expand array if necessary (realloc).
	//   Copy each line from the buffer into the array (use strcpy).
    // Close the file.
	
	// The size should be the number of entries in the array.
	*size = 0;
	
	// Return pointer to the array.
	return NULL;
}

// Search the array for the target string.
// Return the found string or NULL if not found.
char * substringSearchAA(char *target, char **lines, int size) {
    for (int i = 0; i < size; i++)
    {
        if (strstr(lines[i], target) != NULL)
        {
            return lines[i]; // first match
        }
    }
    return NULL;
}

char * substringSearch2D(char *target, char (*lines)[COLS], int size)
{
    // TODO
    return NULL;
}

// Free the memory used by the array
void freeAA(char ** arr, int size) {
    if (arr == NULL) return;

    for (int i = 0; i < size; i++)
    {
        free(arr[i]);
    }
    free(arr);
}

void free2D(char (*arr)[COLS]){
}

int linearSearchExact(char **arr, int size, const char *target) {
    if (!arr || !target || size <= 0) return -1;
    for (int i = 0; i < size; ++i) {
        if (arr[i] && strcmp(arr[i], target) == 0) return i;
    }
    return -1;
}