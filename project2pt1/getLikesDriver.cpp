//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#6

#include <iostream>
#include <fstream>
#include <string>
#include "Post.h"
#include "User.h"
using namespace std;

/**
 * Algorithm: return the number of times a given user has liked a post by a given author
 * 1. check to see if num_posts_stored <= 0 or num_users_stored <= 0, if so, return -2
 * 2. iterate through the posts in search of the post author
 * 3. iterate through the users to search for specific username
 * 4. if either the username or post author are not found, return -3
 * 5. if both are found, return the value of likes from the user for the post posted by post_author
 * Parameters: string post_author, Post posts[], int num_posts_stored, string username, User users[], int num_users_stored
 * Returns: -3 if post author or user are not found, -2 if the number of users or number of posts stored <= 0, or likes from the user for the post posted by post_author
*/

//split string function
int split(string input_string, char separator, string arr[], int arr_size)
{
    //declare and initialize variables
    int counter = 0;
    int arr_count = 0;
    int previous_delimiter_index = 0;

    //return 0 if the string is empty
    if (input_string.empty())
    {
        return 0;
    }

    //iterate through the string
    for (int i = 0; i < input_string.length(); i++)
    {
        //check to see if the number of splits is greater than allowed size
        if (arr_count >= arr_size)
        {
            //returns -1 if not allowed
            return -1;
        }

        //iterates through the characters and checks that they're are not delimiters
        if (input_string[i] != separator)
        {
            counter++;
        }
        //if the index contains a delimiter
        else if (input_string[i] == separator)
        {
            //place the current string of letters between delimiters into array
            arr[arr_count] = input_string.substr(previous_delimiter_index, counter);
            arr_count++;
            // i + 1 because the next word starts after the delimiter
            previous_delimiter_index = i + 1;
            //reset the counter to not repeat string segments
            counter = 0;
        }
        //checks to see if the string does not contain a delimiter
        if (i == input_string.length() - 1)
        {
            //place the current string of letters between delimiters into array
            arr[arr_count] = input_string.substr(previous_delimiter_index, counter);
            arr_count++;
            // i + 1 because the next word starts after the delimiter
            previous_delimiter_index = i + 1;
            //reset the counter to not repeat string segments
            counter = 0;
        }

    }
    //returns the amount of split segments
    return arr_count;
}

//get likes function
int getLikes(string post_author, Post posts[], int num_posts_stored, string username, User users[], int num_users_stored)
{
    //declare and initialize variables
    int num_times = 0;
    int user_index = -1;
    int post_index = -1;
    bool author_found = false;
    bool user_found = false;

    //return -2 if number of users or posts are <= 0
    if(num_posts_stored <= 0 || num_users_stored <= 0)
    {
        return -2;
    }

    //check to see if the author are not found
    for (int i = 0; i < num_posts_stored; i++)
    {
        //check to see if the author matches the search
        if (posts[i].getPostAuthor() == post_author && author_found != true)
        {
            //stop searching if author is found
            author_found = true;
            post_index = i;
        }
    }

    //check to see if the user are not found
    for (int i = 0; i < num_users_stored; i++)
    {
        //check to see if the current user matches the input
        if (users[i].getUsername() == username)
        {
            //if the username matches, stop the search
            user_found = true;
            user_index = i;
        }
    }

    //return -3 if author or user are not found
    if (author_found != true || user_found != true)
    {
        return -3;
    }

    //return the value of likes from the user for the post posted by post_author
    return users[user_index].getLikesAt(post_index);
}

int main()
{
    //declare and initialize variables for test cases
    //creating 3 posts
    Post posts[3];
    Post my_post_1 = Post("Hello!","Xuefei", 10, "10/02/22");
    posts[0] = my_post_1;
    Post my_post_2 = Post("new post","Morgan", 9, "10/04/22");
    posts[1] = my_post_2;
    Post my_post_3 = Post("Hey!","Jot", 10, "10/05/22");
    posts[2] = my_post_3;

    //creating 2 users
    User users[2];
    // user 1
    int likes1[3] = {1, 3, 2};
    User u1 = User("bookworm43", likes1, 3);
    users[0] = u1; // insert first object at index 0
    // user 2
    users[1].setUsername("roboticscu");
    users[1].setLikesAt(0,-1);
    users[1].setLikesAt(1,2);
    users[1].setLikesAt(2,4);

    //creating empty users array
    User user_array[] = {};

    //test case 1: checking for existing username and post author with valid likes
    assert(getLikes("Xuefei", posts, 3, "bookworm43", users, 2) == 1);

    //test case 2: username does not exist
    assert(getLikes("Morgan", posts, 3, "cubikingclub", users, 2) == -3);

    //test case 3: post author does not exist
    assert(getLikes("Raegan", posts, 3, "bookworm43", users, 2) == -3);

    //test case 4: no users are stored in the users array
    assert(getLikes("Raegan", posts, 3, "bookworm43", user_array, 0) == -2);
}