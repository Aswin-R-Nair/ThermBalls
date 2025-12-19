#ifndef BALL_H
#define BALL_H

#include "vec3.h"
 
int counter{};
int& id_r = counter;

//Making ball class
class Ball{
    //Member variables
    
   

    public:
    vec3 pos;
    vec3 vel;
    float rad;
    int id;
    

    //Constructors

    //default
    Ball(){
        pos = vec3();
        vel = vec3();
        rad = 2;
        id = ++id_r;
    }

    //with parameters
    Ball(float px, float py, float pz, float vx, float vy, float vz, float rad_set){
        pos.set_param(px,py,pz);
        vel.set_param(vx, vy, vz);
        rad = rad_set;
        id = ++id_r;
    }
};

#endif