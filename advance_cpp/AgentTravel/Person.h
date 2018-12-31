#ifndef __PERSON_H__
#define __PERSON_H__

#include <string>

class Person
{
public:
	~Person();
	Person(const std::string& name, const std::string& add);
	SetRole(IRole* role);
	
private:
	std::string m_name;
	std::string m_addres;
	IRole* m_role;
};

#endif // __PERSON_H__

