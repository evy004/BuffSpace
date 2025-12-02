//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#4

#include <iostream>
#include "User.h"
using namespace std;

//defining the functions used declared in header file

//default constructor
User::User()
{
    username_ = "";
    for (int i = 0; i < 50; i++)
    {
        likes_[i] = -1;
    }
    num_posts_ = 0;
}

//parameterized constructor
User::User(string a, int b[], int c)
{
    username_ = a;
    num_posts_ = c;

    //set default array to -1
    for (int i = 0; i < 50; i++)
    {
        likes_[i] = -1;
    }

    //iterate through to add array
    for (int i = 0; i < num_posts_; i++)
    {
        likes_[i] = b[i];
    }
}

//get username
string User::getUsername()
{
    return username_;
}

//set username to value of string
void User::setUsername(string username)
{
    username_ = username;
}

//return the number of likes stored at specific index
int User::getLikesAt(int post_id)
{
    if (post_id >= size_ || post_id < 0)
    {
        return -2;
    }
    else
    {
        return likes_[post_id];
    }
}

//set number of likes at specified post id
bool User::setLikesAt(int post_id, int num_likes)
{
    //check to see if post id is within valid bounds
    if (post_id >= 0 && post_id <= num_posts_ - 1)
    {
        //checks to see if num likes is within valid bounds
        if (num_likes >= -1 && num_likes <= 10)
        {
            //sets num likes at specified post id
            likes_[post_id] = num_likes;
            //return true for successful update
            return true;
        }
    }
    //otherwise return false
    return false;
}

//return num posts as an integer
int User::getNumPosts()
{
    return num_posts_;
}

//sets num posts to posts if between 0 and size
void User::setNumPosts(int posts)
{
    if (posts >= 0 && posts <= size_)
    {
        num_posts_ = posts;
    }
}

//return size as integer
int User::getSize()
{
    return size_;
}
