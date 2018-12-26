#include <fstream>

#include "Streamer.h"
#include "FreqProcessor.h"
#include "Tokenizer.h"     


int main()
{
	std::ifstream file("test.txt", std::ifstream::in);
	if(file.fail())
	{
		return -1;
	}
	
	std::string delimiters(" \t\n,./!-_");
	Tokenizer* tok = new Tokenizer(delimiters);
	FreqProcessor* pro = new FreqProcessor(tok);
	Streamer stream(file, pro);
	
	stream.load();
	
	pro.printBest(10);	
	
	
	delete tok;
	delete pro;
		
	
	return 0;
}

