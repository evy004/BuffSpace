//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#10

#include <iostream>
#include <fstream>
#include <string>
#include "User.h"
#include "Post.h"
#include "Buffchat.h"
using namespace std;

/**
 * Compiling all the functions into ont int main function
*/

//int main
int main()
{
    //declare and initialize any needed variables
    int user_choice = 0;
    int result = 0;
    int num_posts = 0;
    int num_users = 0;
    int max_posts = 50;
    int max_users = 50;
    int min_likes = 0;
    Post posts[max_posts];
    User users[max_users];
    string file_name;
    string post_year;
    string post_author;
    string user_name;
    string user_tag;
    string post_body;
    string post_date;
    string returns;
    Buffchat buff;
    User u;

    //continuous iteration until the user decides to quit
    while (user_choice != 10)
    {
        //print out the menu for the user
        cout << "======Main Menu=====" << endl;
        cout << "1. Read posts" << endl;
        cout << "2. Print Posts By Year" << endl;
        cout << "3. Read Likes" << endl;
        cout << "4. Get Likes" << endl;
        cout << "5. Find users with matching tag" << endl;
        cout << "6. Add a new post" << endl;
        cout << "7. Print popular posts for a year" << endl;
        cout << "8. Find least active user" << endl;
        cout << "9. Find unique likes for a post author" << endl;
        cout << "10. Quit" << endl;

        //have user input
        cin >> user_choice;

        //check for valid input
        while (user_choice < 1 || user_choice > 10)
        {
            //tell user their input is invalid and reprompt for input
            cout << "Invalid input" << endl;

            //print out the menu for the user
            cout << "======Main Menu=====" << endl;
            cout << "1. Read posts" << endl;
            cout << "2. Print Posts By Year" << endl;
            cout << "3. Read Likes" << endl;
            cout << "4. Get Likes" << endl;
            cout << "5. Find users with matching tag" << endl;
            cout << "6. Add a new post" << endl;
            cout << "7. Print popular posts for a year" << endl;
            cout << "8. Find least active user" << endl;
            cout << "9. Find unique likes for a post author" << endl;
            cout << "10. Quit" << endl;

            //have user input
            cin >> user_choice;
        }

        //switch statement to determine the user's different choices
        switch (user_choice)
        {
            //readPosts
            case 1:
                //prompt user to enter a file for the function parameter
                cout << "Enter a post file name:" << endl;
                cin >> file_name;

                //run the function
                result = buff.readPosts(file_name);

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
                else if (result > max_posts)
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

            //printPostsByYear
            case 2:
                //prompt the user to enter the date of the post
                cout << "Enter the year(YY):" << endl;
                cin >> post_year;

                //run the function using the year passed
                buff.printPostsByYear(post_year);

                //break out of case
                break;
            
            //readLikes
            case 3:
                //prompt the user for a file name
                cout << "Enter a user file name:" << endl;
                cin >> file_name;

                //run readlikes function using the inputted file name
                result = buff.readLikes(file_name);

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

            //getLikes
            case 4:
                //prompt the user for a post author
                cout << "Enter a post author:" << endl;
                cin >> post_author;

                //prompt the user for a user
                cout << "Enter a user name:" << endl;
                cin >> user_name;

                //run the getLikes function using the inputted parameters
                result = buff.getLikes(post_author, user_name);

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

            //findTagUser
            case 5:
                //prompt the user for a tag
                cout << "Enter a tag: " << endl;
                cin >> user_tag;

                //run find tag user function
                buff.findTagUser(user_tag);

                //break out of case
                break;

            //addPost
            case 6:
                //prompt the user to enter body of post.
                cout << "Enter a post body:" << endl;
                cin >> post_body;

                //prompt the user for a post author.
                cout << "Enter a post author:" << endl;
                cin >> post_author;

                //prompt the user to enter the date of the post.
                cout << "Enter a date(mm/dd/yy):" << endl;
                cin >> post_date;

                //pass the post body, author and date to your addPost function
                buff.addPost(post_body, post_author,post_date);

                //if the post is successfully added print the result
                if (buff.addPost(post_body, post_author,post_date) == true)
                {
                    cout << post_author << "'s post added successfully" << endl;
                }
                //if the function returns false, print failed message
                else if (buff.addPost(post_body, post_author,post_date) == false)
                {
                    cout << "Database is already full. " << post_author << "'s post was not added" << endl;
                }

                //break
                break;

            //printPopularPosts
            case 7:
                //prompt the user for minimum number of likes.
                cout << "Enter the minimum number of likes for posts:" << endl;
                cin >> min_likes;

                //prompt the user to enter the date.
                cout << "Enter the year(YY):" << endl;
                cin >> post_year;

                //pass the minimum likes for posts and year to printPopularPosts function.
                buff.printPopularPosts(min_likes, post_year);

                //print all posts with more than the minimum number of likes for the requested year.

                //break
                break;

            //findLeastActiveUser
            case 8:
                
                //call findLeastActiveUser function.
                u = buff.findLeastActiveUser();

                //if the function returns an empty user object print the result in the following format:
                if (u.getUsername() == "")
                {
                    cout << "There are no users stored" << endl;
                }
                //if the function returns a user object that isn't empty print the result in the following format:
                else
                {
                    cout << u.getUsername() << " is the least active user" << endl;
                }

                //break
                break;

            //countUniqueLikes
            case 9:
                //prompt the user for a post author
                cout << "Enter a post author:" << endl;
                cin >> post_author;

                //pass the author to countUniqueLikes function
                result = buff.countUniqueLikes(post_author);

                //if the posts posted by the author have been liked by at least one user
                if (result > 0)
                {
                    cout << "The posts posted by " << post_author << " have been liked by " << result << " unique users." << endl;
                }
                //if the function returns 0
                else if (result == 0)
                {
                    cout << "The posts posted by " << post_author << " have received 0 likes so far." << endl;
                }
                //if the function returns -1
                else if (result == -1)
                {
                    cout << "The posts posted by " << post_author << " have not been viewed by anyone." << endl;
                }
                //if the function returns -2
                else if (result == -2)
                {
                    cout << "Database is empty." << endl;
                }

                //break
                break;

            case 10:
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