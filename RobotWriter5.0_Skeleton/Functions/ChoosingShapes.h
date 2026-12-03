#ifndef CHOOSINGSHAPES_H //Protects the compiler from reincluded files 
#define CHOOSINGSHAPE_H

#include "OpeningReadingShapeFiles/OpeningReadingShapesFile.h" // Brings in the struct of the shapes which will be picked from 

int chooseShapes(struct Shapes *allShapes,int playerShape[2]); //Shapes are displayed and each player will pick shapes from the list 

#endif 