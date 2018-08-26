#include "AD.h"
#include<stdio.h>
#include<stdlib.h>

enum status right_shift(struct meeting** AD_arr, int i_left, int i_right);
enum status left_shift(struct meeting** AD_arr, int i_left, int i_right);

/********************/
/*craete_AD*/
/********************/
struct calendar_arr* create_AD(unsigned int _capacity)
{
	struct calendar_arr* AD_tmp=0;
	AD_tmp=malloc(sizeof(struct calendar_arr));
	if(!AD_tmp)
	{	
		return NULL;
	}
	AD_tmp->NOM=0;
	AD_tmp->capacity=_capacity;
	AD_tmp->AD_arr=malloc(_capacity*sizeof(struct meeting*));
	if(!AD_tmp->AD_arr)
	{	
		free(AD_tmp);
		return NULL;
	}
	return AD_tmp;
}
/********************/
/*craete_meeting*/
/********************/
struct meeting* create_meeting(float _st, float _et, unsigned int _room_num)
{
	struct meeting* new_meeting;
	if(_st>=_et)
		return NULL;
	if(_st<0 || _et>24)
		return NULL;
	new_meeting=malloc(sizeof(struct meeting));
	if(!new_meeting)
	{
		return NULL;
	}
	new_meeting->st=_st;
	new_meeting->et=_et;
	new_meeting->room_num=_room_num;
	return new_meeting;
}
/********************/
/*insert*/
/********************/
enum status insert(struct calendar_arr* _tomorrow, struct  meeting* _new_meeting) 
{
	int i;
	struct meeting** tomorrow_tmp;
	for(i=0 ; i<_tomorrow->NOM ; i++)
	{
		if((_new_meeting->st >= _tomorrow->AD_arr[i]->st && _new_meeting->st < _tomorrow->AD_arr[i]->et) ||
		   (_new_meeting->et > _tomorrow->AD_arr[i]->st && _new_meeting->et <= _tomorrow->AD_arr[i]->et) ||
		   (_new_meeting->st <= _tomorrow->AD_arr[i]->st && _new_meeting->et >= _tomorrow->AD_arr[i]->et))
		{
			printf("The meeting was delited due to an intersection\n");
			free(_new_meeting);
			return INVALID_INPUT;
		}
	}
	if(_tomorrow->NOM==_tomorrow->capacity)
	{
		tomorrow_tmp=realloc(_tomorrow->AD_arr, _tomorrow->capacity*2*sizeof(struct meeting*));
		if(!tomorrow_tmp)
		{
			return REALLOC_FAIL;
		}
		_tomorrow->AD_arr=tomorrow_tmp;
		(_tomorrow->capacity)*=2;
	}
	if(_tomorrow->NOM==0)
	{
		_tomorrow->AD_arr[_tomorrow->NOM]=_new_meeting;
		(_tomorrow->NOM)++;
		return OK;
	}
	if(_new_meeting->st >= _tomorrow->AD_arr[_tomorrow->NOM-1]->et)
	{
		_tomorrow->AD_arr[_tomorrow->NOM]=_new_meeting;
		(_tomorrow->NOM)++;
		return OK;
	}
	if(_new_meeting->et <= _tomorrow->AD_arr[0]->st)
	{
		right_shift(_tomorrow->AD_arr, 0, (int)_tomorrow->NOM);
		_tomorrow->AD_arr[0]=_new_meeting;
		(_tomorrow->NOM)++;
		return OK;
	}
	for(i=0 ; i<_tomorrow->NOM-1 ; i++)
	{
		if(_new_meeting->st >= _tomorrow->AD_arr[i]->et && _new_meeting->et <= _tomorrow->AD_arr[i+1]->st)
		{
		right_shift(_tomorrow->AD_arr, i, (int)_tomorrow->NOM);
		_tomorrow->AD_arr[i+1]=_new_meeting;
		(_tomorrow->NOM)++;
		}
	}
	return OK;
}
/********************/
/*right_shift*/
/********************/
enum status right_shift(struct meeting** AD_arr, int i_left, int i_right)
{
	int i;
	if(i_left>=i_right)
		return INVALID_INPUT;
	for(i=i_right ; i>i_left+1 ; i--)
	{
		AD_arr[i]=AD_arr[i-1];
	}
	return OK;
}
/********************/
/*left_shift*/
/********************/
enum status left_shift(struct meeting** AD_arr, int i_left, int i_right)
{
	int i;
	if(i_left>=i_right)
		return INVALID_INPUT;
	for(i=i_left ; i<i_right-1 ; i++)
	{
		AD_arr[i]=AD_arr[i+1];
	}
	return OK;
}
/********************/
/*remove_meeting*/
/********************/
enum status remove_meeting(struct calendar_arr* _tomorrow, float _st)
{
	int i, i_st;
	for(i=0 ; i<_tomorrow->NOM ; i++)
	{
		if(_tomorrow->AD_arr[i]->st==_st)
		{
			i_st=i;
			break;
		}
	}
	if(i==_tomorrow->NOM)
		return INVALID_INPUT;
	free(_tomorrow->AD_arr[i_st]);
	left_shift(_tomorrow->AD_arr, i_st, (int)_tomorrow->NOM);
	(_tomorrow->NOM)--;
	return OK;
}
/********************/
/*find_meeting*/
/********************/
int find_meeting(struct calendar_arr* _tomorrow, float _st)
{
	int i;
	for(i=0 ; i<_tomorrow->NOM ; i++)
	{
		if(_tomorrow->AD_arr[i]->st==_st)
			break;
	}
	return (i!=_tomorrow->NOM)? i : -1;
}
/********************/
/*print_AD*/
/********************/
void print_AD(struct calendar_arr* _tomorrow)
{
	int i;
	for(i=0 ; i<_tomorrow->NOM ; i++)
	{
		printf("Meeting number %d, start time %.2f, end time %.2f, room number %d.\n", i+1, _tomorrow->AD_arr[i]->st, _tomorrow->AD_arr[i]->et, _tomorrow->AD_arr[i]->room_num);
	}
}
/********************/
/*destroy_AD*/
/********************/
void destroy_AD(struct calendar_arr* _tomorrow)
{
	int i;
	if(_tomorrow)
	{
		if(_tomorrow->AD_arr)
		{
			for(i=0 ; i<_tomorrow->NOM ; i++)
			{
				if(_tomorrow->AD_arr[i])
					free(_tomorrow->AD_arr[i]);
			}
			free(_tomorrow->AD_arr);
		}
	free(_tomorrow);
	}
}
/********************/
/*MeetingFileInsert*/
/********************/
enum status MeetingFileInsert(char* _fileName, struct calendar_arr* _calendar)
{
	FILE* adf = fopen(_fileName, "r");
	float st, et;
	unsigned int room;
	struct  meeting* new_meeting;
	enum status status;
	if(adf == NULL)
	{
		return ERR_FILE_NOT_EXIST;
	}
	while(1)
	{
		fscanf(adf, "%f %f %u\n", &st, &et, &room); 
		if(feof(adf))
		{
			break;
		}
		new_meeting=create_meeting(st, et, room);
		if(!new_meeting)
		{
			
			printf("memory problem or invalid input in MeetingFileInsert.\n");
			printf("st %.2f et %.2f room %d.\n", st, et, room);
			
			continue;
		}
		status=insert(_calendar, new_meeting);
		if(status==INVALID_INPUT)
		{
			printf("invalid input in MeetingFileInsert.\n");
		printf("st %.2f et %.2f room %d.\n", st, et, room);
			continue;
		}
		else if(status==REALLOC_FAIL)
		{
			printf("memory problem in MeetingFileInsert.\n");
			printf("st %.2f et %.2f room %d.\n", st, et, room);
		}
		
	}
	fclose(adf);
	return OK;
	 	
}
/********************/
/*SaveAD*/
/********************/
void SaveAD(struct calendar_arr* _tomorrow, char* _fileName)
{
	FILE* adf = fopen(_fileName, "w");
	int i;
	if(adf == NULL)
	{
		printf("Can not save the file.\n");
		return;
	}
	for(i=0 ; i<_tomorrow->NOM ; i++)
	{
		fprintf(adf, "Meeting number %d, start time %.2f, end time %.2f, room number %d.\n", i+1, _tomorrow->AD_arr[i]->st, _tomorrow->AD_arr[i]->et, _tomorrow->AD_arr[i]->room_num);
	}
	fclose(adf);
}




