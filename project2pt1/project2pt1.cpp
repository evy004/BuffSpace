//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#8

#include <iostream>
#include <fstream>
#include <string>
#include "Post.h"
#include "User.h"
#include "User.cpp"
#include "Post.cpp"
using namespace std;

/**
 * Compiling all the functions into ont int main function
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
            num_splits = split(line, '|', arr, 4);
            
            if(num_splits == 4 && num_posts != posts_arr_size)
            {
                Post new_post = Post(arr[0], arr[1], stoi(arr[2]), arr[3]); // create a new post object with parameterised constructor
                posts[num_posts] = new_post;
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

//print posts by year function
void printPostsByYear(Post posts[], string year, int num_posts_stored)
{
    //check to see if the number of posts is empty
    if (num_posts_stored <= 0)
    {
        //output no posts if array is empty
        cout << "No posts are stored" << endl;
        return;
    }

    //creating a bool statement to determine whether or not to output no posts
    bool found = false;

    //iterate through the number of posts stored 
    for (int i = 0; i < num_posts_stored; i++)
    {
        //create a substring to access each year
        string temp = posts[i].getPostDate().substr(6, 2);
        
        //determine whether or not to output the post contents per year
        if(temp == year)
        {
            //if statement to determine whether or not to output the list msg
            if (!found)
            {
                //outputting a list of posts for the year
                cout << "Here is a list of posts for year " << year << endl;    
            }

            //set boolean to true to avoid outputting no post message
            found = true;
            
            //output post contents to add to the list
            cout << posts[i].getPostBody() << endl;
        }
    }

    //if no posts match the given year
    if (found == false)
    {
        //output no posts available message
        cout << "No posts stored for year " << year << endl;
    }
    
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
    cout << "Here are all the usernames that contain " << username_tag << endl;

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
    //declare and initialize any needed variables
    int user_choice = 0;
    int result = 0;
    int num_posts = 0;
    int num_users = 0;
    int max_posts = 50;
    int max_users = 50;
    Post posts[max_posts];
    User users[max_users];
    string file_name;
    string post_year;
    string post_author;
    string user_name;
    string user_tag;

    //continuous iteration until the user decides to quit
    while (user_choice != 6)
    {
        //print out the menu for the user
        cout << "======Main Menu======" << endl;
        cout << "1. Read Posts" << endl;
        cout << "2. Print Posts By Year" << endl;
        cout << "3. Read Likes" << endl;
        cout << "4. Get Likes" << endl;
        cout << "5. Find users with matching tag" << endl;
        cout << "6. Quit" << endl;

        //have user input
        cin >> user_choice;

        //check for valid input
        while (user_choice < 1 || user_choice > 6)
        {
            //tell user their input is invalid and reprompt for input
            cout << "Invalid input." << endl;

            //print out the menu for the user
            cout << "======Main Menu======" << endl;
            cout << "1. Read Posts" << endl;
            cout << "2. Print Posts By Year" << endl;
            cout << "3. Read Likes" << endl;
            cout << "4. Get Likes" << endl;
            cout << "5. Find users with matching tag" << endl;
            cout << "6. Quit" << endl;

            //have user input
            cin >> user_choice;
        }

        //switch statement to determine the user's different choices
        switch (user_choice)
        {
            case 1:
                //prompt user to enter a file for the function parameter
                cout << "Enter a post file name:" << endl;
                cin >> file_name;

                //run the function
                result = readPosts(file_name, posts, num_posts, max_posts);

                //determine what to output based on function result
                if (result == -1)
                {
                    //file unable to be opened
                    cout << "File failed to open. No posts saved to the database." << endl;
                }
                else if (result == -2)
                {
                    //current array was already full, num posts = array size
                    cout << "Database is already full. No posts were added." << endl;
                }
                else if (result == max_posts)
                {
                    //function returns value equal to array size
                    cout << "Database is full. Some posts may have not been added." << endl;
                    num_posts = 50;
                }
                else if (result >= 0 || result < max_posts)
                {
                    //posts were successfully read in an unfull array
                    cout << "Total posts in the database: " << result << endl;
                    num_posts = result;
                }

                //break out of case
                break;

            case 2:
                //prompt the user to enter the date of the post
                cout << "Enter the year(YY):" << endl;
                cin >> post_year;

                //run the function using the year passed
                printPostsByYear(posts, post_year, num_posts);

                //break out of case
                break;
            
            case 3:
                //prompt the user for a file name
                cout << "Enter a user file name:" << endl;
                cin >> file_name;

                //run readlikes function using the inputted file name
                result = readLikes(file_name, users, num_users, max_users, max_posts);

                //output based on result (same as in problem 1)
                if (result == -1)
                {
                    //file unable to open
                    cout << "File failed to open. No users saved to the database." << endl;
                }
                else if (result == -2)
                {
                    cout << "Database is already full. No users were added." << endl;
                }
                else if (result == max_users)
                {
                    cout << "Database is full. Some users may have not been added." << endl;
                    num_users = 50;
                }
                else
                {
                    //output the current amount of users in the database
                    cout << "Total users in the database: " << result << endl;
                    num_users = result;
                }

                //break out of case
                break;

            case 4:
                //prompt the user for a post author
                cout << "Enter a post author:" << endl;
                cin >> post_author;

                //prompt the user for a user
                cout << "Enter a user name:" << endl;
                cin >> user_name;

                //run the getLikes function using the inputted parameters
                result = getLikes(post_author, posts, num_posts, user_name, users, num_users);

                //determine the output based off the result
                if (result == -3)
                {
                    cout << user_name << " or " << post_author << " does not exist." << endl;
                }
                else if (result == -2)
                {
                    cout << "Database is empty." << endl;
                }
                else if (result == -1)
                {
                    cout << user_name << " has not viewed the post posted by " << post_author << endl;
                }
                else if (result == 0)
                {
                    cout << user_name << " has not liked the post posted by " << post_author << endl;
                }
                else
                {
                    cout << user_name << " liked the post posted by " << post_author << " " << result << " times" << endl;
                }

                //break out of case
                break;

            case 5:
                //prompt the user for a tag
                cout << "Enter a tag: " << endl;
                cin >> user_tag;

                //run find tag user function
                findTagUser(user_tag, users, num_users);

                //break out of case
                break;

            case 6:
                //user decides to quit, output goodbye
                cout << "Good bye!" << endl;

                //break out of case
                break;

            //default statement if none of the options match
            default:
                return 0;

                //break out of case
                break;
        }
    }
}