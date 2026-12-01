//fianl
//Granouzis Solonounias Xristos 1636
#include <stdlib.h> 
#include <stdio.h>     // - Just for some ASCII messages
#include "gl/glut.h"   // - An interface and windows 
#include <iostream>
#include <cmath>

using namespace std;
#define WHITE 1
#define BLACK 2 
#define CYAN 3 
#define POLYGON 4
#define CLEAR 5 
#define EXIT 6 
#define PURPLE 7
#define PINK 8
#define ORANGE 9
#define YELLOW 10
#define LIGHTINGBLUE 11
#define POLYGONSELECT 12
#define MOVE 13
#define ROTATE 14
#define POINTANDEDIT 15

// global variables

float lred = 0.0; //colour code for lines
float lgreen = 0.0;
float lblue = 0.0;
float fred = 1.0;// colour code to fill
float fgreen = 1.0;
float fblue = 1.0;
int pressed;
double a = 0;
double b = 0;
bool mouseleftpressed = false;
bool PolygonPeak = false;
int Winw = 0;
int Winh = 0;
double Height, Width = 0;
double c = 0;
double d = 0;
double peaks[50][2];
double ArrPolygons[10][50][2];
int npolygon = 0;
bool clearScreen = true;
bool start = true;
bool inters = false;
int intercounter = 0;
bool cleartime = false;
float SColours[50][6];
int Npressed[10];
bool Selection = false;
bool insider = false;
int WhichPoly;
bool MoveSelection = false;
bool selectclicked = false;
bool HaveSelected = false;
double ac = 0;
double bd = 0;
bool RotateSelection = false;
bool calcangle = false;
bool pointeditSelection = false;
double p, q, k1, k2, l1, l2 = 0;
double angle = 0;
double oldx, oldy = 0;
double temp1,temp2=0;
bool Changexy=false;
int tempnumber=0;
double newx,newy=0;

bool onLine(double a1, double a2, double b1, double b2, double c1, double c2) //function that checks if it is on top of a line of the polygon
{
	// we take the coordinates and check if it is on top of the line
	if (c1 <= max(a1, b1)
		&& c1 >= min(a1, b1)
		&& (c2 <= max(a2, b2)
			&& c2 >= min(a2, b2)))
		return true;

	return false;
}

double direction(double a1, double a2, double b1, double b2, double c1, double c2) //synartisi poy elegxei tin fora tou polygon
{
	double val = (b2 - a2) * (c1 - b1)
		- (b1 - a1) * (c2 - b2);

	if (val == 0)

		// if one line is on top of the other
		return 0;

	else if (val < 0)

		// counter clock-wise
		return 2;

	// clock-wise
	return 1;
}

bool isIntersect(double a1, double a2, double b1, double b2, double c1, double c2, double d1, double d2) // function that checks if 2 lines are one on top of the other
{
	// we call 4 time the function,2 for point and 2 for line
	double dir1 = direction(a1, a2, b1, b2, c1, c2);
	double dir2 = direction(a1, a2, b1, b2, d1, d2);
	double dir3 = direction(c1, c2, d1, d2, a1, a2);
	double dir4 = direction(c1, c2, d1, d2, b1, b2);

	// true if it does, false if it doesn't 
	if (dir1 != dir2 && dir3 != dir4)
		return true;

	if (dir1 == 0 && onLine(a1, a2, b1, b2, c1, c2))
		return true;

	if (dir2 == 0 && onLine(a1, a2, b1, b2, d1, d2))
		return true;

	if (dir3 == 0 && onLine(c1, c2, d1, d2, a1, a2))
		return true;

	if (dir4 == 0 && onLine(c1, c2, d1, d2, b1, b2))
		return true;

	return false;
}

bool checkInside(double(*ArrPolygons)[50][2], int Npressed, int j, double a1, double b1) // synartisi poy elegxei ean to pontiki brisketai mesa sto polygon
{

	int count = 0;
	int i = 0;
	do {
		if (isIntersect(ArrPolygons[j][i][0], ArrPolygons[j][i][1], ArrPolygons[j][(i + 1) % Npressed][0], ArrPolygons[j][(i + 1) % Npressed][1], a1, b1, 9999, b1)) {

			if (direction(ArrPolygons[j][i][0], ArrPolygons[j][i][1], a1, b1, ArrPolygons[j][(i + 1) % Npressed][0], ArrPolygons[j][(i + 1) % Npressed][1]) == 0)
				return onLine(ArrPolygons[j][i][0], ArrPolygons[j][i][1], a1, b1, ArrPolygons[j][(i + 1) % Npressed][0], ArrPolygons[j][(i + 1) % Npressed][1]);
			count++;
		}
		i = (i + 1) % Npressed;
	} while (i != 0);

	return count & 1;
}

bool onSegment(double a1, double a2, double b1, double b2, double c1, double c2)// synartisi poy blepei ean einai mesa apo tin pleyra toy polygon to pontiki
{
	if (b1 <= max(a1, c1) && b1 >= min(a1, c1) &&
		b2 <= max(a2, c2) && b2 >= min(a2, c2))
		return true;

	return false;
}


double orientation(double a1, double a2, double b1, double b2, double c1, double c2)// synartisi poy elegxei tin kyrtotita tou polygon meso ton gonion
{
	double val = (b2 - a2) * (c1 - b1) - (b1 - a1) * (c2 - b2);

	if (val == 0) return 0;  

	return (val > 0) ? 1 : 2; 
}

// Returns true if the polygon is convex
bool doIntersect(double a1, double a2, double b1, double b2, double c1, double c2, double d1, double d2) 
{
	double o1 = orientation(a1, a2, b1, b2, c1, c2);
	double o2 = orientation(a1, a2, b1, b2, d1, d2);
	double o3 = orientation(c1, c2, d1, d2, a1, a2);
	double o4 = orientation(c1, c2, d1, d2, b1, b2);

	if (o1 != o2 && o3 != o4)
		return true;

	if (o1 == 0 && onSegment(a1, a2, c1, c2, b1, b2)) return true;

	if (o2 == 0 && onSegment(a1, a2, d1, d2, b1, b2)) return true;

	if (o3 == 0 && onSegment(c1, c2, a1, a2, d1, d2)) return true;

	if (o4 == 0 && onSegment(c1, c2, b1, b2, d1, d2)) return true;

	return false; 
}

//initialize array "peaks"
void initialize()
{
	for (int i = 0; i < 50; i++)
	{
		for (int j = 0; j < 2; j++)
		{
			peaks[i][j] = NULL;
		}
	}
}

//initialize array "ArrPolygons"
void initializeArr()
{
	for (int z = 0; z < 10; z++)
	{
		for (int i = 0; i < 50; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				ArrPolygons[z][i][j] = NULL;
			}
		}
	}
}

//initialize array Scolours
void initializeSC()
{
	for (int i = 0; i < 50; i++)
	{
		for (int j = 0; j < 6; j++)
		{
			SColours[i][j] = NULL;
		}
	}
}

//initialize array Npressed
void initializeNP()
{
	for (int i = 0; i < 10; i++)
	{
		Npressed[i] = 0;
	}
}

//check if enter has been pressed
void Keyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case 13:
		if (pressed > 3)
		{
			PolygonPeak = false;
			for (int i = 1; i < pressed - 2; i++)// checks if polygon is correct, otherwise is not rendered
			{
				inters = doIntersect(peaks[pressed - 1][0], peaks[pressed - 1][1], peaks[0][0], peaks[0][1], peaks[i][0], peaks[i][1], peaks[i + 1][0], peaks[i + 1][1]);
				if (inters == true)
				{
					intercounter = intercounter + 1;
				}
			}
			if (intercounter > 0)
			{
				initialize();
				pressed = 0;
				cleartime = true;
			}
			int orient = 0;
			int str1 = 0;
			int str2 = 0;
			for (int i = 0; i < pressed - 2; i++)
			{
				orient = orientation(peaks[i][0], peaks[i][1], peaks[(i + 1) % (pressed - 1)][0], peaks[(i + 1) % (pressed - 1)][1], peaks[(i + 2) % (pressed - 1)][0], peaks[(i + 2) % (pressed - 1)][1]);
				if (orient == 1)
				{
					str1 = str1 + 1;
				}
				else if (orient == 2)
				{
					str2 = str2 + 1;
				}
			}
			if (str1 > 0 && str2 > 0)
			{
				initialize();
				pressed = 0;
				cleartime = true;
			}
			glutPostRedisplay();//Render again
			break;
		}
	default: return;

	}
}
//Mouse fucntion to check if there are legal points
void Mouse(int button, int state, int x, int y)
{
	// Mouse cooordinates
	if (state == GLUT_DOWN && button == GLUT_LEFT_BUTTON && PolygonPeak == true)
	{
		mouseleftpressed = (state == GLUT_UP);
		a = x;
		b = Height - 1 - y;
		if (pressed > 3)//pressed>3 so we dont create a triangle and start the intersect
		{
			for (int i = 0; i < pressed - 2; i++)
			{
				inters = doIntersect(peaks[i][0], peaks[i][1], peaks[i + 1][0], peaks[i + 1][1], peaks[pressed - 1][0], peaks[pressed - 1][1], a, b);
				if (inters == true)
				{
					intercounter = intercounter + 1;
				}
			}
		}

		if (intercounter == 0)//intercounter = 0 means that the polygon is legal otherwise nothing happens
		{
			peaks[pressed][0] = a;
			peaks[pressed][1] = b;
			pressed++;
		}
		else
		{
			inters = false;
			intercounter = 0;
		}
		glutPostRedisplay();//redisplay window after checks
	}
	// if check to start polygon select
	if (state == GLUT_DOWN && button == GLUT_LEFT_BUTTON && Selection == true)
	{
		a = x;
		b = Height - 1 - y;
		selectclicked = true;
		Selection = false;
		glutPostRedisplay();
	}
	//if check to start rotate polygon by selecting the center of rotation 
	if (state == GLUT_DOWN && button == GLUT_LEFT_BUTTON && HaveSelected == true && RotateSelection == false && pointeditSelection==false)
	{
		bool num;
		a = x;
		b = Height - 1 - y;
		num = checkInside(ArrPolygons, Npressed[WhichPoly], WhichPoly, a, b);

		if (num == false)
		{
			cleartime = true;
			Selection = false;
			insider = false;
			HaveSelected = false;
			glutPostRedisplay();
		}

	}

	//check for the existance of any polygon 
	if (npolygon > 0)
	{
		// if check to start move polygon
		if (checkInside(ArrPolygons, Npressed[WhichPoly], WhichPoly, a, b) == true && HaveSelected == true && MoveSelection == true && state == GLUT_UP && button == GLUT_LEFT_BUTTON)
		{

			c = x;
			d = Height - 1 - y;
			ac = c - a;
			bd = d - b;
			for (int i = 0; i < Npressed[WhichPoly]; i++)
			{
				ArrPolygons[WhichPoly][i][0] = ArrPolygons[WhichPoly][i][0] + ac;
				ArrPolygons[WhichPoly][i][1] = ArrPolygons[WhichPoly][i][1] + bd;
			}
			cleartime = true;
			Selection = false;
			insider = false;
			HaveSelected = false;
			MoveSelection = false;
			glutPostRedisplay();

		}
	}
	if (npolygon > 0)
	{
		// if check to start rotation ,we calculate the degrees of the rotation
		if (HaveSelected == true && RotateSelection == true && state == GLUT_UP && button == GLUT_LEFT_BUTTON)
		{
			p = x;
			q = Height - 1 - y;
			calcangle = true;
		}
		if (HaveSelected == true && RotateSelection == true && state == GLUT_DOWN && button == GLUT_LEFT_BUTTON && calcangle == true)
		{
			k1 = x;
			k2 = Height - 1 - y;
		}
		if (HaveSelected == true && RotateSelection == true && state == GLUT_UP && button == GLUT_LEFT_BUTTON && calcangle == true)
		{

			l1 = x;
			l2 = Height - 1 - y;
			angle = (l1 - k1) / 69;

			for (int i = 0; i < Npressed[WhichPoly]; i++)
			{
				oldx = ArrPolygons[WhichPoly][i][0];
				oldy = ArrPolygons[WhichPoly][i][1];
				ArrPolygons[WhichPoly][i][0] = (oldx - p) * cos(angle) - (oldy - q) * sin(angle) + p;
				ArrPolygons[WhichPoly][i][1] = (oldx - p) * sin(angle) + (oldy - q) * cos(angle) + q;
			}
			cleartime = true;
			Selection = false;
			insider = false;
			HaveSelected = false;
			MoveSelection = false;
			RotateSelection = false;
			glutPostRedisplay();

		}
	}
	if(npolygon>0)
	{
		//if check to start edit polygon , we take the coordinates of the mouse.
		if(HaveSelected==true && pointeditSelection==true && state == GLUT_DOWN && button == GLUT_LEFT_BUTTON)
		{
			a=x;
			b=Height-1-y;
			for(int i=0;i<Npressed[WhichPoly];i++)
			{
				temp1=abs(a-ArrPolygons[WhichPoly][i][0]);
				temp2=abs(b-ArrPolygons[WhichPoly][i][1]);
				if(temp1<20&&temp2<20)
				{
					tempnumber=i;
					Changexy=true;
					break;
				}
			}
		}
		// starts the move the selected peak
		if (HaveSelected == true && Changexy==true && state == GLUT_UP && button == GLUT_LEFT_BUTTON)
		{
			oldx=ArrPolygons[WhichPoly][tempnumber][0];
			oldy=ArrPolygons[WhichPoly][tempnumber][1];
			newx=x;
			newy=Height-1-y;
			ArrPolygons[WhichPoly][tempnumber][0]=newx;
			ArrPolygons[WhichPoly][tempnumber][1]=newy;
			int orient = 0;
			int str1 = 0;
			int str2 = 0;
			intercounter=0;
			// we make a check in case its convex or not
			for (int i = 0; i < Npressed[WhichPoly] - 2; i++)
			{
				orient = orientation(ArrPolygons[WhichPoly][i][0], ArrPolygons[WhichPoly][i][1],  ArrPolygons[WhichPoly][(i + 1) % (Npressed[WhichPoly])][0], ArrPolygons[WhichPoly][(i + 1) % (Npressed[WhichPoly] )][1],  ArrPolygons[WhichPoly][(i + 2) % (Npressed[WhichPoly] )][0],  ArrPolygons[WhichPoly][(i + 2) % (Npressed[WhichPoly] )][1]);
				if (orient == 1)
				{
					str1 = str1 + 1;
				}
				else if (orient == 2)
				{
					str2 = str2 + 1;
				}
			}
			// check in case lines intersect
			for (int i = 0; i < Npressed[WhichPoly] - 2; i++)
			{
				inters = doIntersect(ArrPolygons[WhichPoly][i][0], peaks[i][1], ArrPolygons[WhichPoly][i + 1][0], ArrPolygons[WhichPoly][i + 1][1], ArrPolygons[WhichPoly][pressed - 1][0], ArrPolygons[WhichPoly][pressed - 1][1], newx, newy);
				if (inters == true)
				{
					intercounter = intercounter + 1;
				}
			}
			if (str1 > 0 && str2 > 0 ||intercounter>0)
			{
				
				ArrPolygons[WhichPoly][tempnumber][0]=oldx;
				ArrPolygons[WhichPoly][tempnumber][1]=oldy;
			}
			Changexy=false;
			pointeditSelection=false;
			HaveSelected=false;
			insider=false;
			Selection=false;
			cleartime=true;
			glutPostRedisplay();
		}
		// when right click is pressed edit stops and polygon is rendered again
		if(HaveSelected==true && pointeditSelection==true && state==GLUT_UP && button==GLUT_RIGHT_BUTTON)
		{
			Changexy=false;
			pointeditSelection=false;
			HaveSelected=false;
			insider=false;
			Selection=false;
			cleartime=true;
			glutPostRedisplay();
		}
	}
}

// colour menu for polygon fill
void FillColorMenu(int choice)
{
	switch (choice)
	{
	case WHITE:
		fred = 1.0;
		fgreen = 1.0;
		fblue = 1.0;
		break;
	case BLACK:
		fred = 0.0;
		fgreen = 0.0;
		fblue = 0.0;
		break;
	case CYAN:
		fred = 0.0;
		fgreen = 0.8;
		fblue = 1.0;
		break;
	case PURPLE:
		fred = 0.5;
		fgreen = 0.01;
		fblue = 0.98;
		break;
	case PINK:
		fred = 1.0;
		fgreen = 0.753;
		fblue = 0.796;
		break;
	case ORANGE:
		fred = 1.0;
		fgreen = 0.64;
		fblue = 0.0;
		break;
	case YELLOW:
		fred = 1.0;
		fgreen = 1.0;
		fblue = 0.0;
		break;
	case LIGHTINGBLUE:
		fred = 0.5;
		fgreen = 0.95;
		fblue = 1.0;
		break;
	default:
		fred = 1.0;
		fgreen = 1.0;
		fblue = 1.0;
		break;
	}
}

// Menu creation
void LineColorMenu(int choice)
{
	switch (choice)
	{
	case WHITE:
		lred = 1.0;
		lgreen = 1.0;
		lblue = 1.0;
		break;
	case BLACK:
		lred = 0.0;
		lgreen = 0.0;
		lblue = 0.0;
		break;
	case CYAN:
		lred = 0.0;
		lgreen = 0.8;
		lblue = 1.0;
		break;
	case PURPLE:
		lred = 0.627;
		lgreen = 0.125;
		lblue = 0.94;
		break;
	case PINK:
		lred = 1.0;
		lgreen = 0.753;
		lblue = 0.796;
		break;
	case ORANGE:
		lred = 1.0;
		lgreen = 0.64;
		lblue = 0.0;
		break;
	case YELLOW:
		lred = 1.0;
		lgreen = 1.0;
		lblue = 0.0;
		break;
	case LIGHTINGBLUE:
		lred = 0.5;
		lgreen = 0.95;
		lblue = 1.0;
		break;
	default:
		lred = 0.0;
		lgreen = 0.0;
		lblue = 0.0;
		break;
	}
}

//function clear that initializes the variables back to default 
void clear()
{
	clearScreen = true;
	glutPostRedisplay();
	lred = 0.0;
	lgreen = 0.0;
	lblue = 0.0;
	fred = 1.0;
	fgreen = 1.0;
	fblue = 1.0;
	initialize();
	initializeArr();
	initializeSC();
	initializeNP();
	selectclicked = false;
	PolygonPeak = false;
	HaveSelected = false;
	MoveSelection = false;
	pointeditSelection=false;
	Changexy=false;
	WhichPoly = 0;
	npolygon = 0;
	pressed = 0;
}

// function that returns true if "polygon select" has been chosen
void polygonselect()
{
	Selection = true;
}

// function that returns true if "MoveSelection" has been chosen
void movepoly()
{
	MoveSelection = true;
}

// function that returns true if "RotateSelection" has been chosen
void rotatepoly()
{
	RotateSelection = true;
}

// function that returns true if "pointeditSelection" has been chosen
void pointeditPoly()
{
	pointeditSelection = true;
}

//creation of menu when right click is performed
void MenuSelect(int choice)
{
	switch (choice) {
	case POLYGON:
		if (HaveSelected == false)
		{
			PolygonPeak = true;
		}
		break;

	case POLYGONSELECT:
		if (HaveSelected == false)
		{
			polygonselect();
			glutPostRedisplay();
		}
		break;

	case MOVE:
		if (HaveSelected == true)
		{
			movepoly();
		}
		break;

	case ROTATE:
		if (HaveSelected == true)
		{
			rotatepoly();
		}
		break;
	case POINTANDEDIT :
		if (HaveSelected == true)
		{
			pointeditPoly();
		}
		break;
	case CLEAR:
		clear();

		break;

	case EXIT:
		exit(0); break;
	}

}


void clearWindow()
{
	glClear(GL_COLOR_BUFFER_BIT);
	npolygon = 0;
}

//Render function of all the shapes
void Render()
{

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	// set background to white
	if (clearScreen || start)
	{
		glColor3f(1.0, 1.0, 1.0);
		clearWindow();
		clearScreen = false;
		start = false;
	}
	// design the polygon by connecting the points that the user gave
	if (pressed > 1)
	{
		glLineWidth(2);
		glColor3f(lred, lgreen, lblue); //colour of choice or default
		glBegin(GL_LINES);
		glVertex2d(peaks[pressed - 2][0], peaks[pressed - 2][1]);
		glVertex2d(peaks[pressed - 1][0], peaks[pressed - 1][1]);
		glEnd();
	}
	//Last line creation and fill 
	if (PolygonPeak == false && pressed > 1)
	{
		glLineWidth(2);
		glColor3f(lred, lgreen, lblue);
		glBegin(GL_LINES);
		glVertex2d(peaks[0][0], peaks[0][1]);
		glVertex2d(peaks[pressed - 1][0], peaks[pressed - 1][1]);
		glEnd();

		glLineWidth(2);
		glColor3f(fred, fgreen, fblue);
		glBegin(GL_POLYGON);
		for (int poy = 0; poy < pressed; poy++)
		{
			glVertex2d(peaks[poy][0], peaks[poy][1]);
		}
		glEnd();


		int i = 0;
		while (peaks[i][0] != NULL)
		{
			for (int j = 0; j < 2; j++)
			{
				ArrPolygons[npolygon][i][j] = peaks[i][j];
			}
			i++;
		}
		// colours are initialized for future reference
		SColours[npolygon][0] = lred;
		SColours[npolygon][1] = lgreen;
		SColours[npolygon][2] = lblue;
		SColours[npolygon][3] = fred;
		SColours[npolygon][4] = fgreen;
		SColours[npolygon][5] = fblue;

		// initialize points in an array
		Npressed[npolygon] = pressed;

		npolygon = npolygon + 1;
		pressed = 0;
	}

	/*  if rotate, move, point or edit have been selected since they change the polygon 
	 the render function clears the window and then recreates the polygon with all the changes*/
	if (cleartime == true)
	{
		int i2 = 0;
		glClear(GL_COLOR_BUFFER_BIT);
		glLineWidth(2);

		for (int i1 = 0; i1 < npolygon; i1++)
		{
			glBegin(GL_LINE_LOOP);
			glColor3f(SColours[i1][0], SColours[i1][1], SColours[i1][2]);
			while (ArrPolygons[i1][i2][0] != NULL)
			{
				glVertex2d(ArrPolygons[i1][i2][0], ArrPolygons[i1][i2][1]);
				i2++;
			}
			glEnd();
			i2 = 0;

			glBegin(GL_POLYGON);
			glColor3f(SColours[i1][3], SColours[i1][4], SColours[i1][5]);
			while (ArrPolygons[i1][i2][0] != NULL)
			{
				glVertex2d(ArrPolygons[i1][i2][0], ArrPolygons[i1][i2][1]);
				i2++;
			}
			glEnd();
			i2 = 0;
		}

		cleartime = false;
	}

	// if this command has been selected we redraw the polygon with standard colour
	if (selectclicked == true)
	{	
		for (int j = 0; j < npolygon; j++)
		{
			insider = checkInside(ArrPolygons, Npressed[j], j, a, b);
			if (insider == true)
			{
				WhichPoly = j;
				HaveSelected = true;
			}

		}

		glBegin(GL_POLYGON);
		glColor3f(0.68, 0.85, 0.91);
		for (int i = 0; i < Npressed[WhichPoly]; i++)
		{
			glVertex2d(ArrPolygons[WhichPoly][i][0], ArrPolygons[WhichPoly][i][1]);
		}
		glEnd();

		selectclicked = false;
		insider = false;
	}

	glFlush();                 
}


// resizes the window
void Resize(int w, int h)
{
	// define the visible area of the window ( in pixels )
	glutReshapeWindow(600, 500); // standard size of the window
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	Height = h;
	Width = w;
	Winw = w;
	Winh = h;
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0.0, 600.0, 0.0, 500.0);
	glMatrixMode(GL_MODELVIEW);

}

void Idle()
{

}

void Setup()  // DON'T TOUCH IT 
{
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}


/////////////// Main Program ///////////////////////////

int main(int argc, char* argv[])
{
	// initialize GLUT library state

	int Fillmenu = 0, LineMenu = 0, mainMenu = 0;
	glutInit(&argc, argv);


	glutInitDisplayMode(GLUT_RGBA | GLUT_SINGLE);

	// initialize window and its position
	glutInitWindowSize(600, 500);
	glutInitWindowPosition(500, 300);

	// Create and label the main window
	glutCreateWindow("Ergasiara");

	// Configure various properties of the OpenGL rendering context
	Setup();

	// Callbacks for the GL and GLUT events:

	// The rendering function 
	glutDisplayFunc(Render);
	glutReshapeFunc(Resize);

	glutKeyboardFunc(Keyboard); // start keyboard function

	glutMouseFunc(Mouse);// start mouse function

	Fillmenu = glutCreateMenu(FillColorMenu); //Fill color menu
	glutAddMenuEntry("White", WHITE);
	glutAddMenuEntry("Black", BLACK);
	glutAddMenuEntry("Cyan", CYAN);
	glutAddMenuEntry("Purple", PURPLE);
	glutAddMenuEntry("Pink", PINK);
	glutAddMenuEntry("Orange", ORANGE);
	glutAddMenuEntry("Lighting Blue", LIGHTINGBLUE);
	glutAddMenuEntry("Yellow", YELLOW);

	LineMenu = glutCreateMenu(LineColorMenu);//Line color menu
	glutAddMenuEntry("White", WHITE);
	glutAddMenuEntry("Black", BLACK);
	glutAddMenuEntry("Cyan", CYAN);
	glutAddMenuEntry("Purple", PURPLE);
	glutAddMenuEntry("Pink", PINK);
	glutAddMenuEntry("Orange", ORANGE);
	glutAddMenuEntry("Lighting Blue", LIGHTINGBLUE);
	glutAddMenuEntry("Yellow", YELLOW);

	/*Epilgoes menou
	1. Polygon
	2. Line Color
	3. Fill Color
	4. Polygon Select
	5. Move
	6. Rotate
	7. Point edit
	8.Clear
	9. Exit*/

	mainMenu = glutCreateMenu(MenuSelect);
	glutAddMenuEntry("Polygon", POLYGON);
	glutAddSubMenu("Line Color", LineMenu);// submenu xromaton
	glutAddSubMenu("Fill Color", Fillmenu);//submenu xromaton
	glutAddMenuEntry("Polygon select", POLYGONSELECT);
	glutAddMenuEntry("Move", MOVE);
	glutAddMenuEntry("Rotate", ROTATE);
	glutAddMenuEntry("Point & Edit", POINTANDEDIT);
	glutAddMenuEntry("Clear", CLEAR);
	glutAddMenuEntry("Exit", EXIT);


	// attach the menu to the right button
	glutAttachMenu(GLUT_RIGHT_BUTTON);
	glutIdleFunc(Idle);


	//Enter main event handling loop
	glutMainLoop();
	return 0;

}