#include <iostream>
#include <fstream>
#include <random>

#include "collision_brute.h"
#include "ball.h"

//gravity vector
const vec3 g(0,0,0);
//Timestep
const float dt = 0.01;


//Ball generator 
std::vector<Ball> arb;

void bgen(std::vector<Ball> &arrr, int n, double r){


    //Setting up random number generator
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_real_distribution<double> p_dist(-4.5,4.5);
    std::normal_distribution<double> v_dist(3,2);
    std::normal_distribution<double> v_dist2(-3,2);

    std::uniform_int_distribution<int> dint(0,1);
    const int s1 = dint(rng);
    const int s2 = dint(rng);
    const int s3 = dint(rng);

    //Make a random ball in each iteration and insert into vector
    for(int i{}; i<n; i++){
        Ball bol(p_dist(rng), p_dist(rng), p_dist(rng),
         s1*v_dist(rng) - (s1-1)*v_dist2(rng),
          s2*v_dist(rng) - (s2-1)*v_dist2(rng),
           s3*v_dist(rng) - (s3-1)*v_dist2(rng), r);

        arrr.push_back(bol);
    }
}



//Function that updates position and velocity of ball and outputs them to file
void update(Ball& body, std::ofstream& file, std::vector<Ball> &ar){
   
        //Writing to file in csv format
        file << body.pos  << std::endl; // Writing position of ball

        //checking collision
        collision(body, ar);

        //Update to position and velocity
        body.pos = body.pos + dt*body.vel + 0.5*dt*dt*g;
        body.vel = body.vel + dt*g;

}

void bin(std::vector<Ball> &arrr, int list[6]){
    for(Ball b : arrr){
        float v = b.vel.norm();
        int sw = 1*((v >= 0 && v < 2)) + 2*(v>=2 && v<4) + 3*(v>=4 && v<6) +4*(v>=6 && v<8) + 5*(v>=8 && v<10) + 6*(v>=10 && v<=12);
        list[sw-1]++;       
    }
}



int main(){
    

    //Generating balls
    bgen(arb, 200, 0.5);

    //Declaring file variable
    std::ofstream filez;
    std::ofstream file2;

    //Clearing file 
    filez.open("data.txt", std::ofstream::out | std::ofstream::trunc);
    file2.open("dat.txt", std::ofstream::out | std::ofstream::trunc);


    //Writing headers
    filez << "x" << "," << "y" << "," << "z"<< std::endl;
    file2 << "bins"<< std::endl;

    //For each frame every ball is looped through
    for(int i{}; i<2000; i++){
        for(Ball &body : arb){
            update(body, filez, arb);
        }

        int count[6]{};

        bin(arb, count);

        for(int i : count){
        file2<< i << std::endl;
        }  

    }

    //Closing file
    filez.close();
    file2.close();

    std::cout << "Done";
    

    return 0;    
}

//Possible optimizaiton: Use inbuilt arrays with preallocated size instead of vectors