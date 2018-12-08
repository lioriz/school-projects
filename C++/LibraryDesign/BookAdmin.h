
#include "string"
#include "BookRecordPair.h"
#include <map>
#include <set>

using namespace std;

typedef enum
{
    
    BOOK_SUCCESS,
    BOOK_EXIST,
    BOOK_INVALID,
    BOOK_FAIL

} BookAdmin_Stat;

typedef enum
{
    
    TITLE,
    AUTHOR,
    SUBJECT

} BookSearch;


class BookAdmin: public BookRecordPair
{
    public:

        BookAdmin_Stat Add(const BookRecordPair& _book, const string _subject,size_t _nCopies);
        BookAdmin_Stat Remove(size_t _isbn);
        Borrower& Search(size_t _isbn) const;
        Book& Search(const string _name, BookSearch _searchBy) const;
        Book& Search(const string _title, BookSearch _searchBy) const;
        Book& Search(const string _subject, BookSearch _searchBy) const;
        FILE* Report(size_t _isbn) const;
        FILE* Report() const;

    private:

        set<size_t> m_bookByIsbn;
        map<const string, TitleIsbnPair> m_bookByTitle;
        map<const string, AuthorIsbnPair> m_bookByAuthor;
        map<const string, SubjectIsbnPair> m_bookBySubject; 

};



