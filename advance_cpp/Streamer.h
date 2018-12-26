#ifndef __STREAMER_H__
#define __STREAMER_H__

#include <istream>
#include <string> 

using namespace std;

class Streamer
{
	public:
		
		virtual ~Streamer() {}
		Streamer(istream _stream);
		
		virtual string load() const;
		
	private:
	
		istream&     m_stream;
};

#endif // __STREAMER_H__

