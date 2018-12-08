#include "string"
#include "Borrower.h"
#include <map>

using namespace std;

typedef enum
{
    
    BORR_SUCCESS,
    BORR_EXIST,
    BORR_INVALID,
    BORR_FAIL

} BorrowerAdmin_Stat;

class BorrowerAdmin: public Borrower
{
    public:

        BorrowerAdmin_Stat Add(const string _name, const string _addres, const string _phone, size_t _id);
        BorrowerAdmin_Stat Remove(size_t _id);
        Borrower& Search(size_t _id) const;
        Borrower& Search(const string _name) const;
        FILE* Report() const;
        BorrowerAdmin_Stat BorrowBook(size_t _isbn);
        BorrowerAdmin_Stat ReturnBook(size_t _isbn);

    private:

        map<size_t, Borrower> m_borrowersById;
        map<const string, Borrower> m_borrowersByName; 

};
