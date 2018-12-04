

#include "MemoraryPage.h"
#include "MemoraryManager.h"

#define DEFAULT_SIZE 100

~MemPage();
MemPage();
MemPage(int _capacity);
MemPage(MemPage& _page);

virtual int MemPage::Read(void* _data, int _size);
virtual int MemPage::Read(void* _data, int _position, int _size);
virtual int MemPage::Write(void* _data, int _size);
virtual int MemPage::Write(void* _data, int _position, int _size);
