#ifndef __CHARADVANCE_H__
#define __CHARADVANCE_H__

#include <ConversionI.h>

class CharAdvance: ConversionI
{
public:
	explicit virtual CharAdvance(size_t _adv);
	virtual string Convert(const &string) = 0;
};

#endif // __CHARADVANCE_H__
