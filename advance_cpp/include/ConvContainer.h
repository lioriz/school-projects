#ifndef __CONVCONTAINER_H__
#define __CONVCONTAINER_H__

#include <vector>

#include "ConversionI.h"

class ConvContainer: public ConversionI
{
public:
	virtual ~ConvContainer(); // delete the convectors in the vector.
	virtual std::string Convert(const std::string& _str);
	virtual void Add(ConversionI* conver); // convector must be asined on heap
	virtual void PushBack(ConversionI* conver); // convector must be asined on heap
	
private:
	std::vector<ConversionI*> m_container;
};

#endif // __CONVCONTAINER_H__
