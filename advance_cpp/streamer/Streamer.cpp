#include "Streamer.h"

Streamer::Streamer(istream& _stream, Processor& _pro): m_stream(_stream), m_pro(_pro) 
{
}

		
void Streamer::load(std::string& buff) 
{
	std::getline(m_stream, buff);
	
	while(!m_stream.fail())
	{
		m_pro.Process(buff);
		
		std::getline(m_stream, buff);
	}
}
		
//		istream     m_stream;
