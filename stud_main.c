#include"student.h"
ST *headptr=0;
int main()
{
	char op;
	int ch;
	loadRecords();
	while(1)
	{
		printf("\n\n******** STUDENT RECORD MENU ********\n\n");
		printf("\ta/A : Add new record\n\td/D : Delete a record\n\ts/S : Show the list\n\tm/M : Modify a record\n\tv/V : Save records\n\te/E : Exit\n\tt/T : Sort the list\n\tl/L : Delete all the records\n\tr/R : Reverse the list\n\n");
		printf("Enter your choice: ");
		scanf(" %c",&op);
		while ((ch = getchar()) != '\n' && ch != EOF);
		op=op|32;
		switch(op)
		{
			case 'a':add_record();break;
			case 's':display();break;
			case 'r':revList();break;
			case 'l':delAllRecord();break;
			case 'm':modRecord();break;
			case 'd':delRecord();break;
			case 'v': saveRecords(); break;
			case 't': sortList(); break;
			case 'e': exitProgram(); break;
			default: printf("\n\tInvalid choice. Try again...\n");
		}
	}
	return 0;
}
