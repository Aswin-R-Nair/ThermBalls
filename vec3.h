#ifndef VEC3_H
#define VEC3_H
#include <iostream>


//Misc functions
float inverse_rsqrt( const float& number ); 
float fast_sqrt(const float& num);


// Defining class for 3 dimensional vectors
struct vec3{
    // Member variables (public)
    double x;
    double y;
    double z;


    //Constructors

    //default
    vec3();
    //with params
    vec3(double x_in, double y_in, double z_in);

    //setter
    void set_param(double xset, double yset, double zset);

    //Operator overload functions

    //assignment operator
    vec3 operator=(const vec3& vother);

    //vector addition
    friend vec3 operator +(const vec3& v1, const vec3& v2);

    //vector subtraction
    friend vec3 operator -(const vec3& v1, const vec3& v2);

    //Scalar product
    friend vec3 operator *(const double& s, const vec3& v);

    //Scalar division
    friend vec3 operator /(const vec3& v, const double& s);

    //Output stream (makes it seem like a vector in the output)
    friend std::ostream& operator <<(std::ostream& os, const vec3& v);

    //Class functions

    //returns the normalised vector of given vector
    vec3 normalize();

    //returns norm of the vector (magnitude)
    float norm();


};

//functions using vector

//dot product
    float dot(const vec3& v1, const vec3& v2);

#endif