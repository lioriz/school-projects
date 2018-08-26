#ifndef AD
#define AD


struct  meeting 
{
	float st;
	float et;
	unsigned int room_num;
};

struct calendar_arr {
	struct meeting** AD_arr;			
	unsigned int NOM;
	unsigned int capacity;
};

enum status{	OK, 
		MALLOC_FAIL, 
		REALLOC_FAIL, 
		INVALID_INPUT,
		ERR_FILE_NOT_EXIST
		}; 

enum option{	create_meeting_e=1, 
		remove_meeting_e, 
		find_meeting_e, 
		print_AD_e, 
		destroy_AD_e
		};

struct calendar_arr* create_AD(unsigned int _capacity);
struct  meeting* create_meeting(float _st, float _et, unsigned int _room_number);
enum status insert(struct calendar_arr* _tomorrow, struct  meeting* _new_meeting); 
enum status remove_meeting(struct calendar_arr* _tomorrow, float _st);
int find_meeting(struct calendar_arr* _tomorrow, float _st);
void print_AD(struct calendar_arr* _tomorrow);
void destroy_AD(struct calendar_arr* _tomorrow);
enum status MeetingFileInsert(char* fileName, struct calendar_arr* _calendar);
void SaveAD(struct calendar_arr* _tomorrow, char* _fileName);


#endif
