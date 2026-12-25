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

void modRecord(void)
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
	int ch; 
	while ((ch = getchar()) != '\n' && ch != EOF);
	printf("\n");
	op=op|32;
	switch (op)
	{
		case 'r': searchRoll(); break;
		case 'n': searchName(); break;
		case 'p': searchPercent(); break;
		default: printf("Invalid option...\nTry again\n"); goto l;
	}
}


static void updateNode(ST *p)
{
	char newName[50];
	float newPer;
	int ch;

	printf("\nStudent details:\n\t\tRoll number : %d\n\t\tName        : %s\n\t\tPercentage  : %.2f\n\n",
	       p->rollno, p->name, p->percentage);

	printf("Enter the updated details...\n");
	printf("\tEnter the name : ");
	scanf(" %49[^\n]", newName);
	while ((ch = getchar()) != '\n' && ch != EOF);
	if (newName[0] == '\0' || strchr(newName, '|') != NULL)
	{
		printf("\nInvalid name. Modification cancelled.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	printf("\tEnter the percentage : ");
	if (scanf("%f", &newPer) != 1 || newPer < 0.0f || newPer > 100.0f)
	{
		while ((ch = getchar()) != '\n' && ch != EOF);
		printf("\nInvalid percentage (0.00-100.00). Modification cancelled.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	strcpy(p->name, newName);
	p->percentage = newPer;

	printf("\nDetails updated...\n");
	printf("Updated student details:\n\t\tRoll number : %d\n\t\tName        : %s\n\t\tPercentage  : %.2f\n\n",
	       p->rollno, p->name, p->percentage);
	printf("------------------------------------------------------------\n");
}


void searchRoll(void)
{
	ST *p = headptr;
	int roll, ch;

	printf("\n\tEnter the roll number to modify: ");
	if (scanf("%d", &roll) != 1 || roll <= 0)
	{
		while ((ch = getchar()) != '\n' && ch != EOF);
		printf("\nInvalid roll number.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	while (p != NULL)
	{
		if (p->rollno == roll)
		{
			updateNode(p);
			return;
		}
		p = p->next;
	}

	printf("\nRoll number not found...\n");
	printf("------------------------------------------------------------\n");
}


void searchName(void)
{
	ST *p = headptr;
	ST *match = NULL;
	char na[50];
	int count = 0, ch;

	printf("\n\tEnter the name to modify: ");
	scanf(" %49[^\n]", na);
	while ((ch = getchar()) != '\n' && ch != EOF);

	while (p != NULL)
	{
		if (strcmp(p->name, na) == 0)
		{
			count++;
			match = p;
		}
		p = p->next;
	}

	if (count == 0)
	{
		printf("\nNo record found with name '%s'.\n", na);
		printf("------------------------------------------------------------\n");
		return;
	}
	if (count == 1)
	{
		updateNode(match);
		return;
	}

	printf("\nMultiple records found for '%s':\n", na);
	printf("------------------------------------------------------------\n");
	printf("%-10s %-35s %10s\n", "Roll No.", "Name", "Percentage");
	printf("------------------------------------------------------------\n");
	p = headptr;
	while (p != NULL)
	{
		if (strcmp(p->name, na) == 0)
			printf("%-10d %-35s %10.2f\n", p->rollno, p->name, p->percentage);
		p = p->next;
	}
	printf("------------------------------------------------------------\n");

	int roll;
	printf("\n\tEnter the roll number of the record to modify: ");
	if (scanf("%d", &roll) != 1 || roll <= 0)
	{
		while ((ch = getchar()) != '\n' && ch != EOF);
		printf("\nInvalid roll number.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	p = headptr;
	while (p != NULL)
	{
		if (p->rollno == roll && strcmp(p->name, na) == 0)
		{
			updateNode(p);
			return;
		}
		p = p->next;
	}

	printf("\nRoll No %d does not match name '%s'. Modification cancelled.\n", roll, na);
	printf("------------------------------------------------------------\n");
}

void searchPercent(void)
{
	ST *p = headptr;
	ST *match = NULL;
	float per;
	int count = 0, ch;

	printf("\n\tEnter the percentage to modify: ");
	if (scanf("%f", &per) != 1 || per < 0.0f || per > 100.0f)
	{
		while ((ch = getchar()) != '\n' && ch != EOF);
		printf("\nInvalid percentage.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	while (p != NULL)
	{
		float diff = p->percentage - per;
		if (diff > -0.005f && diff < 0.005f)
		{
			count++;
			match = p;
		}
		p = p->next;
	}

	if (count == 0)
	{
		printf("\nNo record found with percentage %.2f.\n", per);
		printf("------------------------------------------------------------\n");
		return;
	}
	if (count == 1)
	{
		updateNode(match);
		return;
	}

	printf("\nMultiple records found with percentage %.2f:\n", per);
	printf("------------------------------------------------------------\n");
	printf("%-10s %-35s %10s\n", "Roll No.", "Name", "Percentage");
	printf("------------------------------------------------------------\n");
	p = headptr;
	while (p != NULL)
	{
		float diff = p->percentage - per;
		if (diff > -0.005f && diff < 0.005f)
			printf("%-10d %-35s %10.2f\n", p->rollno, p->name, p->percentage);
		p = p->next;
	}
	printf("------------------------------------------------------------\n");

	int roll;
	printf("\n\tEnter the roll number of the record to modify: ");
	if (scanf("%d", &roll) != 1 || roll <= 0)
	{
		while ((ch = getchar()) != '\n' && ch != EOF);
		printf("\nInvalid roll number.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	p = headptr;
	while (p != NULL)
	{
		float diff = p->percentage - per;
		if (p->rollno == roll && diff > -0.005f && diff < 0.005f)
		{
			updateNode(p);
			return;
		}
		p = p->next;
	}

	printf("\nRoll No %d does not match percentage %.2f. Modification cancelled.\n", roll, per);
	printf("------------------------------------------------------------\n");
}

void sortList(void)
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
	printf("\tN/n : Sort with name\n");
	printf("\tP/p : Sort with percentage\n\n");
	printf("Enter your choice: ");
	scanf(" %c", &op);
	while ((ch = getchar()) != '\n' && ch != EOF);
	op = op | 32;

	if (op != 'n' && op != 'p')
	{
		printf("\n\tInvalid option.\n");
		printf("------------------------------------------------------------\n");
		return;
	}

	if (headptr->next != NULL)
	{
		int swapped;
		do
		{
			swapped = 0;
			ST *p = headptr;
			while (p->next != NULL)
			{
				int shouldSwap = 0;
				if (op == 'n' && strcmp(p->name, p->next->name) > 0)
					shouldSwap = 1;
				else if (op == 'p' && p->percentage < p->next->percentage)
					shouldSwap = 1;

				if (shouldSwap)
				{
					int tmpRoll = p->rollno;
					float tmpPer = p->percentage;
					char tmpName[50];

					p->rollno = p->next->rollno;
					p->percentage = p->next->percentage;
					strcpy(tmpName, p->name);
					strcpy(p->name, p->next->name);

					p->next->rollno = tmpRoll;
					p->next->percentage = tmpPer;
					strcpy(p->next->name, tmpName);

					swapped = 1;
				}
				p = p->next;
			}
		} while (swapped);
	}

	printf("\nList sorted successfully.\n");
	printf("------------------------------------------------------------\n");
}


