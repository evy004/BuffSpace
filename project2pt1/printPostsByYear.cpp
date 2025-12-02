//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#3

#include <iostream>
#include <fstream>
#include <string>
#include "Post.h"
using namespace std;

/**
 * Algorithm: print all posts in the given array of posts that were posted during a given year
 * 1. output "no posts are stored" if num_posts_stored <= 0
 * 2. iterate through the posts and retrieve the date for each
 * 3. check to see if the date retrieved matches date wanted
 * 4. if the date matches, output the posts for the given year
 * 5. if the date does not match, output that no posts were found
 * Parameters: Post posts[], string year, int num_posts_stored
 * Returns: no return
*/

//print posts by year function
void printPostsByYear(Post posts[], string year, int num_posts_stored)
{
    //creating a bool statement to determine whether or not to output no posts
    bool found = false;

    //check to see if the number of posts is empty
    if (num_posts_stored <= 0)
    {
        //output no posts if array is empty
        cout << "No posts are stored" << endl;
        found = true;
    }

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

int main()
{
    //test case 1: no posts for a certain year
    //expected output: "No posts stored for year 21"
    Post p1 = Post("new post1","Lisa1", 10, "10/02/22");
    Post p2 = Post("new post2","Lisa2", 10, "10/02/22");
    Post p3 = Post("new post3","Lisa3", 10, "10/02/22");
    Post list_Posts1[] = {p1, p2, p3};
    int number_Posts1 = 3;
    string year1 = "21";
    printPostsByYear(list_Posts1, year1, number_Posts1);

    //test case 2: no posts stored
    //expected output: "No posts are stored"
    Post list_Posts2[] = {};
    int number_Posts2 = 0;
    string year2 = "20";
    printPostsByYear(list_Posts2, year2, number_Posts2);

    //test case 3: checks for stored exisiting posts
    //expected output: "Here is a list of posts for year 22
    // new post1
    // new post2"
    Post a1 = Post("new post1","Lisa1", 10, "10/02/22");
    Post a2 = Post("new post2","Lisa2", 10, "10/02/22");
    Post a3 = Post("new post3","Lisa3", 10, "10/02/19");
    Post list_Posts3[] = {a1, a2, a3};
    int number_Posts3 = 3;
    string year3 = "22";
    printPostsByYear(list_Posts3, year3, number_Posts3);

    return 0;
}
