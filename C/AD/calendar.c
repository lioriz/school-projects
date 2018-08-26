#include<stdio.h>
#include"AD.h"
#include<stdlib.h>

int main()
{
	struct calendar_arr* tomorrow;
	struct  meeting* new_meeting;
	unsigned int capacity=0, room_number;
	float st, et;
	int i=0, option;
	char fileName[64];
	enum status status;
	printf("Welcome to Daily Appointment Diary\n");
	printf("Please enter the capacity of your meeting for tmorrow\n");
	scanf("%u", &capacity);
	tomorrow=create_AD(capacity);
	if(tomorrow == NULL)
	{	
		return 1;
	}
	printf("Please enter the meeting file name\n");
	scanf("%s",fileName);
	status = MeetingFileInsert(fileName, tomorrow);
	switch(status)
	{
		case ERR_FILE_NOT_EXIST:
			printf("invalid file name.\n");
			break;
		case OK:
			printf("the file was inserted.\n");
			break;
		default:
			break;
	}
	while(option!=5)
	{
		printf("\nTo create new meeting, press 1.\n"); 
		printf("To remove meeting, press 2.\n"); 
		printf("To find meeding by start time, press 3.\n");
		printf("To print the Appointment Diary, press 4.\n");
		printf("To save the meetings, destroy the Apoointment Diary and Exit, press 5.\n");  
		scanf("%d", &option); 
		switch(option)
		{
			case create_meeting_e:
				printf("Please enter the meeting start time:\n");
				scanf("%f",&st);
				printf("Please enter the end time of the meeting:\n");
				scanf("%f",&et);
				printf("Please enter the room number of the meeting:\n");
				scanf("%u",&room_number);
				new_meeting=create_meeting(st, et, room_number);
				if(!new_meeting)
				{
					printf("memory priblem or invalid input.\n");
					break;
				}
 				status=insert(tomorrow, new_meeting);
				if(status==INVALID_INPUT)
				{
					printf("invalid input.\n");
					break;
				}
				else if(status==REALLOC_FAIL)
				{
					printf("memory problem.\n");
				}
				break;
			case remove_meeting_e:
				printf("Please enter the removed meeting start time:\n");
				scanf("%f",&st);
				status=remove_meeting(tomorrow, st);
				if(status==INVALID_INPUT)
				{
					printf("invalid input.\n");
				}
				break;
			case find_meeting_e:
				printf("Please enter the serched meeting start time:\n");
				scanf("%f",&st);
				i=find_meeting(tomorrow, st);
				if(i==-1)
				{
					printf("invalid input.\n");
					break;
				}
				printf("Meeting number %d, start time %.2f, end time %.2f, room number %d.\n", i+1, tomorrow->AD_arr[i]->st, tomorrow->AD_arr[i]->et, tomorrow->AD_arr[i]->room_num);
				break;
			case print_AD_e:
				print_AD(tomorrow);
				break;
			case destroy_AD_e:
				SaveAD(tomorrow, fileName);
				destroy_AD(tomorrow);
				break;
			default:
				printf("Invalid input.\n");
				break;
		}
	}
	return 0;
}

	
	
