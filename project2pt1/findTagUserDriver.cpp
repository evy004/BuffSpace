//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#7

#include <iostream>
#include <fstream>
#include <string>
#include "Post.h"
#include "User.h"
using namespace std;

/**
 * Algorithm: prints all users with the given tag included in their username
 * 1. output "No users are stored in the database" if num_users_stored <= 0
 * 2. iterate through the users stored and check if it matches the username
 * 3. if no matching username is found, output "No matching user found"
 * 4. for the matching usernames, output the users that match it
 * Parameters: string username_tag, User users[], int num_users_stored
 * Returns: no return
*/

//find tag user function
void findTagUser(string username_tag, User users[], int num_users_stored)
{
    //declare and initialize boolean to find user
    bool found_user = false;

    //if the number of users is less than or equal to 0
    if (num_users_stored <= 0)
    {
        //output no users stored
        cout << "No users are stored in the database" << endl;
        return;
    }

    //iterate through the users stored using for loop
    for (int i = 0; i < num_users_stored; i++)
    {
        //searches current index and sees if it equals username
        //continues to run if the users retrieved are not 'empty'
        if (users[i].getUsername().find(username_tag) != string::npos)
        {
            //if username matches, set bool to true
            found_user = true;
            break;
        }
    }

    //if the username is not found in the iteration
    if (found_user == false)
    {
        //output no matching user
        cout << "No matching user found" << endl;
        return;
    }

    //if 1+ users match username_tag, output the statement
    cout << "Here are all the usernames that contain " << username_tag << ":" << endl;

    //iterate through the users
    for (int i = 0; i < num_users_stored; i++)
    {
        //output the users that match the given username_tag
        if (users[i].getUsername().find(username_tag) != string::npos)
        {
            cout << users[i].getUsername() << endl;
        }
    }
}

int main()
{
    // creating 5 users
    User user_array[5];
    int likes1[3] = {1, 0, -1};
    int likes2[3] = {4, 5, 0};
    user_array[0] = User("foliwn22", likes1, 3);
    user_array[1] = User("joh23k", likes2, 3);
    user_array[2] = User("harry02", likes2, 3);
    user_array[3] = User("luwkml1", likes2, 3);
    user_array[4] = User("fwollow3", likes1, 3);

    //creating empty user array
    User user_array2[5];

    //test case 1: finding existing username that has the needed string
    //expected output: "Here are all the usernames that contain wkm
    //luwkml1"
    findTagUser("wkm", user_array, 5);

    //test case 2: no users included the tag in their username
    //expected output: "No matching user found"
    findTagUser("ou", user_array, 5);

    //test case 3: multiple users contain the tag
    //expected output:
    // Here are all the usernames that contain ol
    // foliwn22
    // fwollow3
    findTagUser("ol", user_array, 5);

    //test case 4: number of users stored = 0
    //expected output: No users are stored in the database
    findTagUser("ol", user_array2, 5);

    return 0;
}
