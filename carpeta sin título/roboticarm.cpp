#include <iostream>
#include <string>
#include "roboticarm.h"
using namespace std;
main (){
	double x=0;
	double y=0;
	double z=0;
	bool sujetando=0;
	double x2=5;
        double y2=6;
        double z2=7;
        

	roboticarm abb (x,y,z,sujetando);
	cout<< abb;
	mover(x2,y2,z2);
	cout<<abb;
	sujetando=grab();
	cout<< sujetando;

}

