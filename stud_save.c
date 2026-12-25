#include"student.h"
void saveRecords(void)
{
	FILE *fp = fopen(DATA_FILE, "w");
	if (fp == NULL)
	{
		printf("\nError: Could not open %s for writing.\n", DATA_FILE);
		printf("------------------------------------------------------------\n");
		return;
	}

	ST *p = headptr;
	while (p != NULL)
	{
		fprintf(fp, "%d|%s|%.2f\n", p->rollno, p->name, p->percentage);
		p = p->next;
	}

	fclose(fp);
	printf("\nRecords saved successfully to %s.\n", DATA_FILE);
	printf("------------------------------------------------------------\n");
}

void loadRecords(void)
{
	FILE *fp = fopen(DATA_FILE, "r");
	if (fp == NULL)
		return; /* No saved file yet; start with an empty list */

	char line[128];
	ST *tail = NULL;

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		int roll;
		char name[50];
		float per;

		if (sscanf(line, "%d|%49[^|]|%f", &roll, name, &per) == 3)
		{
			if (roll <= 0 || name[0] == '\0' || per < 0.0f || per > 100.0f)
				continue;

			ST *newNode = calloc(1, sizeof(ST));
			if (newNode == NULL)
			{
				printf("\nWarning: Memory allocation failed while loading %s.\n", DATA_FILE);
				break;
			}

			newNode->rollno = roll;
			strcpy(newNode->name, name);
			newNode->percentage = per;
			newNode->next = NULL;

			if (headptr == NULL)
			{
				headptr = newNode;
				tail = newNode;
			}
			else
			{
				tail->next = newNode;
				tail = newNode;
			}
		}
	}

	fclose(fp);
}

void exitProgram(void)
{
	char op;
	int ch;

	printf("\n\n------------------------------------------------------------\n");
	printf("\tS/s : Save and exit\n");
	printf("\tE/e : Exit without saving\n\n");
	printf("Enter your choice: ");
	scanf(" %c", &op);
	while ((ch = getchar()) != '\n' && ch != EOF);
	op = op | 32;

	if (op == 's')
	{
		saveRecords();
		if (headptr != NULL)
			delAllRecord();
		printf("\nExiting program...\n");
		exit(0);
	}
	else if (op == 'e')
	{
		if (headptr != NULL)
			delAllRecord();
		printf("\nExiting without saving...\n");
		exit(0);
	}
	else
	{
		printf("\n\tInvalid option. Returning to main menu...\n");
		printf("------------------------------------------------------------\n");
	}
}
