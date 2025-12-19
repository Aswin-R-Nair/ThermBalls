#include <iostream>
#include <random>
#include <vector>

#include "ball.h"


std::vector<Ball> arb;

void bgen(std::vector<Ball> &arrr, int n, double r){


    //Setting up random number generator
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_real_distribution<double> dist(-4.5,4.5);
    std::uniform_real_distribution<double> dist2(-6,6);
    

    //Make a random ball in each iteration and insert into vector
    for(int i{}; i<n; i++){
        Ball bol(dist(rng), dist(rng), dist(rng), dist2(rng), dist2(rng), dist2(rng), r);
        arrr.push_back(bol);
        }
} 

void bin(std::vector<Ball> &arrr, int list[6]){
    for(Ball b : arrr){
        float v = b.vel.norm();
        int sw = 1*((v >= 0 && v < 2)) + 2*(v>=2 && v<4) + 3*(v>=4 && v<6) +4*(v>=6 && v<8) + 5*(v>=8 && v<10) + 6*(v>=10 && v<=12);
        list[sw-1]++;       
    }
}

int main(){

    // int count[6]{};

    // bgen(arb, 100, 0.2);
  
    // bin(arb, count);

    // for(int i : count){
    //     std::cout<< i << ",";
    // }    

    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<int> dint(0,1);

    int a = dint(rng);
    std::cout<< a;

    return 0;    
}