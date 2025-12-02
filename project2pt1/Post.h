//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#1

#include <iostream>
#ifndef POST_H
#define POST_H
using namespace std;

class Post
{
    //declare variables within the private scope
    private:
        string body_;
        string post_author_;
        int num_likes_;
        string date_;

    //declare variables within the public scope
    public:

        //default constructor 
        Post();

        //parameterized constructor
        Post(string body_, string post_author_, int num_likes_, string date_);

        //returns body of the post
        string getPostBody();

        //sets new body for the post
        void setPostBody(string post_body_);

        //returns post author for the post
        string getPostAuthor();

        //sets new post author for the post
        void setPostAuthor(string author);

        //returns the number of likes a post received
        int getPostLikes();

        //sets num_likes_ to likes if likes is >= 0
        void setPostLikes(int likes);

        //returns the date of the post
        string getPostDate();

        //sets new date for the post
        void setPostDate(string post_date);
};

#endif