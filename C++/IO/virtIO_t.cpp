#include "virtIO_t.h"
#include "Exception.h"


/*******************
Default destractor
********************/
virtIO_t::~virtIO_t()
{
	if(m_open == true)
	{
		fclose(m_file);
	}
}




/*******************
Default constractor
********************/
virtIO_t::virtIO_t()
{
	m_open = false;
	m_len = 0;	
	m_mode = NO_MODE;

}

/*******************
Constractor from 
********************/
virtIO_t::virtIO_t(string _path, Mode _mode)
{
	m_open = false;
	m_len = 0;
	m_path = _path;
	m_mode = _mode;
}

/*******************
SetPosition
********************/
virtIO_t::FileStatus virtIO_t::SetPosition(size_t _pos)
{
	int stat;
	size_t position;
	
	stat = fseek(m_file, _pos, SEEK_SET);
	
	if(stat != 0)
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::bad_access_e, __FILE__, __LINE__, "seek fail");
	}
	
	position = ftell(m_file);
	
	if(position > m_len)
	{
		m_len = position;
	}
	
	return ok_e;
}


/*******************
OpenFile
********************/
virtIO_t::FileStatus virtIO_t::OpenFile()
{
	FILE* filetmp;
	
	if(m_path == "" || m_mode == NO_MODE)
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::cant_open_file_e, __FILE__, __LINE__, "open fail");	
	}

	string openMode[] = { "r" ,"w" ,"r+" };
	
	filetmp = fopen(m_path.c_str(), openMode[m_mode].c_str());
	
	if(filetmp == NULL)	
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::cant_open_file_e, __FILE__, __LINE__, "open fail");
	}
	
	m_open = true;
	
	m_file = filetmp;
	
	return ok_e;	 
}

/*******************
CloseFile
********************/
virtIO_t::FileStatus virtIO_t::CloseFile()
{
	int stat;
	
	if(!m_open)
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::cant_close_file_e, __FILE__, __LINE__, "close fail");
	}
	
	stat = fclose(m_file);
	
	if(stat == EOF)
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::cant_close_file_e, __FILE__, __LINE__, "close fail");
	}
	
	m_open = false;
	
	return ok_e;	 
}














