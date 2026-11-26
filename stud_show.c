#include"student.h"

void display()
{
	printf("\n\n------------------------------------------------------------\n");
	if(headptr==0)
	{
		printf("\tNo student records available.\n");	
		printf("------------------------------------------------------------\n");
		return;
	}
	printf("Rool no\tStudent Name\t\t\tPercentage\n");
	printf("------------------------------------------------------------\n");
	
	ST *p=headptr;
	while(p)
	{
		printf("%d\t%s\t\t\t%g\n",p->rollno,p->name,p->percentage);
		p=p->next;
	}
	printf("------------------------------------------------------------\n\n");
}
