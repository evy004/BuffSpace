//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#5

#include <iostream>
#include <fstream>
#include <string>
#include "User.h"
using namespace std;

/**
 * Algorithm:  fill an array of User objects and their likes for Posts. 
 * 1. check to see if num_users_stored == users_arr_size, if so, return -2
 * 2. open the file, if it cannot be opened, return -1
 * 3. read through each line and check if it's valid
 * 4. for each valid line, use a for loop to add the likes into the array
 * 5. create a User object to store data
 * 6. append the data into the existing array
 * 7. return the total number of users
 * Parameters: string file_name, User users[], int num_users_stored, int users_arr_size, int max_posts
 * Returns: -2 if array is full, -1 if file cannot be opened, or total number of users in a system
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

//readLikes function
int readLikes(string file_name, User users[], int num_users_stored, int users_arr_size, int max_posts)
{
    //declare and initialize the variables needed
    ifstream file;
    string line;
    string arr[max_posts + 1];
    int num_users = num_users_stored; // changed
    int num_splits = 0;

    //open file
    file.open(file_name);

    //check to see if the array is already full
    if (num_users_stored == users_arr_size)
    {
        //return -2 if the array is already full
        return -2;
    }

    //check to see if file is able to be opened
    if (file.is_open())
    {
        //initiate a while loop to read the file
        while (num_users_stored < users_arr_size && getline(file, line))
        {
            //split the read line into four parts
            num_splits = split(line, '|', arr, max_posts + 1);
            
            //check to see if the split was valid
            if(num_users < users_arr_size)
            {
                //create an array for the parameterized constructor
                int likes[50];
                
                //for loop to add the likes into the array
                for (int i = 0; i < num_splits - 1; i++)
                {
                    likes[i] = stoi(arr[i + 1]);
                }
                    
                // create a new post object with parameterised constructor
                User new_user(arr[0], likes, max_posts);
                
                //append to the posts array
                users[num_users] = new_user;

                //increase the number of read posts by one
                num_users++;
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
    return num_users;
}

int main()
{
    //declare and initialize variables for test cases
    User users[10];
    int max_posts = 50;
    int num_users_stored = 0;
    int users_arr_size = 10;

    //test case 1: checking for invalid file
    assert(readLikes("file_not_found.txt", users, num_users_stored, users_arr_size, max_posts) == -1);

    //test case 2: check for valid return value of users
    assert(readLikes("miniusers.txt", users, 4, users_arr_size, max_posts) == 4);

    //test case 3: check if array is full
    assert(readLikes("miniusers.txt", users, 4, 4, max_posts) == -2);
}
