#ifndef __EVENT_H__
#define __EVENT_H__

#include "EventKey.h"
#include <string>

class Event
{
public:
	inline const std::string& GetTime() 	const;
	inline const std::string& GetData() 	const;
	inline const EventKey&    GetKey()  	const;
	
	inline void SetTime(const std::string& time);
	inline void SetData(const std::string& data);
	inline void SetKey(const EventKey& key);

	bool operator==(const Event& event) const;
	
	void Print();

private:
    std::string     m_time;
    std::string     m_data;
	EventKey    	m_key;
};

const std::string& Event::GetTime() const
{
	return m_time;
}

const std::string& Event::GetData() const
{
	return m_data;
}

const EventKey& Event::GetKey() const
{
	return m_key;
}

void Event::SetTime(const std::string& time)
{
	m_time = time;
}

void Event::SetData(const std::string& data)
{
	m_data = data;
}

void Event::SetKey(const EventKey& key)
{
	m_key = key;
}







#endif // __EVENT_H__
