#ifndef __Pred_H__
#define __Pred_H__

template <class T>
class Pred
{
	public:
	
		~Pred() {}
		Pred(const T& _compareTo);
		bool operator()(const T* _compare) const;
	
	private:
	
		T compareTo;
};


template <class T>
Pred<T>::Pred(const T& _compareTo)
{
	compareTo = _compareTo;
}

template <class T>
bool Pred<T>::operator()(const T* _compare) const
{
	return (compareTo == *_compare);
}

#endif /*__Pred_H__*/
