#include"student.h"

void display(void)
{
	printf("\n\n------------------------------------------------------------\n");
	if(headptr==0)
	{
		printf("\tNo student records available.\n");	
		printf("------------------------------------------------------------\n");
		return;
	}
	printf("%-10s %-35s %10s\n", "Roll No.", "Name", "Percentage");
	printf("------------------------------------------------------------\n");
	
	ST *p=headptr;
	while(p)
	{
		printf("%-10d %-35s %10.2f\n", p->rollno, p->name, p->percentage);
		p=p->next;
	}
	printf("------------------------------------------------------------\n\n");
}
