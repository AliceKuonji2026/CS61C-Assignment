/************************************************************************
**
** NAME:        imageloader.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Dan Garcia  -  University of California at Berkeley
**              Copyright (C) Dan Garcia, 2020. All rights reserved.
**              Justin Yokota - Starter Code
**				YOUR NAME HERE
**
**
** DATE:        2020-08-15
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include "imageloader.h"

//Opens a .ppm P3 image file, and constructs an Image object. 
//You may find the function fscanf useful.
//Make sure that you close the file with fclose before returning.
Image *readData(char *filename) 
{
	//YOUR CODE HERE
	FILE* fp = fopen(filename ,"r");
	if (!fp) {
		perror("fopen");
		return NULL;
	}
	char model[4];
	if (fscanf(fp, "%3s", model) != 1 || strcmp("P3",model) != 0) {
		fclose(fp);
		return NULL;
	}
	int width, height, maxval;
	if (fscanf(fp, "%d %d", &width, &height) != 2) {
		fclose(fp);
		return NULL;
	}
	if (fscanf(fp, "%d", &maxval) != 1) {
		fclose(fp);
		return NULL;
	}
	if (width <= 0 || height <= 0) {
		fclose(fp);
		return NULL;
	}
	Image* img = malloc(sizeof *img);
	img->rows = height;
	img->cols = width;
	img->image = malloc(height * sizeof *img->image);

	for (int i = 0; i < height; i++) {
		int r, g, b;
		img->image[i] = malloc(width * sizeof * *img->image);
		for (int j = 0; j < width; j++) {
			if (fscanf(fp, "%d %d %d", &r, &g, &b) != 3) {
				for (int k = 0; k <= i; k++) free(img->image[k]);
				free(img->image);
				free(img);
				fclose(fp);
				return NULL;
			}
			img->image[i][j].R = r;
			img->image[i][j].G = g;
			img->image[i][j].B = b;
		}
	}
	fclose(fp);
	return img;
}

//Given an image, prints to stdout (e.g. with printf) a .ppm P3 file with the image's data.
void writeData(Image *image)
{
	//YOUR CODE HERE
	printf( "P3\n");
        printf( "%d %d\n", image->cols, image->rows);
	printf("255\n");
	int width = image->cols, height = image->rows;
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%3d %3d %3d",
				image->image[i][j].R, image->image[i][j].G, image->image[i][j].B);
			if (j == width - 1) { 
				printf("\n");
			}
			else {
				printf("   ");
			}
		}
	}
}

//Frees an image
void freeImage(Image *img)
{
	//YOUR CODE HERE
	if (!img) { return; }
	if (img->image) {
		for (int i = 0; i < img->rows; i++) free(img->image[i]);
		free(img->image);
	}
	free(img);
}
