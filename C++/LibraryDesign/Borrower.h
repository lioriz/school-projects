#include "string"

using namespace std;

class Borrower
{
    public:

        Borrower(string _name, string _phone, size_t _id);

        string GetName();
        string GetPhone();
        string GetId();


    protected:

        ~Borrower();

        string SetName(string _name);
        string SetPhone(string _phone);
        string SetId(string _id);

    private:

        Borrower();
        
        string m_name;
        string m_phone;
        size_t m_id;
};