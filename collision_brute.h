#include "ball.h"
#include <vector>

//Setting up wall limits
int xlim = 5;
int ylim = 5;
int zlim = 5;

void collision(Ball& b, std::vector<Ball> &arr){

    
    //wall bounding
    if(b.pos.x >= xlim){
        b.pos.set_param(2*xlim - b.pos.x, b.pos.y, b.pos.z);
        b.vel.set_param(-1*b.vel.x, b.vel.y, b.vel.z);
    }

    if(b.pos.x <= -xlim){
        b.pos.set_param((-2*xlim - b.pos.x), b.pos.y, b.pos.z);
        b.vel.set_param(-1*b.vel.x, b.vel.y, b.vel.z);
    }

    if(b.pos.y >= ylim){
        b.pos.set_param(b.pos.x, (2*ylim - b.pos.y), b.pos.z);
        b.vel.set_param(b.vel.x, -1*b.vel.y, b.vel.z);
    }

    if(b.pos.y <= -ylim){
        b.pos.set_param(b.pos.x, (-2*ylim - b.pos.y), b.pos.z);
        b.vel.set_param(b.vel.x, -1*b.vel.y, b.vel.z);
    }

    if(b.pos.z >= zlim){
        b.pos.set_param(b.pos.x, b.pos.y, (2*zlim - b.pos.z));
        b.vel.set_param(b.vel.x, b.vel.y, -1*b.vel.z);
    }

    if(b.pos.z <= -zlim){
        b.pos.set_param(b.pos.x, b.pos.y, (-2*zlim - b.pos.z));
        b.vel.set_param(b.vel.x, b.vel.y, -1*b.vel.z);
    }

    //inter ball collision
    for (Ball& b_other : arr){
        
        //Only checking higher index to avoid double counting
        if(b_other.id > b.id){
        
            //vector joining centres from b_other to b
            vec3 d = b.pos - b_other.pos;

            //normal vector
            vec3 n = d.normalize();

            //normal velocity
            vec3 v_normal = dot((b.vel - b_other.vel), n)*n;

            float diff = (2*b.rad) - d.norm();

              
            //checking collision by bounds 
            if(diff >= 0){

                //Moving balls outside collision bound            
                b.pos = b.pos + diff*n;
                b_other.pos = b_other.pos - diff*n;


                //assigning post collision velocity assuming elastic collision
                b.vel = b.vel - v_normal;                
                b_other.vel = b_other.vel + v_normal;
        
            }
        }
        
    }

    
}