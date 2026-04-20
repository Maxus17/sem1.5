#ifndef OPER_H
#define OPER_H

#include<stdbool.h>
#include "org.h"

int input(int *n);
void freeTable(org *table, int comp);
bool checkinn(org *table, int comp);
org *stdioInp(int *comp);
void stdioPr(org *table, int comp);
int txt(const char *fname);
int bin(const char *fname);
char *freadline(const char *fname);
org *readFileTXT(const char *fname, int *comp);
void printFileTXT(org *table, const char *fname, int comp);
org *readFileBIN(const char *fname, int *comp);
void printFileBIN(org *table, const char *fname, int comp);
org *randomArray(int comp);
float sumTime(int cnt, int comp, char *sort, char *direct, char *field);

#endif
