#include<stdio.h>
#include<stdlib.h>


typedef struct student
{
	int rollno;
	char name[50];
	float percentage;
	struct student *next;
}ST;
extern ST *headptr;

extern void add_record();
extern void display();
extern void delAllRecord();
extern void delNode();
extern void revList();
extern void delRecord();
extern void modRecord();
extern void searchRoll();
extern void searchName();
