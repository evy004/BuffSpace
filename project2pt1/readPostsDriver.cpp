//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#2

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include "Post.h"
using namespace std;

/**
 * Algorithm: will fill an array of Post objects
 * 1. accepts the parameters into the function
 * 2. check if num_posts_stored = posts_arr_size, if it does, return -2
 * 3. open file and read through each line, return -1 if file cannot be opened
 * 4. using the split function, see if each line is valid using the cuts
 * 5. if a line is valid, create a new Post object using the line splits
 * 6. append the new object into the array
 * 7. increment the num posts by 1
 * 8. return total number of posts
 * Parameters: string file_name, Post posts[], int num_posts_stored, int posts_arr_size
 * Returns: -2 if num_posts_stored = posts_arr_size, -1 if file cannot be opened, returns total number of posts in system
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

//read posts function
int readPosts(string file_name, Post posts[], int num_posts_stored, int posts_arr_size)
{
    //declare and initialize the variables needed
    ifstream file;
    string line;
    string arr[4];
    int num_posts = num_posts_stored; // changed
    int num_splits = 0;

    //open file
    file.open(file_name);

    //check to see if the array is already full
    if (num_posts_stored == posts_arr_size)
    {
        //return -2 if the array is already full
        return -2;
    }

    //check to see if file is able to be opened
    if (file.is_open())
    {
        //initiate a while loop to read the file
        while (num_posts_stored < posts_arr_size && getline(file, line))
        {
            //split the read line into four parts
            num_splits = split(line, '|', arr, 4);
            
            //check to see if the split was valid
            if(num_splits == 4 && num_posts != posts_arr_size)
            {
                // create a new post object with parameterised constructor
                Post new_post = Post(arr[0], arr[1], stoi(arr[2]), arr[3]);

                //append to the posts array
                posts[num_posts] = new_post;

                //increase the number of read posts by one
                num_posts++;
            }
        }
    }
    else
    {
        //returns -1 if the file cannot be opened
        return -1;
    }

    //close file
    file.close();

    //return total posts
    return num_posts;
}

int main()
{
    //declare and initialize variables for test cases
    Post posts[50];

    //test case 1: testing for nonexistent file
    assert(readPosts("nonexistentfile.txt", posts, 0, 50) == -1);

    //test case 2: testing to see if files can be read correctly
    assert(readPosts("miniposts.txt", posts, 4, 50) == 4);

    //test case 3: testing for full array
    assert(readPosts("posts.txt", posts, 50, 50) == -2);
}