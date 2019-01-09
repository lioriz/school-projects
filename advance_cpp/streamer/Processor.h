#ifndef __PROCESSOR_H__
#define __PROCESSOR_H__

#include <string>

class Processor
{
	public:
		virtual ~Processor() = 0;
		Processor();
		void virtual Process(const std::string& _str) = 0;
};


#endif // __PROCESSOR_H__

