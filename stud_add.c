#include"student.h"

static int get_next_rollno(void)
{
	int roll = 1;
	while (1)
	{
		ST *p = headptr;
		int found = 0;
		while (p != NULL)
		{
			if (p->rollno == roll)
			{
				found = 1;
				break;
			}
			p = p->next;
		}
		if (!found)
			return roll;
		roll++;
	}
}

void add_record(void)
{
	ST *new = calloc(1,sizeof(ST));
	if (new == NULL)
	{
		printf("\nMemory allocation failed.\n");
		return;
	}
	printf("\n\n******** ADD NEW STUDENT RECORD ********\n\n");
	printf("\tEnter the student name: ");
	scanf(" %49[^\n]", new->name);
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF);
	if (new->name[0] == '\0' || strchr(new->name, '|') != NULL)
	{
		printf("\nInvalid name. Name cannot be empty or contain '|'.\n");
		free(new);
		return;
	}
	printf("\tEnter the percentage: ");
	if (scanf("%f", &new->percentage) != 1 || new->percentage < 0.0f || new->percentage > 100.0f)
	{
		while ((ch = getchar()) != '\n' && ch != EOF);
		printf("\nInvalid percentage...\nPercentage should be in the range of 0 - 100\n");
		free(new);
		return;
	}
	new->rollno = get_next_rollno();
	new->next = NULL;

	if (headptr == NULL)
	{
		headptr = new;
	}
	else
	{
		ST *p = headptr;
		while (p->next != NULL)
			p = p->next;
		p->next = new;
	}
	printf("\nRecord added successfully (Roll No: %d).\n", new->rollno);
	printf("\n------------------------------------------------------------\n");
}

