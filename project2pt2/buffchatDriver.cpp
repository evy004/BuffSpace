//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#0

#include <iostream>
#include <cassert>
#include "Post.h"
#include "User.h"
#include "Buffchat.h"

using namespace std;

int main()
{
    //creating buffchat object
    Buffchat buffchat;

    //testing readPosts():
    //valid post read
    assert(buffchat.readPosts("test_posts.txt") == 4);
    //invalid post read
    assert(buffchat.readPosts("invalidtest.txt") == -1);

    //testing printPostsByYear():

    // Assuming the posts array has been populated with 4 posts
    // The first post was posted in 2022 and the second post was posted in 2023
     
    //expected_output: "Here is a list of posts for year 22"
    //expected_output: "What better way to celebrate #NationalPuppyDay than with some pics of an excellently dressed @rudytheocfrenchie"
    string year = "22";
    buffchat.printPostsByYear(year);

    //expected_output: "No posts stored for year 24"
    year = "24";
    buffchat.printPostsByYear(year);

    //testing readLikes():  
    assert(buffchat.readLikes("test_users.txt") == 5);

    //testing getLikes():
    //assuming the users array has been populated with 4 users, valid likes
    assert(buffchat.getLikes("michelleryan", "ilovechip") == 4);

    //author does not exist
    assert(buffchat.getLikes("cubouldermusic", "amazedOtter4") == -3);

    //neither author nor user exist
    assert(buffchat.getLikes("susanfrances", "grumpyRat1") == -3);

    //testing findTagUser()
    //expected output:
    // Here are all the usernames that contain ed
    // pacifiedIcecream7
    // amazedOtter4
    buffchat.findTagUser("ed"); 

    //testing addPost()
    //expected output:
    // 1
    // num_posts_: 5
    // add a new post
    cout << buffchat.addPost("Snow Day!!!", "spiritedMues", "10/25/22");
    // check if num_posts_ was updated to reflect the new addition
    cout << "\nnum posts: " << buffchat.getNumPosts() << endl;

    //testing printPopularPosts()
    //expected output
    // Top posts for year 18 with likes more than 10
    // 32 likes: Happy 2nd Birthday @cubuffsralphie VI!
    // call readPosts
    buffchat.printPopularPosts(10, "18");

    //testing findLeastActiveUser()
    //expected output: Username: ilovechip         
    //create object to store
    User u = buffchat.findLeastActiveUser();
    cout << "Username: " << u.getUsername() << endl;

    //testing countUniqueLikes()
    //expected output:
    //4       
    //find unique likes
    cout << buffchat.countUniqueLikes("michelleryan") << endl;

    //check to see if all tests passed
    cout << "All tests passed!" << endl;
    return 0;
}

