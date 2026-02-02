#ifndef DOWNLOADER_H
#define DOWNLOADER_H
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
int save_page(char *filename, char *content);
#endif