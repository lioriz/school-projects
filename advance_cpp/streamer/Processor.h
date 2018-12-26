#ifndef __PROCESSOR_H__
#define __PROCESSOR_H__

class Processor
{
	public:
		virtual ~Processor() = 0;
		Processor();
		
		void virtual Process() = 0;
};


#endif // __PROCESSOR_H__

