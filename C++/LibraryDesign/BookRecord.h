#include "string"
#include <set>

using namespace std;

typedef enum
{
    
    RECORD_SUCCESS,
    RECORD_FULL,
    RECORD_EMPTY,
    RECORD_FAIL

} BookRecord_Stat;

class BookRecord
{
    friend BookRecord_Stat TakeBook(BookRecord& _bookRec, size_t m_id);
    friend BookRecord_Stat ReturnBook(BookRecord& _bookRec, size_t m_id);
    friend BookRecord_Stat AddAmountBook(BookRecord& _bookRec, size_t _nBooks);

    public:

        BookRecord(size_t _isbn, size_t _nCopies);

    protected:

        ~BookRecord();

    private:

    BookRecord();

    size_t m_ISBN;
    set<size_t> m_setBorrowersId;
    size_t m_nCopies;
    size_t m_available;
};