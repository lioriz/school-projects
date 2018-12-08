#include "string"
#include <set>

using namespace std;

class Borrower
{
    public:

        Borrower(const string _name, const string _phone, size_t _id);

        const string GetName() const;
        const string GetPhone() const;
        const string GetId() const;


    protected:

        ~Borrower();

        const string SetName(const string _name);
        const string SetPhone(const string _phone);
        size_t SetId(size_t _id);

    private:

        Borrower();
        
        const string m_name;
        const string m_addres;
        const string m_phone;
        set<size_t> m_setISBn;
        size_t m_id;
};