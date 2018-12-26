#ifndef __STREAMER_H__
#define __STREAMER_H__

#include <istream>
#include <string> 

using namespace std;

class Streamer
{
	public:
		
		virtual ~Streamer();
		Streamer(const istream& _stream, const Processor& _pro);
		
		virtual string load() const;
		
	private:
	
		const istream&     	m_stream;
		const Processor&	m_pro;
};

#endif // __STREAMER_H__

