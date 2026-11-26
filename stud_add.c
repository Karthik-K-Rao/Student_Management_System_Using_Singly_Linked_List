#include"student.h"

void add_record()
{
	ST *new = calloc(1,sizeof(ST));
	printf("\n\n******** ADD NEW STUDENT RECORD ********\n\n");
	printf("\tEnter the student name: ");
	scanf(" %[^\n]",new->name);
	printf("\tEnter the percentage: ");
	scanf("%f",&new->percentage);
	if((new->percentage > 100) || (new->percentage < 0))
	{
		printf("\nInvalid percentage...\nPercentage should be in the renge of 0-100\n");
		free(new);
		return;
	}
	if(headptr==0 || (headptr->rollno != 1))
	{
		new->rollno = 1;
		if(headptr)
		{
			new->next = headptr;
		}
		headptr = new;
	} 
	else
	{
		ST *p=headptr;
		ST *pre;
		int i = 1;
		while((p!=0) && (i==p->rollno))
		{
			pre=p;
			i++;
			p=p->next;
		}
		new->next = pre->next;
		new->rollno = i;
		pre->next=new;
	}
	printf("\n------------------------------------------------------------\n");
}
