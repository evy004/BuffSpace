//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#4

#include <iostream>
#ifndef USER_H
#define USER_H
using namespace std;

class User
{
    //declare variables in a private scope
    private:
        string username_;
        static const int size_ = 50;
        int likes_[size_];
        int num_posts_;

    //declare functions in a public scope
    public:

        //default constructor
        User();

        //parameterized constructor
        User(string a, int b[], int c);

        //get username
        string getUsername();

        //assign value to username
        void setUsername(string username);

        //return num likes at index
        int getLikesAt(int post_id);

        //boolean to determine if likes were properly updated
        bool setLikesAt(int post_id, int num_likes);

        //return num posts as integer
        int getNumPosts();

        //sets num posts based on value
        void setNumPosts(int posts);

        //return size as an integer
        int getSize();
};

#endif
