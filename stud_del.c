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

void delNode(int rollno)
{
	ST *curr = headptr;
	ST *prev = NULL;

	while (curr != NULL)
	{
		if (curr->rollno == rollno)
		{
			if (prev == NULL)
				headptr = curr->next;
			else
				prev->next = curr->next;

			free(curr);
			printf("\nRecord with Roll No %d deleted successfully.\n", rollno);
			printf("------------------------------------------------------------\n");
			return;
		}
		prev = curr;
		curr = curr->next;
	}

	printf("\nRecord with Roll No %d not found.\n", rollno);
	printf("------------------------------------------------------------\n");
}


void delRecord(void)
{
	printf("\n\n------------------------------------------------------------\n");
	if (headptr == NULL)
	{
		printf("\tNo student records available.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	char op;
	int ch;

	printf("\tR/r : Enter roll number to delete\n");
	printf("\tN/n : Enter name to delete\n\n");
	printf("Enter your choice: ");
	scanf(" %c", &op);
	while ((ch = getchar()) != '\n' && ch != EOF);
	op = op | 32;

	if (op == 'r')
	{
		int roll;
		printf("\n\tEnter roll number to delete: ");
		if (scanf("%d", &roll) != 1 || roll <= 0)
		{
			while ((ch = getchar()) != '\n' && ch != EOF);
			printf("\nInvalid roll number.\n");
			printf("------------------------------------------------------------\n");
			return;
		}
		delNode(roll);
	}
	else if (op == 'n')
	{
		char name[50];
		int count = 0;
		int lastRoll = 0;
		ST *p = headptr;

		printf("\n\tEnter name to delete: ");
		scanf(" %49[^\n]", name);
		while ((ch = getchar()) != '\n' && ch != EOF);

		while (p != NULL)
		{
			if (strcmp(p->name, name) == 0)
			{
				count++;
				lastRoll = p->rollno;
			}
			p = p->next;
		}

		if (count == 0)
		{
			printf("\nNo record found with name '%s'.\n", name);
			printf("------------------------------------------------------------\n");
			return;
		}
		else if (count == 1)
		{
			delNode(lastRoll);
			return;
		}

		printf("\nMultiple records found for '%s':\n", name);
		printf("------------------------------------------------------------\n");
		printf("%-10s %-35s %10s\n", "Roll No.", "Name", "Percentage");
		printf("------------------------------------------------------------\n");
		p = headptr;
		while (p != NULL)
		{
			if (strcmp(p->name, name) == 0)
				printf("%-10d %-35s %10.2f\n", p->rollno, p->name, p->percentage);
			p = p->next;
		}
		printf("------------------------------------------------------------\n");

		int roll;
		printf("\n\tEnter the roll number to delete: ");
		if (scanf("%d", &roll) != 1 || roll <= 0)
		{
			while ((ch = getchar()) != '\n' && ch != EOF);
			printf("\nInvalid roll number.\n");
			printf("------------------------------------------------------------\n");
			return;
		}

		/* Ensure the chosen roll number actually matches the searched name */
		p = headptr;
		while (p != NULL)
		{
			if (p->rollno == roll && strcmp(p->name, name) == 0)
			{
				delNode(roll);
				return;
			}
			p = p->next;
		}

		printf("\nRoll No %d does not match name '%s'. Deletion cancelled.\n", roll, name);
		printf("------------------------------------------------------------\n");
	}
	else
	{
		printf("\n\tInvalid option.\n");
		printf("------------------------------------------------------------\n");
	}
}
