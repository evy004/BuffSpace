//CSCI1300 Spring 2023
//Author: Evy Ng
//Recitation 107 TA: Tanmay Desai
//Project 2- Problem#0

#include <iostream>
#include <fstream>
#include "Post.h"
#include "User.h"
#include "Buffchat.h"
using namespace std;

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

//default constructor
Buffchat::Buffchat()
{
    num_posts_ = 0;
    num_users_ = 0;
}

//returns post size as integer
int Buffchat::getPostSize()
{
    return posts_size_;
}

//returns user size as an integer
int Buffchat::getUserSize()
{
    return users_size_;
}

//return num posts as an integer
int Buffchat::getNumPosts()
{
    return num_posts_;
}

//returns num users as an integer
int Buffchat::getNumUsers()
{
    return num_users_;
}

/**
 * Algorithm: takes a string and populates posts array
 * 1. check to see if array is already full, return -2 if so
 * 2. open file and read through each line, return -1 if file cannot be opened
 * 3. for each line, check if its valid using split function
 * 4. if valid, create a Post object to store data
 * 5. append each post into posts array
 * 6. increment the total number of users
 * 7. return num users
 * Parameters: string file_name
 * Returns: -2 if array is full, -1 if file cannot be opened, or num posts
*/
int Buffchat::readPosts(string file_name)
{
    //declare and initialize the variables needed
    ifstream file;
    string line;
    string arr[4];
    int num_splits = 0;

    //open file
    file.open(file_name);

    //check to see if the array is already full
    if (num_posts_ == posts_size_)
    {
        //return -2 if the array is already full
        return -2;
    }

    //check to see if file is able to be opened
    if (file.is_open())
    {
        //initiate a while loop to read the file
        while (num_posts_ < posts_size_ && getline(file, line))
        {
            //split the read line into four parts
            num_splits = split(line, '|', arr, 4);
            
            //check to see if the split was valid
            if(num_splits == 4 && num_posts_ < posts_size_)
            {
                // create a new post object with parameterised constructor
                Post new_post = Post(arr[0], arr[1], stoi(arr[2]), arr[3]);

                //append to the posts array
                posts_[num_posts_] = new_post;

                //increase the number of read posts by one
                num_posts_++;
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
    return num_posts_;
}

//takes a string and prints the posts posted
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
void Buffchat::printPostsByYear(string year)
{
    //check to see if the number of posts is empty
    if (num_posts_ <= 0)
    {
        //output no posts if array is empty
        cout << "No posts are stored" << endl;
        return;
    }

    //creating a bool statement to determine whether or not to output no posts
    bool found = false;

    //iterate through the number of posts stored 
    for (int i = 0; i < num_posts_; i++)
    {
        //create a substring to access each year
        string temp = posts_[i].getPostDate().substr(6, 2);
        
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
            cout << posts_[i].getPostBody() << endl;
        }
    }

    //if no posts match the given year
    if (found == false)
    {
        //output no posts available message
        cout << "No posts stored for year " << year << endl;
    }
    
}

//takes a string and populates the users array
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
int Buffchat::readLikes(string file_name)
{
    //declare and initialize the variables needed
    ifstream file;
    string line;
    string arr[posts_size_ + 1];
    int num_splits = 0;

    //open file
    file.open(file_name);

    //check to see if the array is already full
    if (num_users_ >= users_size_)
    {
        //return -2 if the array is already full
        return -2;
    }

    //check to see if file is able to be opened
    if (file.is_open())
    {
        //initiate a while loop to read the file
        while (num_users_ < users_size_ && getline(file, line))
        {
            //split the read line into four parts
            num_splits = split(line, '|', arr, posts_size_ + 1);
            
            //check to see if the split was valid
            if(num_splits > 0 && line != "" && num_users_ < users_size_)
            {
                //create an array for the parameterized constructor
                int likes[50];
                
                //for loop to add the likes into the array
                for (int i = 0; i < num_splits - 1; i++)
                {
                    likes[i] = stoi(arr[i + 1]);
                }
                    
                // create a new post object with parameterised constructor
                User new_user(arr[0], likes, num_splits - 1);
                
                //append to the posts array
                users_[num_users_] = new_user;

                //increase the number of read posts by one
                num_users_++;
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
    return num_users_;
}

//takes two strings and returns num likes by given author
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
int Buffchat::getLikes(string post_author, string username)
{
    //declare and initialize variables
    int num_times = 0;
    int user_index = -1;
    int post_index = -1;
    bool author_found = false;
    bool user_found = false;

    //return -2 if number of users or posts are <= 0
    if(num_posts_<= 0 || num_users_ <= 0)
    {
        return -2;
    }

    //check to see if the author are not found
    for (int i = 0; i < num_posts_; i++)
    {
        //check to see if the author matches the search
        if (posts_[i].getPostAuthor() == post_author && author_found != true)
        {
            //stop searching if author is found
            author_found = true;
            post_index = i;
        }
    }

    //check to see if the user are not found
    for (int i = 0; i < num_users_; i++)
    {
        //check to see if the current user matches the input
        if (users_[i].getUsername() == username)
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
    return users_[user_index].getLikesAt(post_index);
}

//takes a string and prints matching users
/**
 * Algorithm: prints all users with the given tag included in their username
 * 1. output "No users are stored in the database" if num_users_stored <= 0
 * 2. iterate through the users stored and check if it matches the username
 * 3. if no matching username is found, output "No matching user found"
 * 4. for the matching usernames, output the users that match it
 * Parameters: string username_tag, User users[], int num_users_stored
 * Returns: no return
*/
void Buffchat::findTagUser(string username_tag)
{
    //declare and initialize boolean to find user
    bool found_user = false;

    //if the number of users is less than or equal to 0
    if (num_users_ <= 0)
    {
        //output no users stored
        cout << "No users are stored in the database" << endl;
        return;
    }

    //iterate through the users stored using for loop
    for (int i = 0; i < num_users_; i++)
    {
        //searches current index and sees if it equals username
        //continues to run if the users retrieved are not 'empty'
        if (users_[i].getUsername().find(username_tag) != string::npos)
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
    for (int i = 0; i < num_users_; i++)
    {
        //output the users that match the given username_tag
        if (users_[i].getUsername().find(username_tag) != string::npos)
        {
            cout << users_[i].getUsername() << endl;
        }
    }
}

//takes three strings and adds to posts array
/**
 * Algorithm: adds a new post into the posts_ array
 * 1. check to see if array is currently full, return false if full
 * 2. as long as the array is not full, create a new Post object containing post data
 * 3. append the post object into posts_ array
 * 4. increment the number of posts
 * 5. if post added successfully, return true
 * Parameters: string post_body, string post_author, string date
 * Returns: true if post added successfully, false if otherwise
*/
bool Buffchat::addPost(string post_body, string post_author, string date)
{
    //create new post object containing the 3 strings
    Post new_post(post_body, post_author, 0, date);

    //check to see if array is currently full
    if (num_posts_ == 0)
    {
        //append the new post into the array
        posts_[num_posts_] = new_post;

        //add post
        num_posts_++;
    
        return 1;
    }
    else if (num_posts_ < posts_size_)
    {
        //append the new post into the array
        posts_[num_posts_ + 1] = new_post;

        //add post
        num_posts_++;
        return 1;
    }
    else
    {
        return 0;
    }
}

//takes an integer and string and prints posts
/**
 * Algorithm: prints all posts that have received more than or equal to the given minimum number of likes.
 * 1. check to see if posts array is empty, print "No posts are stored" if so
 * 2. otherwise, iterate through each post in the array
 * 3. for each post, get the date
 * 4. if the date matches, find the number of posts that match the date
 * 5. if date does not match, print "No posts stored for <year>"
 * 6. check like count for valid posts, and see if it exceeds min likes
 * 7. if it exceeds, print the post
 * Parameters: int min_likes, string year
 * Returns: no return
*/
void Buffchat::printPopularPosts(int min_likes, string year)
{
    //declare and initialize variables
    bool found = false;
    bool no_min = false;

    //check to see if the number of posts is empty
    if (num_posts_ <= 0)
    {
        //output no posts if array is empty
        cout << "No posts are stored" << endl;
    }
    else
    {
        //iterate through the number of posts stored 
        for (int i = 0; i < num_posts_; i++)
        {
            //create a substring to access each year
            string temp = posts_[i].getPostDate().substr(6, 2);
            
            //determine whether or not to output the post contents per year
            if(temp == year)
            {
                //set year found to true
                found = true;
                break;
            }
        }

        //print message if no posts were found
        if (!found)
        {
            //if no posts match the given year
            cout << "No posts stored for year " << year << endl;
            no_min = true;
        }

        //check and output posts that match requirements
        for (int i = 0; i < num_posts_; i++)
        {
            //create a substring to access each year
            if(posts_[i].getPostDate().length() >= 8)
            {
                string temp = posts_[i].getPostDate().substr(6, 2);

                //check for validity
                if (temp == year && posts_[i].getPostLikes() >= min_likes)
                {
                    //output first message
                    if (!no_min)
                    {
                        cout << "Top posts for year " << year << " with likes more than " << min_likes << endl;
                    }

                    //output post contents to add to the list
                    cout << posts_[i].getPostLikes() << " likes: " << posts_[i].getPostBody() << endl;
                    no_min = true;
                }
            }
        }

        //print if none of the posts exceeded min likes
        if (!no_min)
        {
            //if no posts cross the minimum number of likes
            cout << "No posts found for year " << year << " with likes more than " << min_likes << endl;
        }
    }
}

//returns the user who has viewed least number of posts
/**
 * Algorithm: returns the user with the least activity recorded in the database(viewed the least number of posts)
 * 1. return empty user object if no users
 * 2. iterate through the users
 * 3. for each user, check to see their liked posts
 * 4. compare each user's liked post to the current with the least likes
 * 5. output the user who has the least activity
 * Parameters: none
 * Returns: user with least recorded activity
*/
User Buffchat::findLeastActiveUser()
{
    //return empty User object if there are no users
    if (num_users_ == 0)
    {
        return users_[0];
    }

    //declare and initialize variables
    int least_likes = 0;
    int least_active_user = 0;

    //iterate through users to find the user with the least number of likes
    for (int i = 0; i < num_users_; i++)
    {
        //initializes num likes within each loop
        int num_likes = 0;

        //iterate through posts
        for (int j = 0; j < users_[i].getNumPosts(); j++)
        {
            //get the number of likes for the current user as long as it doesnt -1
            if (users_[i].getLikesAt(j) == -1)
            {
                //append likes to current like count
                num_likes++;
            }
        }

        //update least active user if the current user has less likes
        if (num_likes > least_likes)
        {
            //sets the least active user to current ndexed user
            least_likes = num_likes;
            least_active_user = i;
        }
    }

    //return the least active user
    return users_[least_active_user];
}

//counts the different users who have liked a post
/**
 * Algorithm: returns the number of users who liked the posts posted by the author in question
 * 1. return -2 if users or posts arrays are empty
 * 2. iterate through each post and see if author matches
 * 3. if author matches, iterate through the users
 * 4. if user has liked the post, increase num of liked users
 * 5. return 0 if the post does not have any likes
 * 6. if the post has no views, return -1
 * 7. otherwise, return the number of users who have liked the post
 * Parameters: string post_author
 * Returns: -2 if either array is full, -1 if no views, 0 if no likes, or num of liked users
*/
int Buffchat::countUniqueLikes(string post_author)
{
    // Declare and initialize variables
    int counter = 0;
    bool has_likes = false;
    bool no_views = true;

    //returns -2 if posts or users array is empty
    if (num_posts_ == 0 || num_users_ == 0)
    {
        return -2;
    }

    //iterate through the posts and check if the post author matches
    for (int i = 0; i < num_posts_; i++)
    {
        //checks to see if the current author matches
        if (posts_[i].getPostAuthor() == post_author)
        {
            // Check if any user has liked the post
            for (int j = 0; j < num_users_; j++)
            {
                //checks to see if likes at current position is > 0
                if (users_[j].getLikesAt(i) > 0)
                {
                    counter++;
                    has_likes = true;
                }
                
                //set the no_views to false
                if (no_views && users_[j].getLikesAt(i) >= 0)
                {
                    no_views = false;
                }
            }
        }
    }

    // Return -1 if no one has viewed the post
    if (no_views)
    {
        return -1;
    }
    else if (!has_likes)
    {
        return 0;
    }

    // Return the number of unique likes
    return counter;
}
