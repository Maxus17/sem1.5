#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#include "org.h"

int cmpName(const void *a, const void *b)
{
	const org *x = (const org  *)a;
	const org *y = (const org  *)b;
	return strcmp(x -> name, y -> name);
}

int cmpInn(const void *a, const void *b)
{
	const org *x = (const org  *)a;
	const org *y = (const org  *)b;
	return strcmp(x -> inn, y -> inn);
}
int cmpEmpl(const void *a, const void *b)
{
	const org *x = (const org  *)a;
	const org *y = (const org  *)b;
	return x -> empl -  y -> empl;
}

int cmpNameD(const void *a, const void *b)
{
	const org *x = (const org  *)a;
	const org *y = (const org  *)b;
	return strcmp(y -> name, x -> name);
}

int cmpInnD(const void *a, const void *b)
{
	const org *x = (const org  *)a;
	const org *y = (const org  *)b;
	return strcmp(y -> inn, x -> inn);
}
int cmpEmplD(const void *a, const void *b)
{
	const org *x = (const org  *)a;
	const org *y = (const org  *)b;
	return y -> empl - x -> empl;
}

void gnomeSort(org *table, int comp, int (*cmp)(const void *a, const void *b))
{
	int i = 1;
	while (i < comp)
	{
		if (cmp(&table[i], &table[i - 1]) >= 0)
		{
			i++;
		}
		else
		{
			org tmp = table[i];
			table[i] = table[i - 1];
			table[i - 1] = tmp;
			i--;
			if (i == 0)
			{
				i++;
			}
		}
	}
}

void insertSort(org *table, int comp, int (*cmp)(const void *a, const void *b))
{	
	int i, j;
	org tmp;
	for (i = 1; i < comp; i++)
	{
		tmp = table[i];
		for (j = i - 1; j >= 0; j--)
		{
			if (cmp(&tmp, &table[j]) >= 0)
			{
				break;
			}
			table[j + 1] = table[j];
			table[j] = tmp;
		}	
	}
}
