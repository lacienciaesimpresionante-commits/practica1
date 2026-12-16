#include <iostream>
#include <string>
using namespace std;
class roboticarm{
	private:
		double x,y,z;
		bool sujetando;
	public:
		double get_x(){
			return x;
		}
		double get_y(){
                        return y;
                }
               double get_z(){
                        return z;
                }
               bool get_sujetando(){
                        return sujetando;
                }	
		roboticarm(double x, double y, double z, bool sujetando){
        		this->x=x;
        		this->y=y:
        		this->z=z:
        		this->sujetando=sujetando:
		}
		void grab(){
        		sujetando = 1;
		}
		void realease(){
        		sujetando=0;
		}
		void move(double x1, double y1, double z1){
        		x=x1;
        		y=y1;
        		z=z1;
		}

}	
