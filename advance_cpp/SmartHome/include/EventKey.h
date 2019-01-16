#ifndef __EVENTKEY_H__
#define __EVENTKEY_H__

#include <string>

class EventKey
{
public:
	EventKey(){}
	EventKey(const std::string& type, const std::string& floor, const std::string& room);
	
	bool operator<(const EventKey& event) const;
	bool operator==(const EventKey& event) const;
	bool operator!=(const EventKey& event) const;
	
	inline const std::string& GetType() 	const;
	inline const std::string& GetFloor() 	const;
	inline const std::string& GetRoom() 	const;
	
	inline void SetType(const std::string& type);
	inline void SetFloor(const std::string& floor);
	inline void SetRoom(const std::string& room);
	
	void Print();
	
private:
    std::string  m_type;
    std::string  m_floor;
    std::string  m_room;
};

const std::string& EventKey::GetType() const
{
	return m_type;
}

const std::string& EventKey::GetFloor() const
{
	return m_floor;
}
const std::string& EventKey::GetRoom() const
{
	return m_room;
}

void EventKey::SetType(const std::string& type)
{
	m_type = type;
}

void EventKey::SetFloor(const std::string& floor)
{
	m_floor = floor;
}

void EventKey::SetRoom(const std::string& room)
{
	m_room = room;
}





#endif // __EVENTKEY_H__
