//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#0

#include <iostream>
#include "Post.h"
#include "User.h"
#ifndef BUFFCHAT_H
#define BUFFCHAT_H
using namespace std;

class Buffchat
{
    private:
        //declare variables in private scope
        const static int posts_size_ = 50;
        const static int users_size_ = 50;
        Post posts_[posts_size_];
        User users_[users_size_];
        int num_posts_;
        int num_users_;
        
    public:
        //default constructor
        Buffchat();

        //returns post size as integer
        int getPostSize();

        //returns user size as an integer
        int getUserSize();

        //return num posts as an integer
        int getNumPosts();

        //returns num users as an integer
        int getNumUsers();

        //takes a string and populates posts array
        int readPosts(string file_name);

        //takes a string and prints the posts posted
        void printPostsByYear(string year);

        //takes a string and populates the users array
        int readLikes(string file_name);

        //takes two strings and returns num likes by given author
        int getLikes(string post_author, string username);

        //takes a string and prints matching users
        void findTagUser(string username_tag);

        //takes three strings and adds to posts array
        bool addPost(string post_body, string post_author, string date);

        //takes an integer and string and prints posts
        void printPopularPosts(int min_likes, string year);

        //returns the user who has viewed least number of posts
        User findLeastActiveUser();

        //takes a string and returns num users who liked posts
        int countUniqueLikes(string post_author);
};

#endif