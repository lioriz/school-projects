#include <stdlib.h>
#include <stdio.h>

#define MAGIC 0xdeadbeaf
#define BLOCK 32

typedef int (*Func)(int);


/*******************************************************************
VIRTUAL TABLE
********************************************************************/
typedef struct
{
	unsigned long 	m_magic;
	Func* 			m_table;
	int				m_nFunc;
	unsigned long	m_size;
	int				m_nHolders;
}VTable;

VTable* VTableCrate(VTable* table)
{
	VTable* tmp;
	
	if(table->m_magic == MAGIC)
	{
		++table->m_nHolders;
		return table;
	}
	
	tmp = malloc(sizeof(VTable));
	if(!tmp)
	{
		return NULL;
	}
	
	tmp->m_table = malloc(sizeof(Func) * BLOCK);
	if(!tmp->m_table)
	{
		free(table);
		return NULL;
	}
	
	tmp->m_size = BLOCK;
	tmp->m_nFunc = 0;
	tmp->m_nHolders = 1;
	tmp->m_magic = MAGIC;
	
	table = tmp;
	
	return table;
}

VTable* Reallocate(VTable* table)
{
	VTable* tmp;
	
	tmp = realloc(table->m_table, table->m_size + BLOCK);
	if(!tmp)
	{
		return tmp;
	}
	
	table = tmp;
	table->m_size += BLOCK;
	
	return table;
}

int VTableAdd(VTable* table, Func func)
{
	VTable* tmp;
	
	if(table->m_nFunc == table->m_size)
	{
		tmp = Reallocate(table);
		if(!tmp)
		{
			return -1;
		}
		
		table = tmp;
	}
	
	table->m_table[table->m_nFunc] = func;
	++table->m_nFunc;
	
	return table->m_nFunc;
}

Func VTableGet(VTable* table, int i)
{
	if(i >= table->m_nFunc)
	{
		return NULL;
	}
	
	return table->m_table[i];
}

void VTableDestroy(VTable* table)
{
	if(--table->m_nHolders == 0)
	{
		table->m_magic = 0;
		free(table);
	}
}


VTable* shapeVTable;
VTable* circleVTble;
VTable* rectangleVTble;
/*******************************************************************
COLOR
********************************************************************/
typedef enum
{ 
	RED = 0, 
	GREEN, 
	DEFAULT 
}ColorEnum;

void setColor(ColorEnum color)
{		
	static const char * pallete[] = { "\x1B[31m", "\x1B[32m", "\033[0m" };
	puts(pallete[color]);
}

/*******************************************************************
SCALEABLE
********************************************************************/
typedef struct  
{
	VTable* VT;
}Scaleable;

/*virtual ~Scaleable() { }*/	
/*virtual void scale(double) = 0;*/

/*******************************************************************
SHAPE
********************************************************************/

static int NumOfShapes = 0;


typedef struct
{
	Scaleable
	 int m_id;
	
}Shape;


Shape() : m_id(++NumOfShapes) {
	std::printf("Shape::Shape() - %d\n", m_id); 
}

~Shape() 
{
	draw();
	--NumOfShapes; 
	std::printf("Shape::~Shape - %d\n", m_id);
}

Shape(const Shape& other) : m_id(++NumOfShapes) 
{
	std::printf("Shape::Shape(Shape&) - %d from - %d\n", m_id, other.m_id);
}

virtual void draw() const 
{
	std::printf("Shape::draw() - %d\n", m_id);		
}

virtual void draw(Color::ColorEnum c) const 
{
	std::printf("Shape::draw(c) - %d\n", m_id);
	Color::setColor(c);
	draw();
	Color::setColor(Color::DEFAULT);
}

virtual void scale(double f = 1) 
{ 
	std::printf("Shape::scale(%f)\n", f);
}

virtual double area() const 
{ 
	return -1; 
}

static void printInventory() 
{
	std::printf("Shape::printInventory - %d\n", NumOfShapes);
}

/*
private:
	Shape& operator=(const Shape &); // disabled, no implementation provided
*/

/*******************************************************************
MAIN
********************************************************************/
int main()
{
	
	return 0;
}










