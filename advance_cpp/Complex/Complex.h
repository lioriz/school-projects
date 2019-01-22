#include <iostream>
#include <math.h>


template<class T>
class Complex
{
public:
	Complex(const T& real  = 0, const T& img  = 0);
	//Complex(const T& real, const T& img);
	//Complex(const T& real  = 0);
	
	const T& GetReal() const;
	const T& GetImg() const;
	
	const T& SetReal(const T& real);
	const T& Setimg(const T& img);
	
	Complex& operator++();
	Complex operator++(int);
	
	Complex& operator--();
	Complex operator--(int);
	
	Complex& operator+=(const Complex& comp);
	Complex& operator-=(const Complex& comp);
	Complex& operator*=(const Complex& comp);
	Complex& operator/=(const Complex& comp);
	
	double Abs() const;
	Complex Norm() const;

friend Complex<T> operator+(Complex<T> first, const Complex<T>& second)
{
	return first += second;
}

friend Complex<T> operator-(Complex<T> first, const Complex<T>& second)
{
	return first -= second;
}

friend Complex<T> operator*(Complex<T> first, const Complex<T>& second)
{
	return first *= second;
}

friend Complex<T> operator/(Complex<T> first, const Complex<T>& second)
{
	return first /= second;
}
	
private:
	T m_real;
	T m_img;
};
/*
template<class T>
Complex<T>::Complex(const T& real): m_real(real), m_img(0)
{
}

template<class T>
operator Complex<T>(T t)
{
	return Complex<T>(t);
}


template<class T>
Complex<T> operator+(Complex<T> first, const Complex<T>& second)
{
	return first += second;
}

template<class T>
Complex<T> operator-(Complex<T> first, const Complex<T>& second)
{
	return first -= second;
}

template<class T>
Complex<T> operator*(Complex<T> first, const Complex<T>& second)
{
	return first *= second;
}

template<class T>
Complex<T> operator/(Complex<T> first, const Complex<T>& second)
{
	return first /= second;
}
*/
template<class T>
Complex<T>::Complex(const T& real, const T& img)
: m_real(real)
, m_img(img)
{
}
	


template<class T>
const T& Complex<T>::GetReal() const
{
	return m_real;
}

template<class T>
const T& Complex<T>::GetImg() const
{
	return m_img;
}

template<class T>
const T& Complex<T>::SetReal(const T& real)
{
	m_real = real;
	return m_real;
}

template<class T>
const T& Complex<T>::Setimg(const T& img)
{
	m_img = img;
	return m_img;
}

template<class T>
Complex<T>& Complex<T>::operator++()
{
	++m_real;
	
	return *this;
}

template<class T>
Complex<T> Complex<T>::operator++(int)
{
	Complex<T> tmp = *this;
	
	++m_real;
	
	return tmp;
}

template<class T>
Complex<T>& Complex<T>::operator--()
{
	--m_real;
	
	return *this;
}


template<class T>
Complex<T> Complex<T>::operator--(int)
{
	Complex<T> tmp = *this;
	
	--m_real;
	
	return tmp;
}


template<class T>
Complex<T>& Complex<T>::operator+=(const Complex<T>& comp)
{
	m_real += comp.m_real;
	m_img += comp.m_img;
	return *this;
}

template<class T>
Complex<T>& Complex<T>::operator-=(const Complex<T>& comp)
{
	m_real -= comp.m_real;
	m_img -= comp.m_img;
	return *this;
}


template<class T>
Complex<T>& Complex<T>::operator*=(const Complex<T>& comp)
{
	T a = m_real, b = m_img, c = comp.m_real, d = comp.m_img; 

	m_real = a * c - b * d;
	m_img = b * c + a * d;
	
	return *this;
}


template<class T>
Complex<T>& Complex<T>::operator/=(const Complex<T>& comp)
{
	T a = m_real, b = m_img, c = comp.m_real, d = comp.m_img; 

	T e = c/(c * c + d * d);
	T f = -d/(c * c + d * d);

	m_real = a * e - b * f;
	m_img = b * e + a * f;
	
	return *this;
}

template<class T>
double Complex<T>::Abs() const
{
	return sqrt(m_real * m_real + m_img * m_img); 
}

template<class T>
Complex<T> Complex<T>::Norm() const
{
	Complex<T> tmp = *this;
	double abs = Abs();
	
	tmp.m_real /= abs;
	tmp.m_img /= abs;
	
	return tmp;
}

template<class T>
std::ostream& operator<<(std::ostream& _os, Complex<T>& comp)
{

    _os << comp.GetReal();
    
    if(comp.GetImg())
    {
		_os << " + " << comp.GetImg() << "i";
    }

    return _os;
} 












