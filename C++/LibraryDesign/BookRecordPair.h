#include "string"
#include "vector"
#include "Book.h"
#include "BookRecord.h"

using namespace std;

class BookRecordPair: public Book, public BookRecord 
{
    public:

        BookRecordPair(const Book& _book, size_t _nCopies);

        const Book& GetBook() const;
        BookRecord& GetBookRecord() const;

    protected:

        ~BookRecordPair();

        const Book& SetBook(const Book& _book);
        BookRecord& SetBookRecord(const BookRecord& _record);

    private:
        
        BookRecordPair();

        const Book& m_book;
        BookRecord& m_record;
};
