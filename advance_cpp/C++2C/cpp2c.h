#ifndef __CPP2C_H__
#define __CPP2C_H__

typedef struct Shape Shape;

typedef enum
{
	DRAW = 0,
	DRAWCOLOR,
	SCALE,
	SCALEDOUBLE,
	AREA,
	NUM_OF_FUNC
}FUNCTION;

typedef enum
{ 
	RED = 0, 
	GREEN, 
	DEFAULT 
}ColorEnum;


void VShapeDraw(Shape* shape);  
void VShapeDrawColor(Shape* shape, ColorEnum c);  
void VShapeScaleDouble(Shape* shape, double f); 
void VShapeScale(Shape* shape); 
double VShapeArea(Shape* shape); 

void VCircleDraw(Shape* shape);
/*void VShapeDrawColor(Shape* shape, ColorEnum c);*/ 
void VCircleScaleDouble(Shape* shape, double f);
void VCircleScale(Shape* shape);
double VCircleArea(Shape* shape);

void VRectangleDraw(Shape* shape);
void VRectangleDrawColor(Shape* shape, ColorEnum c);
void VRectangleScale(Shape* shape);
void VRectangleScaleDouble(Shape* shape, double f);
double VRectangleArea(Shape* shape);

#endif /*__CPP2C_H__*/
