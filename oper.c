#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<ctype.h>
#include<readline/readline.h>

#include "org.h"

int input(int *n)
{
	int num;
	char c;
	int scr = scanf("%d%c", &num, &c);

	if(scr == EOF)
	{
		printf("Вы нажали ctrl + D\n");
		return EOF;
	}

	if ((scr != 2) ||  (c != '\n'))
	{
		while (getchar() != '\n'){}
		printf("некорректный ввод\n");
		return 2;
	}

	if ((scr == 2) && (c == '\n'))
	{
		if (num > 0)
		{
			*n = num;
			return 0;
		}
		else
		{
			printf("неверный диапазон ввода\n");
			return 2;
		}
	}
	return -1;
}

void freeTable(org *table, int comp)
{
	if (table != NULL)
	{
		for (int j = 0; j < comp; j++)
		{
			if (table[j].name != NULL)
			{
				free(table[j].name);
			}
		}
		free(table);
	}
}

bool checkInn(org *table, int comp)
{
	for (int j = 0; j < comp; j++)
	{
		if (strlen(table[j].inn) != 12)
		{
			printf("неверная длинна\n");
			return false;
		}
		
		if (table[j].inn[0] == ' ')
		{
			printf("пустая строка\n");
			return false;
		}
		
		for (size_t i = 0; i < strlen(table[j].inn); i++)
		{
			if (!isdigit(table[j].inn[i]))
			{
				printf("ошибка! ИНН содержит только цифры\n");
				return false;
			}	
		}	
	}
	return true;
}

org *stdioInp(int *comp)
{
	org *table = NULL;
	int inp = 2;
	if (*comp == 0)
	{
		while (inp == 2)
		{
			printf("введите количество организаций\n");
			printf("> ");
			inp = input(comp);
			if (inp == EOF)
			{	
				return 0;
			}
		}
		inp = 2;
		table = (org *)calloc(*comp, sizeof(org));
	}

	printf("веедите наименование организации\n");
	for (int j = 0; j < *comp; j++)
	{
		table[j].name = readline("> ");
		if (table[j].name == NULL)
		{
			
			freeTable(table, *comp);
			*comp = 0;
			return 0;
		}
	}

	printf("введите ИНН организаций\n");
	for (int j = 0; j < *comp; j++)
	{
		printf("> ");
		scanf(" %12[^\n]", table[j].inn);
		if (checkInn(table, j + 1) == false)
		{
			freeTable(table, *comp);
			*comp = 0;
			return 0;
		}
	}

	printf("введите количество сотрудников\n");
	for (int j = 0; j < *comp; j++)
	{
		while (inp == 2)
		{
			printf("> ");
			inp = input(&table[j].empl);
			if (inp == EOF)
			{
				freeTable(table, *comp);
				*comp = 0;
				return 0;
			}
		}
		inp = 2;
	}
	return table;
}

void stdioPr(org *table, int comp)
{
	if (comp > 0)
	{
		for (int j = 0; j < comp; j++)
		{
			printf("%s\t", table[j].name);
			printf("%s\t", table[j].inn);
			printf("%d\t", table[j].empl);
			printf("\n");
		}
	}
	else
	{
		printf("пусто\n");
		return;
	}
}

int txt(const char *fname)
{
	char *p = strrchr(fname, '.');
	if (p == NULL || p == fname)
	{
		printf("введено ошибчное название\n");
		return -1;
	}
	int n = strcmp(p + 1, "txt");
	if (n == 0)
	{
		return 0;
	}
	else
	{
		return -1;
	}
	
}

int bin(const char *fname)
{
	char *p = strrchr(fname, '.');
	if (p == NULL || p == fname)
	{
		printf("введено ошибчное название\n");
		return -1;
	}
	int n = strcmp(p + 1, "bin");
	if (n == 0)
	{
		return 0;
	}
	else
	{
		return -1;
	}
	
}

char *freadline(const char *fname)
{
	FILE *fp = fopen(fname, "r");
	char buf[81] = {0};
	char *res = NULL;
	int len = 0;
	int n = 0;

	n = fscanf(fp, "%80[^\n]", buf);
	if (n < 0)
	{
		if (!res)
		{
			return NULL;
		}
	}
	else if (n > 0)
	{
		int ch_len = strlen(buf);
		int str_len = len + ch_len;
		res = realloc(res, str_len + 1);
		memcpy(res + len, buf, ch_len);
		len = str_len;

		if (res == NULL)
		{
			printf("ошибка выделения памяти\n");
			return NULL;
		}
	}
	else
	{
		fscanf(fp, "%*c");
	}

	if (len > 0)
	{
		res[len] = '\0';
	}
	else
	{
		res = calloc(1, sizeof(char));

		if (res == NULL)
		{
			printf("ошибка выделения памяти\n");
			return NULL;
		}
	}
	fclose(fp);
	return res;
}

org *readFileTXT(const char *fname, int *comp)
{	
	org *table = NULL;
	FILE *fp = fopen(fname, "r");
	if (fp == NULL)
	{
		printf("ошибка чтения файла");
		return 0;
	}

	if (*comp == 0)
	{
		if(fscanf(fp, "%d\n", comp) <= 0)
		{
			printf("ошибочное значение\n");
			fclose(fp);
			return 0;
		}
		table = (org *)calloc(*comp, sizeof(org));
		if (table == NULL)
		{
			printf("ошибка выделения памяти\n");
			fclose(fp);
			return 0;
		}
	}

	for (int i = 0; i < *comp; i++)
	{	
		table[i].name = (char *)calloc(100, sizeof(char));
		if (table[i].name == NULL)
		{
			printf("ошибка выделения памяти\n");
			freeTable(table, *comp);
			*comp = 0;
			return 0;
		}
		//table[i].name = freadline(fname);
		fscanf(fp, "%1000[^\n]", table[i].name);
		fscanf(fp, "%s\n", table[i].inn);
		if (checkInn(table, i + 1) == false)
		{
			freeTable(table, *comp);
			*comp = 0;
			return 0;
		}
		fscanf(fp, "%d\n", &table[i].empl);
	}

	return table;
}

void printFileTXT(org *table, const char *fname, int comp)
{
	FILE *fp = fopen(fname, "w");
	if (fp == NULL)
	{
		printf("ошибка чтения файла");
		return;
	}	
	if (comp > 0)
	{
		fprintf(fp, "%d\n", comp);
		for (int i = 0; i < comp; i++)
		{
			fprintf(fp, "%s\n", table[i].name);
			fprintf(fp, "%s\n", table[i].inn);
			fprintf(fp, "%d\n", table[i].empl);
		}
	}
	else
	{
		fprintf(fp, "пусто\n");
	}
	
	fclose(fp);
}

org *readFileBIN(const char *fname, int *comp)
{
	org *table = NULL;
	FILE *fp = fopen(fname, "rb");
	if (fp == NULL)
	{
		printf("ошибка чтения файла");
		return 0;
	}
	if (*comp == 0)
	{
		if(fread(comp, sizeof(int), 1, fp) <= 0)
		{
			printf("ошибочное значение\n");
			fclose(fp);
			return 0;
		}
		table = (org *)calloc(*comp, sizeof(org));
		if (table == NULL)
		{
			printf("ошибка выделения памяти\n");
			fclose(fp);
			*comp = 0;
			return 0;
		}
	}

	for (int i = 0; i < *comp; i++)
	{
		table[i].name = (char *)calloc(100, sizeof(org));
		if (table[i].name == NULL)
		{
			printf("ошибка выделения памяти\n");
			fclose(fp);
			*comp = 0;
			return 0;
		}
		
		int nlen;
		fread(&nlen, sizeof(int), 1, fp);
		if (nlen <= 0)
		{
			freeTable(table, *comp);
			*comp = 0;
			return 0;
		}
		fread(table[i].name, sizeof(char), nlen, fp);
		fread(table[i].inn, sizeof(char), 13, fp);
		if (checkInn(table, i + 1) == false)
		{
			freeTable(table, *comp);
			*comp = 0;
			return 0;
		}
		fread(&table[i].empl, sizeof(int), 1, fp);
	}
	fclose(fp);
	return table;
}

void printFileBIN(org *table, const char *fname, int comp)
{
	FILE *fp = fopen(fname, "wb");
	if (fp == NULL)
	{
		printf("ошибка чтения файла");
		return;
	}

	if (comp > 0)
	{
		fwrite(&comp, sizeof(int), 1, fp);
		for (int i = 0; i < comp; i++)
		{
			size_t nlen = strlen(table[i].name);
			fwrite(&nlen, sizeof(int), 1, fp);
			fwrite(table[i].name, sizeof(char), nlen, fp);
			fwrite(table[i].inn, sizeof(char), 13, fp);
			fwrite(&table[i].empl, sizeof(int), 1, fp);
		}
	}
	else
	{
		fwrite(&comp, sizeof(int), 1, fp);
		return;
	}

	fclose(fp);
}
