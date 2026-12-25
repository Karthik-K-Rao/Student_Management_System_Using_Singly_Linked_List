#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "student.dat"

typedef struct student
{
	int rollno;
	char name[50];
	float percentage;
	struct student *next;
} ST;

extern ST *headptr;

extern void add_record(void);
extern void display(void);
extern void delAllRecord(void);
extern void delNode(int rollno);
extern void delRecord(void);
extern void revList(void);
extern void modRecord(void);
extern void searchRoll(void);
extern void searchName(void);
extern void searchPercent(void);
extern void sortList(void);
extern void saveRecords(void);
extern void loadRecords(void);
extern void exitProgram(void);

#endif
