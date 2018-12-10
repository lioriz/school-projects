#include <stddef.h>


template <class T, class TC> 
class tContainer_t
{
	typedef typename TC::iterator iter_t;
    
    public:

        ~tContainer_t() {}
        tContainer_t() {}
        
        bool Empty() const;
        size_t Size() const;
        void PushBack(const T& _element);
        const T& Begin() const;
        const T& End() const;
		const T* Find(const T& _element) const;         
    	const T* Remove(const T& _element);
    	void RemoveAll();
    	void RemoveNDelete(const T& _element);
    	void RemoveNDeleteAll();
    	
    	T& operator[](size_t _n);
    	const T& operator[](size_t _n) const;     

    private:

        TC container;
        
        tContainer_t(tContainer_t& _conteiner);

};



