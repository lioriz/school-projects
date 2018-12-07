#include "string"

using namespace std;

class Book
{
    public:

        ~Book();
        Book(const string _title, const string _author, size_t _isbn);
        
        const string GetTitle() const;
        const string GetAuthor() const;
        size_t GetISBN() const;

    protected:

        
        const string SetTitle(const string _title);
        const string SetAuthor(const string _author);
        size_t SetISBN(size_t _isbn);

    private:
        
        Book();
        
        const string m_title;
        const string m_author;
        size_t m_ISBN;

};
