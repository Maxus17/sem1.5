#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include<readline/readline.h>

#include "org.h"
#include "oper2.h"
#include "sort.h"

org *table = NULL;

int main(int argc, char **argv)
{	
	int c;
	int cnt = 0;
	int comp = 0;
	int flag = 0;
	int cflag = 0;
	int lflag = 0;
	int sortflag = 0;
	int (*cmp)(const void *a, const void *b) = NULL;
	
	char *fname = NULL;
	char *fname1 = NULL;
	char *sort = "q";
	char *field = "e";
	char *direct = "1";
	 
	 while ((c = getopt (argc, argv, "hsSf:F:b:B:t:p:d:c:l:")) != -1)
	 {
	 	switch(c)
	 	{
	 	//памятка
	 		case 'h':
	 			printf("ключи: \n");
 				printf("-s стандартный ввод(с клавиатуры);\n");
 				printf("-f ввод из текстового файла(нужен арумент: название файла)\n");
 				printf("-b ввод из бинарного файла(нужен аргумент: название файла)\n");
 				printf("-S стандартный вывод;\n");
 				printf("-F вывод в текстовый файл(аргумент: название файла);\n");
 				printf("-B вывод в бинарный файл(аргумент: название файла)\n");
 				printf("-t выбор сортировки (аргумент: q - qsort, g - gnomwSort, i - insertSort)\n");
 				printf("-p поле для сортировки(фругмент: n - name, i - inn, e - empl)\n");
 				printf("-d направление сортировки(аргумент: 1 - по возрастанию, 2- по убыванию)\n");
 				printf("-l количество компаний(аргумент: число компаний)\n");
 				printf("-с количество массивов(аргумент: число компаний)\n");
	 			break;
 			//ввод с клавиатуры
	 		case 's':
	 			table = stdioInp(&comp);
	 			break;
 			//ввод из файла
 			case 'f':
 				fname = optarg;
 				if (txt(fname) != 0)
 				{
 					printf("неправильное расширение файла\n");
 					return 0;
 				}
 				table = readFileTXT(fname, &comp);
				break;
 			//вывод в терминал
 			case 'S':
 				flag = 1;
				break;
			case 'F':
				flag = 2;
				fname1 = optarg;
				if (txt(fname1) != 0)
 				{
 					printf("неправильное расширение файла\n");
 					return 0;
 				}
				break;
			case 'b':
				fname = optarg;
 				if (bin(fname) != 0)
 				{
 					printf("неправильное расширение файла\n");
 					return 0;
 				}
 				table = readFileBIN(fname, &comp);
				break;
			case 'B':
				flag = 3;
				fname1 = optarg;
				if (bin(fname1) != 0)
 				{
 					printf("неправильное расширение файла\n");
 					return 0;
 				}
				break;
			case 't':
				sortflag = 1;
				sort = optarg;
				break;
			case 'p':
				field = optarg;
				break;
			case 'd':
				direct = optarg;
				break;
			case 'l':
				lflag = 1;
				comp = atoi(optarg);
				if (comp <= 0)
				{
					printf("неверный диапазон\n");
					return 0;
				}
				break;
			case 'c':
				cflag = 1;
				cnt = atoi(optarg);
				if (cnt <= 0)
				{
					printf("неверный диапазон\n");
					return 0;
				}
				break;
			case '?':
				if (optopt == 'f' || optopt == 'F' || optopt == 'b' || optopt == 'B' ||\
				optopt == 't' || optopt == 'p' || optopt == 'd' || optopt == 'c')
				{
					fprintf(stderr, "функция '-%c' требует аргумент\n", optopt);
				}
				else
				{
					fprintf(stderr, "неизвестный функция '-%c'\n", optopt);
				}
				return 0; 
	 	}
	 }
	 
	if(sortflag == 1 && !((cflag == 1) && (lflag == 1)))
	{
		//выбор полей сортировки и направления
		 if (strcmp(direct, "1") == 0)
		 {
		 	if (strcmp(field, "n") == 0)
		 	{
		 		cmp = cmpName;
		 	}
		 	else if (strcmp(field, "i") == 0)
		 	{
		 		cmp = cmpInn;
		 	}
		 	else if (strcmp(field, "e") == 0)
		 	{
		 		cmp = cmpEmpl;
		 	}
		 	else
		 	{
		 		printf("неивестный аргумент\n");
		 		freeTable(table, comp);
		 		return 0;
		 	}
		 }
		 else if(strcmp(direct, "2") == 0)
		 {
		 	if (strcmp(field, "n") == 0)
		 	{
		 		cmp = cmpNameD;
		 	}
		 	else if (strcmp(field, "i") == 0)
		 	{
		 		cmp = cmpInnD;
		 	}
		 	else if (strcmp(field, "e") == 0)
		 	{
		 		cmp = cmpEmplD;
		 	}
		 	else
		 	{
		 		printf("неивестный аргумент\n");
		 		freeTable(table, comp);
		 		return 0;
		 	}
		 }
		 else
			 {
				printf("неивестный аргумент\n");
				return 0;
			 }
			 
			 //выбор сортировки
		 if (sortflag == 1)
		 {
		 	if (strcmp(sort, "q") == 0)
		 	 {
		 	 	qsort(table, comp, sizeof(org), cmp);
		 	 }
		 	 else if(strcmp(sort, "g") == 0)
		 	 {
		 	 	gnomeSort(table, comp, cmp);
		 	 }
		 	 else if(strcmp(sort, "i") == 0)
		 	 {
		 	 	insertSort(table, comp, cmp);
		 	 }
		 	 else
		 	 {
		 	 	printf("неивестный аргумент\n");
		 	 	freeTable(table, comp);
		 		return 0;
		 	 }
		 }
	}
	
 		 	

	//вывод
 	 if (flag == 1)
 	 {
 	 	stdioPr(table, comp);
 	 }
 	 else if (flag == 2)
 	 {
	 		printFileTXT(table, fname1, comp);
	 }

 	 else if (flag == 3)
  	 {
 		printFileBIN(table, fname1, comp);
  	 }

  	 if ((cflag == 1) && (lflag == 1))
  	 {
  	 	printf("время сортировки: %f\n", sumTime(cnt, comp, sort, direct, field));
  	 }
	 /*for (int i = optind; i < argc; i++)
	 {
	 	printf("Нету опций %s\n", argv[i]);
	 }*/

	 freeTable(table, comp);
	 return 0;
}
