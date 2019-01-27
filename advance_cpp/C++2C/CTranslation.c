#include <stdlib.h>
#include <stdio.h>

#include "cpp2c.h"

#define MAGIC 0xdeadbeaf

typedef int (*Func)(int);

/*******************************************************************
VIRTUAL TABLE
********************************************************************/
typedef struct
{
	unsigned long 	m_magic;
	Func* 			m_table;
	unsigned long	m_size;
	int				m_nHolders;
}VTable;

VTable* VTableCrate(VTable* table, unsigned long size)
{
	VTable* tmp;
	
	if(table && table->m_magic == MAGIC)
	{
		++table->m_nHolders;
		return table;
	}
	
	tmp = malloc(sizeof(VTable));
	if(!tmp)
	{
		return NULL;
	}
	
	tmp->m_table = malloc(sizeof(Func) * size);
	if(!tmp->m_table)
	{
		free(table);
		return NULL;
	}
	
	tmp->m_size = size;
	tmp->m_nHolders = 1;
	tmp->m_magic = MAGIC;
	
	table = tmp;
	
	return table;
}

void VTableAdd(VTable* table, Func func, int i)
{
	table->m_table[i] = func;
}

Func VTableGet(VTable* table, int i)
{
	if(i >= table->m_size)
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


/*******************************************************************
VT
********************************************************************/
VTable* shapeVTable = NULL;
VTable* circleVTable = NULL;
VTable* rectangleVTable = NULL;

/*******************************************************************
VTINIT
********************************************************************/
VTable* ShapeVTInit()
{
	if(!(shapeVTable = VTableCrate(shapeVTable, NUM_OF_FUNC)))
	{
		return NULL;
	}
	
	VTableAdd(shapeVTable, (Func)VShapeDraw,DRAW);
	VTableAdd(shapeVTable, (Func)VShapeDrawColor,DRAWCOLOR);
	VTableAdd(shapeVTable, (Func)VShapeScale,SCALE);
	VTableAdd(shapeVTable, (Func)VShapeScaleDouble,SCALEDOUBLE);
	VTableAdd(shapeVTable, (Func)VShapeArea,AREA);	
		
	return shapeVTable;
}
VTable* CircleVTInit()
{
	if(!(circleVTable = VTableCrate(circleVTable, NUM_OF_FUNC)))
	{
		return NULL;
	}
	
	VTableAdd(circleVTable, (Func)VCircleDraw,DRAW);
	VTableAdd(circleVTable, (Func)VShapeDrawColor,DRAWCOLOR);
	VTableAdd(circleVTable, (Func)VCircleScale,SCALE);
	VTableAdd(circleVTable, (Func)VCircleScaleDouble,SCALEDOUBLE);
	VTableAdd(circleVTable, (Func)VCircleArea,AREA);	
		
	return circleVTable;
}

VTable* RectangleVTInit()
{
	if(!(rectangleVTable = VTableCrate(rectangleVTable, NUM_OF_FUNC)))
	{
		return NULL;
	}
	
	VTableAdd(rectangleVTable, (Func)VRectangleDraw,DRAW);
	VTableAdd(rectangleVTable, (Func)VRectangleDrawColor,DRAWCOLOR);
	VTableAdd(rectangleVTable, (Func)VRectangleScale,SCALE);
	VTableAdd(rectangleVTable, (Func)VRectangleScaleDouble,SCALEDOUBLE);
	VTableAdd(rectangleVTable, (Func)VRectangleArea,AREA);
	
	return rectangleVTable;
}


/*******************************************************************
COLOR
********************************************************************/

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


struct Shape
{
	Scaleable scale;
	int m_id;
	
};

void shapeDraw(Shape* shape);

void ShapeCreate(Shape* shape) 
{
	shape->scale.VT = ShapeVTInit();
	
	shape->m_id = ++NumOfShapes;
	
	printf("Shape::Shape() - %d\n", shape->m_id);
}


void ShapeDestroy(Shape* shape) 
{
	VShapeDraw(shape);
	--NumOfShapes; 
	printf("Shape::~Shape - %d\n", shape->m_id);
}

void ShapeCopy(Shape* shape, const Shape* other) 
{
	shape->scale = other->scale;
	shape->m_id = ++NumOfShapes;
	
	printf("Shape::Shape(Shape&) - %d from - %d\n", shape->m_id, other->m_id);
}

void ShapeDraw(Shape* shape) 
{
	void(*drawFunc)(Shape* shape);
	
	drawFunc = ( void(*)(Shape* shape) ) VTableGet(shape->scale.VT, DRAW);
	
	drawFunc(shape);
}

void VShapeDraw(Shape* shape)  
{
	printf("Shape::draw() - %d\n", shape->m_id);		
}

void drawColor(Shape* shape, ColorEnum c) 
{
	void(*drawColorFunc)(Shape* shape, ColorEnum c);
	
	drawColorFunc = ( void(*)(Shape* shape, ColorEnum c) ) VTableGet(shape->scale.VT, DRAWCOLOR);
	
	drawColorFunc(shape, c);
}

void VShapeDrawColor(Shape* shape, ColorEnum c)  
{
	printf("Shape::draw(c) - %d\n", shape->m_id);
	setColor(c);
	ShapeDraw(shape);
	setColor(DEFAULT);
}

void ShapeScaleDouble(Shape* shape, double f) 
{ 
	void(*ShapeScaleDoubleFunc)(double f);
	
	ShapeScaleDoubleFunc = ( void(*)(double f) ) VTableGet(shape->scale.VT, SCALEDOUBLE);
	
	ShapeScaleDoubleFunc(f);
}

void VShapeScaleDouble(Shape* shape, double f) 
{ 
	printf("Shape::scale(%f)\n", f);
}

void ShapeScale(Shape* shape) 
{ 
	void(*ShapeScaleDoubleFunc)(void);
	
	ShapeScaleDoubleFunc = ( void(*)(void) ) VTableGet(shape->scale.VT, SCALE);
	
	ShapeScaleDoubleFunc();
}


void VShapeScale(Shape* shape) 
{ 
	double f = 1;
	printf("Shape::scale(%f)\n", f);
}

double ShapeArea(Shape* shape) 
{ 
	double(*ShapeAreaFunc)(Shape*);
	
	ShapeAreaFunc = ( double(*)(Shape*) ) VTableGet(shape->scale.VT, AREA);
	
	return ShapeAreaFunc(shape); 
}

double VShapeArea(Shape* shape) 
{ 
	return -1; 
}

void printInventory() 
{
	printf("Shape::printInventory - %d\n", NumOfShapes);
}

/*
private:
	Shape& operator=(const Shape &); // disabled, no implementation provided
*/



/*******************************************************************
CIRCLE
********************************************************************/

typedef struct  
{	
	Shape 	m_shape; 
	double 	m_radius;
}Circle;


void CircleCreate(Circle* circle) 
{ 
	ShapeCreate((Shape*)circle);
	
	circle->m_shape.scale.VT = CircleVTInit();

	circle->m_radius = 1;
	
	printf("Circle::Circle() - %d, r:%f\n", circle->m_shape.m_id, circle->m_radius); 
}

void CircleCreateDouble(Circle* circle, double r) 
{ 
	ShapeCreate((Shape*)circle);
	
	circle->m_shape.scale.VT = CircleVTInit();

	circle->m_radius = r;
	
	printf("Circle::Circle(double) - %d, r:%f\n", circle->m_shape.m_id, circle->m_radius);
}

void CircleCopy(Circle* circle, const Circle* other)
{ 
	ShapeCopy((Shape*)circle, (Shape*)other);
	circle->m_radius = other->m_radius; 
	printf("Circle::Circle(Circle&) - %d, r:%f\n", circle->m_shape.m_id, circle->m_radius);
}

void CircleDestroy(Circle* circle) 
{ 
	printf("Circle::~Circle() - %d, r:%f\n", circle->m_shape.m_id, circle->m_radius); 
	ShapeDestroy((Shape*)circle);
}

void VCircleDraw(Shape* shape) 
{ 
	Circle* circle = (Circle*)shape;
	printf("Circle::draw()  - %d, r:%f\n", circle->m_shape.m_id, circle->m_radius);
}


void VCircleScaleDouble(Shape* shape, double f) 
{
	Circle* circle = (Circle*)shape;
	printf("Circle::scale(%f)\n", f);
	circle->m_radius *= f;
}

void VCircleScale(Shape* shape) 
{
	Circle* circle = (Circle*)shape;
	double f = 1;
	printf("Circle::scale(%f)\n", f);
	circle->m_radius *= f;
}

double VCircleArea(Shape* shape)
{
	Circle* circle = (Circle*)shape;
	return circle->m_radius * circle->m_radius * 3.1415;	
}

double radius(Circle* circle) 
{ 
	printf("Circle::draw()  - %d, r:%f\n", circle->m_shape.m_id, circle->m_radius);
	return circle->m_radius;
}

/*******************************************************************
RECTANGLE
********************************************************************/
typedef struct  
{
	Shape m_shape;
	double m_a;
	double m_b;
}Rectangle;

void RectangleCreate(Rectangle* rec) 
{ 
	ShapeCreate((Shape*)rec);
	
	rec->m_shape.scale.VT = RectangleVTInit();
	
	rec->m_a = 1; 
	rec->m_b = 1;
	
	printf("Rectangle::Rectangle() - %d, [%.0f, %.0f]\n", rec->m_shape.m_id, rec->m_a, rec->m_b);
}

void RectangleCreateInt(Rectangle*  rec, int a) 
{ 
	ShapeCreate((Shape*)rec);
	
	rec->m_shape.scale.VT = RectangleVTInit();
	
	rec->m_a = a; 
	rec->m_b = a;
	
	printf("Rectangle::Rectangle(int) - %d, [%.0f, %.0f]\n", rec->m_shape.m_id, rec->m_a, rec->m_b);
}

void RectangleCreateIntInt(Rectangle*  rec, int a, int b) 
{ 
	ShapeCreate((Shape*)rec);
	
	rec->m_shape.scale.VT = RectangleVTInit();
	
	rec->m_a = a; 
	rec->m_b = b;
	
	printf("Rectangle::Rectangle(int, int) - %d, [%.0f, %.0f]\n", rec->m_shape.m_id, rec->m_a, rec->m_b);
}

void RectangleCopy(Rectangle* rec, const Rectangle* other)
{ 
	ShapeCopy((Shape*)rec, (Shape*)other);
	
	rec->m_shape.scale.VT = RectangleVTInit();
	
	rec->m_a = other->m_a; 
	rec->m_b = other->m_b;
	
	printf("Rectangle::Rectangle(Rectangle&) - %d, a:%.0f/%.0f\n", rec->m_shape.m_id, rec->m_a, rec->m_b);
}

void RectangleDestroy(Rectangle* rec) 
{ 
	printf("Rectangle::~Rectangle() - %d, [%.0f, %.0f]\n", rec->m_shape.m_id, rec->m_a, rec->m_b);
	ShapeDestroy((Shape*)rec);
}

void VRectangleDraw(Shape* shape)  
{ 
	Rectangle* rec = (Rectangle*) shape;
	printf("Rectangle::draw()  - %d, [%.0f, %.0f]\n", rec->m_shape.m_id, rec->m_a, rec->m_b);
}

void VRectangleDrawColor(Shape* shape, ColorEnum c) 
{
	Rectangle* rec = (Rectangle*) shape;
	printf("Rectangle::draw(%d)  - %d, [%.0f, %.0f]\n", c, rec->m_shape.m_id, rec->m_a, rec->m_b);
}

void VRectangleScale(Shape* shape)
{
	Rectangle* rec = (Rectangle*) shape;
	double f = 1;
	printf("Rectangle::scale(%f)\n", f);
	rec->m_a *= f;
	rec->m_b *= f;
}


void VRectangleScaleDouble(Shape* shape, double f)
{
	Rectangle* rec = (Rectangle*) shape;
	printf("Rectangle::scale(%f)\n", f);
	rec->m_a *= f;
	rec->m_b *= f;
}

double VRectangleArea(Shape* shape)
{
	Rectangle* rec = (Rectangle*) shape;
	return rec->m_a * rec->m_b;
}

/*******************************************************************
REPORT
********************************************************************/
void report(Shape* s) 
{
	puts("-----report-----");
	ShapeDraw(s); 
	printInventory();
	puts("-----report-----");
}

/*******************************************************************
DRAW
********************************************************************/
void draw(Shape* obj) { 
	static Circle unit;
	static int wasInit = 0;
	puts("-----draw(Shape&)-----");
	ShapeScale(obj);
	ShapeDraw(obj);
	
	if(!wasInit)
	{
		wasInit = 1;
		CircleCreateDouble(&unit, 4); 
	}
	
 	puts("-----draw(Shape&)-----");
}

/*******************************************************************
DRAW_CIRCLE
********************************************************************/
void drawCircle(Circle* c) { 
	Circle cc;
	static Circle unit;
	static int wasInit = 0;
	
	CircleCopy(&cc, c);
	
	puts("-----draw(Circle)-----");

    if(VCircleArea((Shape*)&cc) > 3.14)
    {
		if(!wasInit)
		{
			wasInit = 1;
			CircleCreateDouble(&unit, 1); 
		}
		VCircleDraw((Shape*)&unit);
	    VCircleScaleDouble((Shape*)&unit, 3);
    }
    
	VCircleDraw((Shape*)&cc); 
	puts("-----draw(Circle)-----");
	CircleDestroy(&cc);
}

/*******************************************************************
DOOBJARRAY
********************************************************************/
void doObjArray()
{
	Circle circle0, circle9;
	Rectangle rec;
	int i;
	Shape objects[3];
	
	CircleCreate(&circle0);
	ShapeCopy(objects, (Shape*)&circle0);
	CircleDestroy(&circle0);
	
	
	RectangleCreateInt(&rec, 4);
	ShapeCopy(objects + 1, (Shape*)&rec);
	RectangleDestroy(&rec);
	
	CircleCreateDouble(&circle9, 9);
	ShapeCopy(objects + 2, (Shape*)&circle9);
	CircleDestroy(&circle9);

    for(i = 0; i < 3; ++i)
    {   
		VShapeDraw(&objects[i]);
	}
	
	ShapeDestroy(objects + 2);
	ShapeDestroy(objects + 1);
	ShapeDestroy(objects);	
}

/*******************************************************************
DISAPPEAR
********************************************************************/
void disappear() 
{
	Circle defaultCircle;
	puts("-----disappear-----");

	CircleCreate(&defaultCircle);

	puts("-----disappear-----");
}

/*******************************************************************
TEMPLATE DIFFWHENDOUBLED
********************************************************************/
double diffWhenDoubled(Shape* shape)
{
	double a0, a1;
	a0 = ShapeArea(shape);
	ShapeScaleDouble(shape, 2);
	a1 = ShapeArea(shape);
	return a1 - a0;
}


/*******************************************************************
DOPOINTERARRAY
********************************************************************/
void doPointerArray()
{
	Circle circle0;
	Rectangle rec3;
	Circle circle4;
	Shape *array[3];
	int i;
	
	array[0] = (Shape*)&circle0;
	array[1] = (Shape*)&rec3;
	array[2] = (Shape*)&circle4;

	puts("-----doPointerArray-----");

	CircleCreate(&circle0);
	RectangleCreateInt(&rec3, 3);
	CircleCreateDouble(&circle4, 4);


    for(i = 0; i < 3; ++i)
    { 
		ShapeScale(array[i]);
		ShapeDraw(array[i]);
	}

	printf("area: %f\n", diffWhenDoubled(array[2]));
/*
    for(i = 0; i < 3; ++i) 
    { 
		delete array[i]; 
		array[i] = 0; 
	}
*/
	CircleDestroy(&circle0);
	RectangleDestroy(&rec3);
	CircleDestroy(&circle4);

	puts("-----doPointerArray-----");
}

void dispose(Rectangle** p, int num)
{
  int i;
  
  for(i = 0 ; i < num ; ++i)
  {
  	RectangleDestroy(p[i]);
  	free(p[i]);
  }
}


typedef struct  
{
	char m_emp;
}Empty;

void EmptyCreate(Empty* emp) 
{ 
	int id = 0;
	printf("Empty::Empty(%d)\n", id); 
}


void EmptyCreateInt(Empty* emp, int id) 
{ 
	printf("Empty::Empty(%d)\n", id); 
}
   
   
void EmptyDestroy(Empty* emp) 
{ 
	puts("Empty::~Empty()");
}	

typedef struct  
{
	Empty m_emp;
	int m_i;
}EmptyEmpty;

void EmptyEmptyCreate(EmptyEmpty* emp, int id)
{
		 emp->m_i = id;
		 printf("EmptyEmpty::EmptyEmpty(%d)\n", emp->m_i); 
}

void EmptyEmptyDestroy(EmptyEmpty* emp)
{
		 EmptyDestroy(&emp->m_emp); 
}


typedef struct  
{
	Empty e1;
	Empty e2;
	EmptyEmpty ee;
}EmptyBag;

void EmptyBagCreate(EmptyBag* emp) 
{
		EmptyCreateInt(&emp->e2, 2);
		EmptyCreateInt(&emp->e2, 1);
		EmptyEmptyCreate(&emp->ee, 2);
		puts("EmptyBag::EmptyBag()");
}

void EmptyBagDestroy(EmptyBag* emp)
{
		puts("EmptyBag::~EmptyBag");
		EmptyEmptyDestroy(&emp->ee);
		EmptyDestroy(&emp->e2);
		EmptyDestroy(&emp->e1);
}	



/*******************************************************************
MAIN
********************************************************************/
int main(int argc, char **argv, char **envp)
{	
	Circle c, c2;
	Rectangle s;
	Circle olympics[5];
	Rectangle *fourRectangles[4];
	int i;
	EmptyBag eb;
	
	printf("---------------Start----------------\n");
    
    CircleCreate(&c);
	RectangleCreateInt(&s, 4);

	printf("0.-------------------------------\n");		
	drawCircle(&c);

	printf("+..............\n");		
	drawCircle(&c);

	printf("+..............\n");		
    draw((Shape*)&s);

	printf("+..............\n");		
	report((Shape*)&c);

	printf("1.-------------------------------\n");	
	
    doPointerArray();

	printf("2.-------------------------------\n");

    doObjArray();

	printf("3.-------------------------------\n");

    printInventory();
    CircleCopy(&c2, &c);
    printInventory();

	printf("4.-------------------------------\n");
   
    for(i = 0 ; i < 5 ; ++i)
    {
    	CircleCreate(&olympics[i]);	
    }

	printf("olympic diff %f\n", diffWhenDoubled((Shape*)&olympics[1]));

	printf("5.-------------------------------\n");

    for(i = 0 ; i < 4 ; ++i)
    {
		fourRectangles[i] = malloc(sizeof(Rectangle));
		RectangleCreate(fourRectangles[i]);
    }
    dispose(fourRectangles, 4);

	printf("6.-------------------------------\n");
	EmptyBagCreate(&eb);
	printf("Empty things are: %lu %lu %lu", sizeof(Empty), sizeof(EmptyEmpty), sizeof(EmptyBag) );
	
	printf("7.-------------------------------\n");
	disappear();	

	printf("---------------END----------------\n");
	
	EmptyBagDestroy(&eb);
	for(i = 4 ; i >= 0 ; --i)
    {
    	CircleDestroy(&olympics[i]);	
    }
	CircleDestroy(&c2);
	RectangleDestroy(&s);
	CircleDestroy(&c);
	
    return 0;
}




















