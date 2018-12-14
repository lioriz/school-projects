#include <string>

using namespace std;

class Tokener
{
	public:
		
		~Tokener() {}
		Tokener(const string& _delimiter = "") {m_delimiter = _delimiter; m_startPos = 0; m_endPos = 0;}
		const string& TokenerStart(const string& _line);
		const string& TokenerNextWord();
	
	private:
	
		string m_delimiter;
		string m_line;
		string::size_type m_startPos;
		string::size_type m_endPos;
	
}
