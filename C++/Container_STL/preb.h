#ifndef __PREB_H__
#define __PREB_H__

template <class T>
class Preb
{
	public:
	
		~Preb() {}
		Preb(T _compareTo);
		bool operator()(const T& _compare) const;
	
	private:
	
		T compareTo;
};


template <class T>
Preb<T>::Preb(T _compareTo)
{
	compareTo = _compareTo;
}

template <class T>
bool Preb<T>::operator()(const T& _compare) const
{
	if(compareTo == *_compare)
	{
		return true;
	}
	
	return false;;
}

#endif /*__PREB_H__*/
