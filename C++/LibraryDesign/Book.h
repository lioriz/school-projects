#include "string"

using namespace std;

class Book
{
    public:

        Book(string _title, string _author, size_t _isbn);
        
        string GetTitle();
        string GetAuthor();
        size_t GetISBN();

    protected:

        ~Book();
        
        string SetTitle(string _title);
        string SetAuthor(string _author);
        size_t SetISBN(size_t _isbn);

    private:
        
        Book();
        
        string m_title;
        string m_author;
        size_t m_ISBN;

};
