#ifndef __STREAMER_H__
#define __STREAMER_H__

#include <istream>
#include <string> 
#include "Processor.h"

using namespace std;

class Streamer
{
	public:
		
		Streamer(istream& _stream, Processor& _pro);
		
		void load(std::string& buff);
		
	private:
	
		istream&    m_stream;
		Processor&	m_pro;
};

#endif // __STREAMER_H__

