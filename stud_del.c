#include"student.h"

void delAllRecord(void)
{
	ST *current;
	ST *next;

	printf("\n\n------------------------------------------------------------\n");
	if(headptr==0)
	{
		printf("\tNo student records available.\n");	
		printf("------------------------------------------------------------\n");
		return;
	}

	current = headptr;

	while (current != NULL)
	{
		next = current->next;
		free(current);
		current = next;
	}

	headptr = NULL;

	printf("\nAll student records deleted successfully.\n");
	printf("------------------------------------------------------------\n");
}


void delRecord()
{
	
}
