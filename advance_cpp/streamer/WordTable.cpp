#include <fstream>

#include "Streamer.h"
#include "FreqProcessor.h"
#include "Tokenizer.h"     


int main()
{
	std::ifstream file("file.txt", std::ifstream::in);
	if(file.fail())
	{
		return -1;
	}
	
	std::string buff, delimiters(" \t\n,./!-_()[]{}\"\\0123456789");
	Tokenizer tok(delimiters);
	FreqProcessor pro(tok);
	Streamer stream(file, pro);
	
	stream.load(buff);
	
	pro.printBest(10);	
	
	return 0;
}

