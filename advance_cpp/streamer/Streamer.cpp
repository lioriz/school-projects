#include "Streamer.h"

Streamer::Streamer(const istream& _stream, const Processor& _pro): m_stream(_stream), m_pro(_pro) 
{
}

		
std::string Streamer::load() const;
		
//		istream     m_stream;
