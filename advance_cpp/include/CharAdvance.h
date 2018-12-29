#ifndef __CHARADVANCE_H__
#define __CHARADVANCE_H__

#include "ConversionI.h"

class CharAdvance: public ConversionI
{
public:
	explicit CharAdvance(size_t _adv);
	virtual std::string Convert(const std::string& _str);

private:
	size_t m_adv;
};

#endif // __CHARADVANCE_H__
