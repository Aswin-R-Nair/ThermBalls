#include <iostream>
#include "vec3.h"

//Constructors

//default
vec3::vec3(){
    x = 0;
    y = 0;
    z = 0; 
}

//with params
vec3::vec3(double x_in, double y_in, double z_in){
    x = x_in;
    y = y_in;
    z = z_in;
}

//setter
    void vec3::set_param(double xset, double yset, double zset){
        x = xset;
        y = yset;
        z = zset;
    }

//Operator overload functions

//assignment operator
    vec3 vec3::operator=(const vec3& vother){
        this->set_param(vother.x, vother.y, vother.z);
        return *this; 
    }

//vector addition
    vec3 operator +(const vec3& v1, const vec3& v2){
        vec3 res;
        res.x = v1.x + v2.x;
        res.y = v1.y + v2.y;
        res.z = v1.z + v2.z;
        return res;        
    }

//vector subtraction
    vec3 operator -(const vec3& v1, const vec3& v2){
        vec3 res;
        res.x = v1.x - v2.x;
        res.y = v1.y - v2.y;
        res.z = v1.z - v2.z;
        return res;        
    }
//Scalar product
    vec3 operator *(const double& s, const vec3& v){
        return vec3(v.x*s, v.y*s, v.z*s);
    }
//Scalar division
    vec3 operator /(const vec3& v, const double& s){
        return vec3(v.x/s, v.y/s, v.z/s);
    }
//Output stream (makes it seem like a vector in the output)
    std::ostream& operator <<(std::ostream& os, const vec3& v){
        os << v.x << ',' << v.y << ',' << v.z;
        return os;
    }

//Class functions


//returns the normalised vector of given vector
    vec3 vec3::normalize(){
        float sqr_sum = x*x + y*y + z*z;
        return inverse_rsqrt(sqr_sum)*(*this);
    }

//returns norm of the vector (magnitude)
    float vec3::norm(){
        float sqr_sum = x*x + y*y + z*z;
        return fast_sqrt(sqr_sum);
    }

//Functions using vectors

//dot product
    float dot(const vec3& v1, const vec3& v2){
        return v1.x*v2.x + v1.y*v2.y + v1.z*v2.z;
    }




//Misc functions

//fast inverse square algorithm
float inverse_rsqrt(const float& number ) 
{ 
 const float threehalfs = 1.5F; 
 
 float x2 = number * 0.5F; 
 float y = number; 
  
 // evil floating point bit level hacking 
 long i = * ( long * ) &y; 
  
 // value is pre-assumed 
 i = 0x5f375a86 - ( i >> 1 ); 
 y = * ( float * ) &i; 
  
 // 1st iteration 
 y = y * ( threehalfs - ( x2 * y * y ) ); 
  
 // 2nd iteration of newtons method 
 y = y * ( threehalfs - ( x2 * y * y ) ); 
 
 return y; 
} 


//fast square root
float fast_sqrt(const float& num){
    const float threehalfs = 1.5F; 
 
 float x2 = num * 0.5F; 
 float y = num; 
  
 // evil floating point bit level hacking 
 long i = * ( long * ) &y; 
  
 // value is pre-assumed 
 i = 0x1FBD1E2D + ( i >> 1 ); 
 y = * ( float * ) &i; 
  
 // two iterations of newtons method
 y = y*0.5F + x2/y;
 y = y*0.5F + x2/y;
  
 
 return y; 
}