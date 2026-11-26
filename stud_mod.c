#include "student.h"

void revList(void)
{
	printf("\n\n------------------------------------------------------------\n");
	if(headptr==0)
	{
		printf("\tNo student records available.\n");	
		printf("------------------------------------------------------------\n");
		return;
	}
	
	ST *previous = NULL;
	ST *current = headptr;
	ST *nextNode;

	while (current != NULL)
	{
		nextNode = current->next;
		current->next = previous;
		previous = current;
		current = nextNode;
	}

	headptr = previous;

	printf("\nList reversed successfully.\n");
	printf("------------------------------------------------------------\n");
}

void modRecord()
{
	printf("\n\n------------------------------------------------------------\n");
	if(headptr==0)
	{
		printf("\tNo student records available.\n");	
		printf("------------------------------------------------------------\n");
		return;
	}
	char op;
l:	printf("Enter which record to search for modification\n\n");
	printf("\tR/r : Search by roll number\n\tN/n : Search by name\n\tP/p : Search by percentage\n\n");
	printf("Enter your choice: ");
	
	scanf(" %c",&op);
	printf("\n");
	op=op|32;
	switch(op)
	{
		case 'r': searchRoll();break;
		case 'n': searchName();break;
		default :printf("Invalid option.../nTry again\n");goto l;
	}
}

void searchRoll()
{
	ST *p = headptr;
	int i;
	printf("\n\tEnter the roll number to modify: ");
	scanf("%d",&i);
	while(p)
	{
		if(p->rollno == i)
		{
			printf("\n\tRoll number found...\n\n");
			printf("Student details: \n\t\tRoll number : %d\n\t\tName : %s\n\t\tPercentage : %g\n\n",p->rollno,p->name,p->percentage);
			printf("Enter the details to modify...\n");
			printf("\tEnter the name : ");
			p->percentage = 0;
			scanf(" %[^\n]",p->name);
			printf("\tEnter the percentage : ");
			scanf("%f",&p->percentage);
			printf("Details updated...\n");
			printf("Updated student details: \n\t\tRoll number : %d\n\t\tName : %s\n\t\tPercentage : %g\n\n",p->rollno,p->name,p->percentage);
			printf("------------------------------------------------------------\n");
			return;
		}
		p=p->next;
	}
	printf("\nRoll number not found...\n");
	printf("------------------------------------------------------------\n");
}

void searchName()
{
	ST *p = headptr;
	char na[50];
	int i = 0;
	/////////////////////////////
	printf("\n\tEnter the name to modify: ");
	scanf(" %[^\n]",na);
	while(p)
	{
		if(p->rollno == i)
		{
			printf("\n\tRoll number found...\n\n");
			printf("Student details: \n\t\tRoll number : %d\n\t\tName : %s\n\t\tPercentage : %g\n\n",p->rollno,p->name,p->percentage);
			printf("Enter the details to modify...\n");
			printf("\tEnter the name : ");
			p->percentage = 0;
			scanf(" %[^\n]",p->name);
			printf("\tEnter the percentage : ");
			scanf("%f",&p->percentage);
			printf("Details updated...\n");
			printf("Updated student details: \n\t\tRoll number : %d\n\t\tName : %s\n\t\tPercentage : %g\n\n",p->rollno,p->name,p->percentage);
			printf("------------------------------------------------------------\n");
			return;
		}
		p=p->next;
	}
	printf("\nRoll number not found...\n");
	printf("------------------------------------------------------------\n");
}




