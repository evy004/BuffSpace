//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#1

#include <iostream>
#include "Post.h"
using namespace std;

//default constructor 
Post::Post()
{
    //initializing the previously declared variables
    body_ = "";
    post_author_ = "";
    date_ = "";
    num_likes_ = 0;
}

//parameterized constructor
Post::Post(string b, string p, int n, string d)
{
    //sets the previously declared variables to the parameters
    body_ = b;
    post_author_ = p;
    num_likes_ = n;
    date_ = d;
}

//returns body of the post
string Post::getPostBody()
{
    return body_;
}

//sets new body for the post
void Post::setPostBody(string post_body_)
{
    body_ = post_body_;
}

//returns post author for the post
string Post::getPostAuthor()
{
    return post_author_;
}

//sets new post author for the post
void Post::setPostAuthor(string author)
{
    post_author_ = author;
}

//returns the number of likes a post received
int Post::getPostLikes()
{
    return num_likes_;
}

//sets num_likes_ to likes if likes is >= 0
void Post::setPostLikes(int likes)
{
    //if statement to check that likes is not negative
    if (likes >= 0)
    {
        num_likes_ = likes;
    }
}

//returns the date of the post
string Post::getPostDate()
{
    return date_;
}

//sets new date for the post
void Post::setPostDate(string post_date)
{
    date_ = post_date;
}