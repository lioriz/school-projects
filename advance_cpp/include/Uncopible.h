#ifndef __UNCOPIBLE_H__
#define __UNCOPIBLE_H__

class Uncopible
{
public:
	Uncopible() {};
private:
	Uncopible(const Uncopible& _copy);
	Uncopible operator=(const Uncopible& _copy);
};

#endif //__UNCOPIBLE_H__
