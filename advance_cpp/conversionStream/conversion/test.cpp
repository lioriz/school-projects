#include <stdio.h>
#include <iostream>

#include "mu_test.h" 
#include "WordConversion.h"
#include "CharAdvance.h"
#include "CharConversion.h"
#include "Lower.h"
#include "Upper.h"
#include "ConvContainer.h"

UNIT(WORDCONVERSION)

    WordConversion wConv("AA", "");
    WordConversion wConv1("AA", "cc");
    WordConversion wConv2("AA", "cccccccc");
    
    std::string str;
    
    str = wConv.Convert("ccc");
    ASSERT_THAT(str == "ccc"); 
    
    str = wConv.Convert("AA");
    ASSERT_THAT(str == " "); 
    
    str = wConv.Convert("AAAA");
    ASSERT_THAT(str == "  ");
    
    str = wConv1.Convert("AAAA");
    ASSERT_THAT(str == "cccc");
    
    str = wConv2.Convert("AAAA");
    ASSERT_THAT(str == "cccccccccccccccc");
    
    str = wConv.Convert("cAAc");
    ASSERT_THAT(str == "c c");
    
    str = wConv.Convert("AA AA A A AA ");
    ASSERT_THAT(str == "    A A   ");  

END_UNIT

UNIT(CHARADVANCE)
	
	CharAdvance conv(1);
	
	std::string str;
    
    str = conv.Convert("abc");
    ASSERT_THAT(str == "bcd");
    
    str = conv.Convert("a b c ");
    ASSERT_THAT(str == "b c d "); 
    
END_UNIT

UNIT(CHARCONVERSION)

	CharConversion conv('a', 'b');
	
	std::string str;
    
    str = conv.Convert("abc");
    ASSERT_THAT(str == "bbc");
    
    str = conv.Convert("a b c a ");
    ASSERT_THAT(str == "b b c b ");

END_UNIT

UNIT(LOWER)

	Lower conv;
	
	std::string str;
    
    str = conv.Convert("aBc");
    ASSERT_THAT(str == "abc");
    
    str = conv.Convert("a B c D ");
    ASSERT_THAT(str == "a b c d ");

END_UNIT

UNIT(UPPER)

	Upper conv;
	
	std::string str;
    
    str = conv.Convert("aBc");
    ASSERT_THAT(str == "ABC");
    
    str = conv.Convert("a B c D ");
    ASSERT_THAT(str == "A B C D ");

END_UNIT

UNIT(CONVCONTAINER)

	CharConversion* conv1 = new CharConversion('A', 'B');
	Upper* conv2 = new Upper;
	WordConversion* wConv = new WordConversion("BB", " SUCCESS! ");
	ConvContainer cont;
	std::string str;
	
	cont.AddConvertor(conv1);
    
    str = cont.Convert("A B C A ");
    ASSERT_THAT(str == "B B C B ");

	cont.AddConvertor(conv2);
	
	str = cont.Convert("a b c a ");
    ASSERT_THAT(str == "B B C B ");


	cont.AddConvertor(wConv);
	
	str = cont.Convert(" testaa@@aa");
	std::cout << str << std::endl;
    ASSERT_THAT(str == " TEST SUCCESS! @@ SUCCESS! ");
    
END_UNIT

TEST_SUITE(start test)
	
	TEST(WORDCONVERSION)
	TEST(CHARADVANCE)
	TEST(CHARCONVERSION)
	TEST(LOWER)
	TEST(UPPER)
	TEST(CONVCONTAINER)

END_SUITE
