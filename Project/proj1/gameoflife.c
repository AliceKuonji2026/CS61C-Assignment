/************************************************************************
**
** NAME:        gameoflife.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Justin Yokota - Starter Code
**				YOUR NAME HERE
**
**
** DATE:        2020-08-23
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "imageloader.h"

//Determines what color the cell at the given row/col should be. This function allocates space for a new Color.
//Note that you will need to read the eight neighbors of the cell in question. The grid "wraps", so we treat the top row as adjacent to the bottom row
//and the left column as adjacent to the right column.
Color *evaluateOneCell(Image *image, int row, int col, uint32_t rule) {
    //YOUR CODE HERE
    int height = image->rows;
    int width = image->cols;

    uint32_t nb[8];
    int k = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) { continue; }
            int r = (row + dr + height) % height;
            int c = (col + dc + width) % width;
            Color *p = &(image->image[r][c]);
            nb[k++] = ((uint32_t) p->R << 16) | ((uint32_t) p->G << 8) | p->B;
        }
    }
    uint32_t old = (image->image[row][col].R << 16)
                   | (image->image[row][col].G << 8)
                   | image->image[row][col].B;
    uint32_t result = 0;
    for (uint32_t bit = 0; bit < 24; bit++) {
        int state = (old >> bit) & 1;
        int n = 0;
        for (k = 0; k < 8; k++) {
            n += (nb[k] >> bit) & 1;
        }
        uint32_t next = (rule >> (state * 9 + n)) & 1;
        result |= next << bit;
    }
    Color *c = malloc(sizeof(Color));
    c->R = result >> 16;
    c->G = (result >> 8) & 0xFF;
    c->B = result & 0xFF;
    return c;
}

//The main body of Life; given an image and a rule, computes one iteration of the Game of Life.
//You should be able to copy most of this from steganography.c
Image *life(Image *image, uint32_t rule) {
    //YOUR CODE HERE
    Image *newImage = malloc(sizeof(Image));
    int height = image->rows, width = image->cols;
    newImage->rows = height;
    newImage->cols = width;
    newImage->image = malloc(height * sizeof(Color *));
    for (int i = 0; i < height; i++) {
        newImage->image[i] = malloc(sizeof(Color) * width);
        for (int j = 0; j < width; j++) {
            Color *c = evaluateOneCell(image, i, j, rule);
            newImage->image[i][j] = *c;
            free(c);
        }
    }
    return newImage;
}

/*
Loads a .ppm from a file, computes the next iteration of the game of life, then prints to stdout the new image.

argc stores the number of arguments.
argv stores a list of arguments. Here is the expected input:
argv[0] will store the name of the program (this happens automatically).
argv[1] should contain a filename, containing a .ppm.
argv[2] should contain a hexadecimal number (such as 0x1808). Note that this will be a string.
You may find the function strtol useful for this conversion.
If the input is not correct, a malloc fails, or any other error occurs, you should exit with code -1.
Otherwise, you should return from main with code 0.
Make sure to free all memory before returning!

You may find it useful to copy the code from steganography.c, to start.
*/
int main(int argc, char **argv) {
    //YOUR CODE HERE
    if (argc != 3) {
        printf(" usage: ./gameOfLife filename rule\n"
            "filename is an ASCII PPM file (type P3) with maximum value 255.\n"
            "rule is a hex number beginning with 0x; Life is 0x1808.\n");
        return -1;
    }
    uint32_t rule = strtoul(argv[2], NULL, 16);
    Image *image = readData(argv[1]);
    Image *res = life(image, rule);
    writeData(res);
    freeImage(image);
    freeImage(res);
}
