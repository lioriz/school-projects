#include "virtIO_t.h"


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
	m_stat = ok_e;

}

/*******************
Constractor from 
********************/
virtIO_t::virtIO_t(string _path, string _mode)
{
	m_open = false;
	m_len = 0;
	m_path = _path;
	m_mode = _mode;
	m_stat = ok_e;
}

/*******************
SetPosition
********************/
FileStatus virtIO_t::SetPosition(size_t _pos)
{
	int stat;
	size_t position;
	
	stat = fseek(m_file, _pos, SEEK_SET);
	
	if(stat != 0)
	{
		m_stat = bad_access_e;
		
		return bad_access_e;
	}
	
	position = ftell(m_file);
	
	if(position > m_len)
	{
		m_len = position;
	}
	
	m_stat = ok_e;
		
	return ok_e;
}

/*******************
SetPath
********************/
bool virtIO_t::SetPath(const string& _path)
{
	if(m_path == "")
	{
		m_path = _path;
		
		return true;
	}	
	
	return false;
}

/*******************
SetMode
********************/
bool virtIO_t::SetMode(const string& _mode)
{
	if(m_mode == "")
	{
		m_mode = _mode;
		
		return true;
	}	
	
	return false;
}

/*******************
OpenFile
********************/
FileStatus virtIO_t::OpenFile()
{
	FILE* filetmp;
	
	if(m_path == "" || m_mode == "")
	{
		m_mode = cant_open_file_e;
		
		return cant_open_file_e;	
	}
	
	filetmp = fopen(m_path.c_str(), m_mode.c_str());
	
	if(filetmp == NULL)
	{
		m_mode = cant_open_file_e;
		
		return cant_open_file_e;
	}
	
	m_mode = ok_e;
	
	m_open = true;
	
	m_file = filetmp;
	
	return ok_e;	 
}

/*******************
CloseFile
********************/
FileStatus virtIO_t::CloseFile()
{
	int stat;
	
	if(!m_open)
	{
		m_mode = cant_close_file_e;
		
		return cant_close_file_e;
	}
	
	stat = fclose(m_file);
	
	if(stat == EOF)
	{
		m_mode = cant_close_file_e;
		
		return cant_close_file_e;
	}
	
	m_mode = ok_e;
	
	m_open = false;
	
	return ok_e;	 
}














