#ifndef SORT_H
#define SORT_H

#include "org.h"

int cmpName(const void *a, const void *b);
int cmpInn(const void *a, const void *b);
int cmpEmpl(const void *a, const void *b);
int cmpNameD(const void *a, const void *b);
int cmpInnD(const void *a, const void *b);
int cmpEmplD(const void *a, const void *b);
void gnomeSort(org *table, int comp, int (*cmp)(const void *a, const void *b));
void insertSort(org *table, int comp, int (*cmp)(const void *a, const void *b));

#endif
