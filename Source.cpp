#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class pages {

private:
    string pageid;
    string title;

public:
    pages(string id, string t) {
        pageid = id;
        title = t;
    }
    string getid() { return pageid; }
    string gettitle() { return title; }

    string extracttitle(const string& pgid) {
        ifstream file("pagesname.txt");
        string line;
        while (getline(file, line)) {
            string pageid = "", title = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ') {
                pageid += line[i++];
            }
            i++;

            while (i < line.length()) {
                title += line[i++];
            }

            if (pageid == pgid) {
                file.close();
                return title;
            }
        }

        file.close();
        return "unknown"; // Return after file ends
    }
};

class User {
    string id;
    string name;
    string filename = "users.txt";
    string filename2 = "friends.txt";

    User** friends;     
    int friendCount;     
    int friendCapacity;  

    pages** likedpages;
    int pagelikecount;
    int pageCapacity;

public:
    User(string identity, string n)
        : id(identity), name(n), friends(nullptr), likedpages(nullptr), friendCount(0), friendCapacity(0), pagelikecount(0), pageCapacity(0){}
    ~User() {
        delete[] friends;
        delete[] likedpages;
    }
    string getid() { return id; }
    string getname() { return name; }

    bool isFriend(const string& friendId) {
        loadUserFriends();  // Ensure friends are loaded
        for (int i = 0; i < friendCount; i++) {
            if (friends[i]->getid() == friendId) {
                return true;
            }
        }
        return false;
    }
    void loadUserFriends() {
        ifstream file("friends.txt");
        string line;

        while (getline(file, line)) {
            string currentId = "";
            int i = 0;

            // Extract user ID (first word)
            while (i < line.length() && line[i] != ' ') {
                currentId += line[i];
                i++;
            }

            if (currentId == id) {
                i++; // skip the space after ID
                // Count friends first
                int count = 0;
                for (int j = i; j < line.length(); j++) {
                    if (line[j] == ' ') count++;
                }
                count++; //last id

                friendCount = count;
                friends = new User * [friendCount];

                // Now extract friends
                string word = "";
                int index = 0;

                while (i <= line.length()) {
                    char c;

                    if (i == line.length()) {
                        c = ' ';
                    }
                    else {
                        c = line[i];
                    }

                    if (c != ' ') {
                        word += c;
                    }
                    else {
                        friends[index++] = new User(word, "");
                        word = "";
                    }
                    i++;
                }

                break;
            }
        }

        file.close();
    }
    void extractUserInfo(string& line, string& idOut, string& fnameOut, string& lnameOut) {
        string word = "";
        int spaceCount = 0;
        int i = 0;

        while (i <= line.length()) {
            char c;
            if (i == line.length()) {
                c = ' ';
            }
            else {
                c = line[i];
            }

            if (c != ' ') {
                word += c;
            }
            else {
                if (spaceCount == 0) {
                    idOut = word;
                }
                else if (spaceCount == 1) {
                    fnameOut = word;
                }
                else if (spaceCount == 2) {
                    lnameOut = word;
                    break;
                }
                word = "";
                spaceCount++;
            }
            i++;
        }
    }
    void displayFriends() {
        loadUserFriends();  

        if (friends == nullptr || friendCount == 0) {
            cout << "No friends found. Click Add friends to make new friends\n";
            return;
        }

        ifstream file(filename);
        cout << "\n--- Your Friends ---\n";
        string line;

        while (getline(file, line)) {
            string fileID = "", fname = "", lname = "";
            extractUserInfo(line, fileID, fname, lname);

            for (int j = 0; j < friendCount; j++) {
                if (friends[j]->getid() == fileID) {
                    cout << fname << " " << lname << "\n";
                    break;
                }
            }
        }

        file.close();
    }
    void addFriendByName() {
        loadUserFriends(); // Ensure friends are loaded

        ifstream userFile(filename);
        string line;
        bool hasOptions = false;

        cout << "\n--- Add New Friend ---\n";

        while (getline(userFile, line)) {
            string fileID = "", fname = "", lname = "";
            extractUserInfo(line, fileID, fname, lname);

            if (fileID == id) continue;  // skip self

            bool isAlreadyFriend = false;
            for (int i = 0; i < friendCount; i++) {
                if (friends[i]->getid() == fileID) {
                    isAlreadyFriend = true;
                    break;
                }
            }

            if (!isAlreadyFriend) {
                cout << fileID << ": " << fname << " " << lname << "\n";
                hasOptions = true;
            }
        }

        userFile.close();

        if (!hasOptions) {
            cout << "You are already friends with everyone.\n";
            return;
        }

        string friendToAdd;
        cout << "Enter user ID to add as friend: ";
        cin >> friendToAdd;

        // Check if selected user is valid
        ifstream userCheck(filename);
        bool validUser = false;
        while (getline(userCheck, line)) {
            string fileID, fname, lname;
            extractUserInfo(line, fileID, fname, lname);
            if (fileID == friendToAdd && fileID != id) {
                validUser = true;
                break;
            }
        }
        userCheck.close();

        if (!validUser) {
            cout << "Invalid ID.\n";
            return;
        }

        // Append to friends file
        ifstream file(filename2);
        ofstream temp("temp.txt");
        bool updated = false;
        while (getline(file, line)) {
            string lineID = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') {
                lineID += line[i++];
            }

            if (lineID == id) {
                line += " " + friendToAdd;
                updated = true;
            }

            temp << line << "\n";
        }
        file.close();
        temp.close();

        remove("friends.txt");
        rename("temp.txt", "friends.txt");

        if (updated)
            cout << "Friend added successfully!\n";
    }


    string findPageNameById(const string& pageID) {
        ifstream pageFile("pagesname.txt");
        string line;

        while (getline(pageFile, line)) {
            string pageid = "", pname = "";
            int i = 0;

            // Extract page ID
            while (i < line.length() && line[i] != ' ') {
                pageid += line[i];
                i++;
            }

            if (pageid == pageID) {
                i++; // Skip space
                while (i < line.length()) {
                    pname += line[i++];
                }
                pageFile.close();
                return pname;
            }
        }

        pageFile.close();
        return "";  
    }

    void loadLikedPages() {
        ifstream file("pages.txt");
        string line;

        while (getline(file, line)) {
            string currentId = "", word = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ') {
                currentId += line[i];
                i++;
            }

            if (currentId == id) {
                i++; // skip space
                int count = 0;

                for (int j = i; j < line.length(); j++) {
                    if (line[j] == ' ') count++;
                }
                count++; //last id

                pagelikecount = count;
                likedpages = new pages * [pagelikecount];

                string word = "";
                int index = 0;

                while (i <= line.length()) {
                    char c;

                    if (i == line.length()) {
                        c = ' ';
                    }
                    else {
                        c = line[i];
                    }

                    if (c != ' ') {
                        word += c;
                    }
                    else {
                        string pageName = findPageNameById(word);
                        likedpages[index++] = new pages(word, pageName);
                        word = "";
                    }
                    i++;
                }

                break;
            }
        }

        file.close();
    }
    void displayLikedPages() {
        loadLikedPages();
        if (pagelikecount == 0) {
            cout << "You have not liked any pages\n";
            return;
        }

        cout << "\n--- Pages You Like ---\n";
        for (int i = 0; i < pagelikecount; i++) {
            cout << likedpages[i]->getid() << " - " << likedpages[i]->gettitle() << "\n";
        }
    }


    bool checkidinfile() {
        ifstream file(filename);
        string line;

        while (getline(file, line)) {
            string word = "";
            int spaceCount = 0;
            string firstname = "", lastname = "", fileID = "";

            for (int i = 0; i <= line.length(); ++i) {
                char c;
                if (i < line.length()) {
                    c = line[i];
                }
                else {
                    c = ' '; // handle last word
                }

                if (c != ' ') {
                    word += c;
                }
                else {
                    spaceCount++;
                    if (spaceCount == 1) {
                        fileID = word;
                    }
                    else if (spaceCount == 2) {
                        name = word;
                    }
                    else if (spaceCount == 3) {
                        name += " " + word;
                        break;  // Done reading ID and full name
                    }
                    word = "";
                }
            }
            if (fileID == id) {
                return true;
            }
        }
        return false;
    }


    bool performLogin() {
        int count = 3;
        cout << "Enter your ID : ";
        cin >> id;
        if (checkidinfile() == true) {
            return true;
        }
        else {
            return false;
        }


    }

    string getUsernameById(const string& uid) {
        ifstream file("users.txt");
        string line;
        while (getline(file, line)) {
            string fileID = "", fname = "", lname = "";
            extractUserInfo(line, fileID, fname, lname);
            if (fileID == uid) {
                return fname + " " + lname;
            }
        }
        return "Unknown User";
    }

    void forgotid() {
        ifstream file(filename);
        string line;

        while (getline(file, line)) {
            string word = "";
            string fileID = "", name = "";
            int spaceCount = 0;

            for (int i = 0; i <= line.length(); ++i) {
                char c;
                if (i < line.length()) {
                    c = line[i];
                }
                else {
                    c = ' '; // handle last word
                }

                if (c != ' ') {
                    word += c;
                }
                else {
                    spaceCount++;
                    if (spaceCount == 1) {
                        fileID = word;
                    }
                    else if (spaceCount == 2) {
                        name = word;
                    }
                    else if (spaceCount == 3) {
                        name += " " + word;
                        break;  // Done reading ID and full name
                    }
                    word = "";
                }
            }

            cout << "\nID: " << fileID << ", Name: " << name;
        }
    }

};
class post {

private:
    string tid;
    string text;
    int numlikes;
    User** Likedarray;
    int likecount;
    string dateshare;

    string filename = "posts.txt";
public:

    void displaypost(User* loggedInUser) {
        ifstream file("posts.txt");
        string line;
        User u("", "");

        cout << "\n--- All Posts (Friends Only) ---\n";

        while (getline(file, line)) {
            string pageid = "", uid = "", status = "", message = "", memorymsg = "", date = "";
            string activityType = "", activityValue = "";
            int i = 0;

            // Post ID
            while (i < line.length() && line[i] != ' ')
                pageid += line[i++];
            i++;

            // User ID
            while (i < line.length() && line[i] != ' ')
                uid += line[i++];

            // ✅ Friend check
            if (uid != loggedInUser->getid() && !loggedInUser->isFriend(uid)) {
                continue;  // Skip post if not from self or friend
            }

            i++;

            // Status or memory tag
            while (i < line.length() && line[i] != ' ')
                status += line[i++];
            i++;

            // Username
            string username = u.getUsernameById(uid);

            // Activity extraction for normal posts
            string word = "";
            while (i < line.length() && line[i] != '"') { // extract activity
                if (line[i] != ' ') word += line[i];
                else {
                    if (word == "is") {
                        word = "";
                        i++;
                        continue;
                    }
                    if (word == "feeling" || word == "thinking" || word == "Making" || word == "celebrating") {
                        activityType = word;
                        word = "";
                        i++;
                        while (i < line.length() && line[i] != '"') {
                            if (line[i] != ' ')
                                activityValue += line[i];
                            else
                                break;
                            i++;
                        }
                        break;
                    }
                    word = "";
                }
                i++;
            }

            // Skip to message
            while (i < line.length() && line[i] != '"')
                i++;
            i++;
            while (i < line.length() && line[i] != '"')
                message += line[i++];
            i++;

            // Extract date
            while (i < line.length() && line[i] == ' ')
                i++;
            while (i < line.length())
                date += line[i++];

            // ✅ Display post
            cout << "\nPost ID: " << pageid << "\n";
            cout << "Posted by: " << username << "\n";

            if (activityType != "") {
                string displayActivity = "";
                if (activityType == "feeling") displayActivity = "Is Feeling";
                else if (activityType == "thinking") displayActivity = "Is Thinking About";
                else if (activityType == "Making") displayActivity = "Is Making";
                else if (activityType == "celebrating") displayActivity = "Is Celebrating";
                cout << "Activity: " << displayActivity << " " << activityValue << "\n";
            }
            cout << "Message: " << message << "\n";
            cout << "Date: " << date << "\n";

            // Comments
            ifstream cfile("comments.txt");
            string cline;
            bool hasComment = false;

            while (getline(cfile, cline)) {
                string cid = "", cuid = "", ctext = "";
                int j = 0;
                while (j < cline.length() && cline[j] != ' ')
                    cid += cline[j++];
                j++;
                while (j < cline.length() && cline[j] != ' ')
                    cuid += cline[j++];
                j++;
                if (cline[j] == '"') j++;
                while (j < cline.length() && cline[j] != '"')
                    ctext += cline[j++];

                if (cid == pageid) {
                    if (!hasComment) {
                        cout << "Comments:\n";
                        hasComment = true;
                    }
                    string commenter = u.getUsernameById(cuid);
                    cout << "  " << commenter << " Commented \"" << ctext << "\"\n";
                }
            }
            cfile.close();
        }

        file.close();
    }

    void viewPostDetails(const string& postId, const string& userId) {
        // Count likes
        int likeCount = 0;
        ifstream lfile("likes.txt");
        string line;
        while (getline(lfile, line)) {
            string pageid = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ')
            {
                pageid += line[i++];
            }
            if (pageid == postId)
            {
                likeCount++;
            }
        }
        lfile.close();

        cout << "\nTotal Likes : " << likeCount << "\n";

        char usersliked;
        cout << "Do you want to see who liked this post? (y/n) : ";
        cin >> usersliked;
        if (usersliked == 'y' || usersliked == 'Y') {
            viewLikes(postId);
        }

        char likeChoice;
        cout << "Do you want to like this post? (y/n): ";
        cin >> likeChoice;
        if (likeChoice == 'y' || likeChoice == 'Y') {
            likePost(postId, userId);
        }

        // Display comments
        ifstream file("comments.txt");
        bool found = false;
        cout << "--- Comments ---\n";

        while (getline(file, line)) {
            string pageid = "", uid = "", comment = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ')
            {
                pageid += line[i++];
            }
            i++;
            while (i < line.length() && line[i] != ' ')
            {
                uid += line[i++];
            }
            i++;

            if (line[i] == '"') i++;
            while (i < line.length() && line[i] != '"')
            {
                comment += line[i++];
            }

            if (pageid == postId) {
                User u("", "");
                string username = u.getUsernameById(uid);
                cout << username << " Commented " << "\"" << comment << "\"\n";
                found = true;
            }
        }

        if (!found) {
            cout << "No comments yet.\n";
        }

        file.close();

        char addComment;
        cout << "Do you want to comment on this post? (y/n): ";
        cin >> addComment;
        if (addComment == 'y' || addComment == 'Y') {
            addCommentToPost(postId, userId);
        }
    }
    void viewLikes(const string& postId) {
        ifstream file("likes.txt");
        string line;
        User u("", "");
        bool found = false;

        cout << "\n--- Users who liked post " << postId << " ---\n";

        while (getline(file, line)) {
            string pageid = "", uid = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ') pageid += line[i++];
            i++;
            while (i < line.length() && line[i] != ' ') uid += line[i++];

            if (pageid == postId) {
                string uname = u.getUsernameById(uid);
                cout << uname << "\n";
                found = true;
            }
        }

        if (!found) {
            cout << "No likes yet.\n";
        }

        file.close();
    }
    void likePost(const string& postId, const string& userId) {
        ifstream likeFile("likes.txt");
        string line;
        bool alreadyLiked = false;

        while (getline(likeFile, line)) {
            string pageid = "", uid = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ')
            {
                pageid += line[i++];
            }
            i++;
            while (i < line.length() && line[i] != ' ')
            {
                uid += line[i++];
            }

            if (pageid == postId && uid == userId) {
                alreadyLiked = true;
                break;
            }
        }
        likeFile.close();

        if (alreadyLiked) {
            cout << "You have already liked this post\n";
            return;
        }

        ofstream likeOut("likes.txt", ios::app);

        likeOut << postId << " " << userId << "\n";
        likeOut.close();

        cout << "You liked the post\n";
    }
    void addCommentToPost(const string& postId, const string& userId) {
        string commentText;
        cin.ignore();
        cout << "Enter your comment: ";
        getline(cin, commentText);

        ofstream file("comments.txt", ios::app);

        file << postId << " " << userId << " \"" << commentText << "\"\n";
        file.close();

        cout << "Comment added successfully\n";
    }
    void displayUserPosts(const string& userId) {
        ifstream file("userposts.txt");
        ifstream sharedFile("shared.txt");

        User u("", "");
        string line;
        bool found = false;

        cout << "\n--- Your Posts ---\n";

        // 1. Display shared memories first
        string sharedLine;
        while (getline(sharedFile, sharedLine)) {
            string uid = "", sharedId = "", originalPostId = "", sharedMsg = "", sharedDate = "";
            int i = 0;

            while (i < sharedLine.length() && sharedLine[i] != ' ')
            {
                uid += sharedLine[i++];
            }
            i++;
            if (uid != userId)
            {
                continue;
            }

            found = true;

            while (i < sharedLine.length() && sharedLine[i] != ' ')
            {
                sharedId += sharedLine[i++];
            }
            i++;
            while (i < sharedLine.length() && sharedLine[i] != ' ')
            {
                originalPostId += sharedLine[i++];
            }
            i++;

            if (sharedLine[i] == '"')
            {
                i++;
            }
            while (i < sharedLine.length() && sharedLine[i] != '"')
            {
                sharedMsg += sharedLine[i++];
            }
            i++;

            //while (i < sharedLine.length() && sharedLine[i] == ' ') 
            //{
            //    i++;
            //}
            while (i < sharedLine.length())
            {
                sharedDate += sharedLine[i++];
            }

            // Find original post
            ifstream orig("userposts.txt");
            string origLine = "", origMsg = "", origDate = "", origActivity = "", origVal = "", origUid = "";
            while (getline(orig, origLine)) {
                string pageid = "";
                int j = 0;
                while (j < origLine.length() && origLine[j] != ' ')
                {
                    pageid += origLine[j++];
                }

                if (pageid != originalPostId)
                {
                    continue;
                }
                j++;

                while (j < origLine.length() && origLine[j] != ' ')
                {
                    origUid += origLine[j++];
                }
                j++;

                string word = "", activityType = "", activityValue = "";
                while (i < line.length() && line[j] != '"') { // extract activity
                    if (line[j] != ' ') word += line[j];
                    else {
                        if (word == "is") {
                            word = "";
                            j++;
                            continue;
                        }
                        if (word == "feeling" || word == "thinking" || word == "Making" || word == "celebrating") {
                            activityType = word;
                            word = "";
                            j++;
                            while (i < line.length() && line[j] != '"') {
                                if (line[j] != ' ')
                                {
                                    activityValue += line[j]; //storing action eg worried/excited
                                }
                                else
                                {
                                    break;
                                }
                                j++;
                            }
                            break;
                        }
                        word = "";
                    }
                    j++;
                }

                while (j < origLine.length() && origLine[j] != '"')
                {
                    j++;
                }
                j++;
                while (j < origLine.length() && origLine[j] != '"')
                {
                    origMsg += origLine[j++];
                }
                j++;
                while (j < origLine.length())
                {
                    origDate += origLine[j++];
                }

                break;
            }
            orig.close();

            string poster = u.getUsernameById(origUid);
            string currentUser = u.getUsernameById(userId);

            cout << "\n--- Shared Memory (" << sharedId << ") ---\n";
            cout << "Shared by: " << currentUser << " on " << sharedDate << "\n";
            cout << "Message: \"" << sharedMsg << "\"\n";
            cout << "Memory from: " << poster << " on " << origDate << "\n";
            if (origActivity != "") {
                if (origActivity == "feeling") cout << "Activity: Is Feeling ";
                else if (origActivity == "thinking") cout << "Activity: Is Thinking About ";
                else if (origActivity == "Making") cout << "Activity: Is Making ";
                else if (origActivity == "celebrating") cout << "Activity: Is Celebrating ";
                cout << origVal << "\n";
            }
            cout << "Original Message: \"" << origMsg << "\"\n";
        }
        sharedFile.close();

        //Display old posts
        while (getline(file, line)) {
            string pageid = "", uid = "", message = "", date = "", activityType = "", activityValue = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ') pageid += line[i++];
            i++;
            while (i < line.length() && line[i] != ' ') uid += line[i++];
            i++;

            if (uid != userId) continue;

            found = true;

            string word = "";
            while (i < line.length() && line[i] != '"') {
                if (line[i] != ' ') word += line[i];
                else {
                    if (word == "is") { word = ""; i++; continue; }
                    if (word == "feeling" || word == "thinking" || word == "Making" || word == "celebrating") {
                        activityType = word;
                        word = ""; i++;
                        while (i < line.length() && line[i] != '"') {
                            if (line[i] != ' ') activityValue += line[i];
                            else break;
                            i++;
                        }
                        break;
                    }
                    word = "";
                }
                i++;
            }

            while (i < line.length() && line[i] != '"')
            {
                i++;
            }
            i++;
            while (i < line.length() && line[i] != '"')
            {
                message += line[i++];
            }
            i++;
            while (i < line.length())
            {
                date += line[i++];
            }

            cout << "\nPost ID: " << pageid << "\n";
            if (activityType != "") {
                if (activityType == "feeling") cout << "Activity: Is Feeling ";
                else if (activityType == "thinking") cout << "Activity: Is Thinking About ";
                else if (activityType == "Making") cout << "Activity: Is Making ";
                else if (activityType == "celebrating") cout << "Activity: Is Celebrating ";
                cout << activityValue << "\n";
            }
            cout << "Message: " << message << "\n";
            cout << "Date: " << date << "\n";
        }
        file.close();

        if (!found) {
            cout << "You have not posted or shared anything yet.\n";
        }
    }
    void shareMemory(const string& currentUserId) {
        ifstream infile("userposts.txt");
        ofstream outfile("shared.txt", ios::app);

        string shareId;
        cout << "\nEnter Post ID to share as memory : ";
        cin >> shareId;

        string line, selectedLine = "";
        while (getline(infile, line)) {
            string pageid = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') pageid += line[i++];
            if (pageid == shareId) {
                selectedLine = line;
                break;
            }
        }

        if (selectedLine == "") {
            cout << "Post not found.\n";
        }

        // Count existing shares by this user
        ifstream sharedIn("shared.txt");
        int userShareCount = 0;
        string sline;
        while (getline(sharedIn, sline)) {
            string uid = "";
            int i = 0;
            while (i < sline.length() && sline[i] != ' ')
            {
                uid += sline[i++];
            }
            if (uid == currentUserId) {
                userShareCount++;
            }
        }

        string newShareId = "s" + to_string(userShareCount + 1);

        cin.ignore();
        string newMessage;
        cout << "Enter your message to share with this memory : ";
        getline(cin, newMessage);

        string today = "14-05-2025";

        outfile << "\n" << currentUserId << " " << newShareId << " " << shareId << " \"" << newMessage << "\" " << today << "\n";

        cout << "Memory shared successfully as Shared ID " << newShareId << ".\n";

        infile.close();
        outfile.close();
        sharedIn.close();
    }
    void displayAllPagePosts(const string& pgid) {
        ifstream file("pageposts.txt");
        pages p("", "");
        string line;

        cout << "\n--- Posts from Page ID: " << pgid << " ---\n";

        bool found = false;

        while (getline(file, line)) {
            string pageid = "", postid = "", status = "", message = "", date = "", activityType = "", activityValue = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ') pageid += line[i++];
            i++;
            while (i < line.length() && line[i] != ' ') postid += line[i++];
            i++;
            while (i < line.length() && line[i] != ' ') status += line[i++];
            i++;

            if (pageid != pgid) continue; 

            found = true;

            string word = "";
            while (i < line.length() && line[i] != '"') {
                if (line[i] != ' ') word += line[i];
                else {
                    if (word == "is") { word = ""; i++; continue; }
                    if (word == "feeling" || word == "thinking" || word == "Making" || word == "celebrating") {
                        activityType = word;
                        word = "";
                        i++;
                        while (i < line.length() && line[i] != '"') {
                            if (line[i] != ' ') activityValue += line[i];
                            else break;
                            i++;
                        }
                        break;
                    }
                    word = "";
                }
                i++;
            }

            while (i < line.length() && line[i] != '"')
            {
                i++;
            }
            i++;
            while (i < line.length() && line[i] != '"') 
            {
                message += line[i++];
            }
            i++;
            while (i < line.length() && line[i] == ' ')
            {
                i++;
            }
            while (i < line.length()) 
            {
                date += line[i++];
            }

            string ptitle = p.extracttitle(pageid);

            cout << "\nPost ID: " << postid << "\n";
            cout << "Posted by: " << ptitle << "\n";
            if (activityType != "") {
                cout << "Activity: ";
                if (activityType == "feeling") cout << "Is Feeling ";
                else if (activityType == "thinking") cout << "Is Thinking About ";
                else if (activityType == "Making") cout << "Is Making ";
                else if (activityType == "celebrating") cout << "Is Celebrating ";
                cout << activityValue << "\n";
            }
            cout << "Message: " << message << "\n";
            cout << "Date: " << date << "\n";

            // Show comments for this post
            ifstream cfile("commentspage.txt");
            string cline;
            bool hasComment = false;
            User u("", "");

            while (getline(cfile, cline)) {
                string pid = "", pagid2 = "", ctext = "", uid = "";
                int j = 0;
                while (j < cline.length() && cline[j] != ' ') pid += cline[j++];
                j++;
                while (j < cline.length() && cline[j] != ' ') pagid2 += cline[j++];
                j++;
                while (j < cline.length() && cline[j] != ' ') uid += cline[j++];
                j++;
                if (cline[j] == '"') j++;
                while (j < cline.length() && cline[j] != '"') ctext += cline[j++];

                if (pid == postid && pagid2 == pageid) {
                    if (!hasComment) {
                        cout << "Comments:\n";
                        hasComment = true;
                    }
                    string commenter = u.getUsernameById(uid);
                    cout << "  " << commenter << " Commented \"" << ctext << "\"\n";
                }
            }
            cfile.close();
        }
        file.close();

        if (!found) {
            cout << "No posts found for this Page ID.\n";
        }
    }
    void viewPagePostDetails(const string& postId, const string& pageId, const string& userId) {
        User u("", "");
        int likeCount = 0;
        ifstream likeFile("likespage.txt");
        string line;
        while (getline(likeFile, line)) {
            string pid = "", pagid = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') 
            {
                pid += line[i++];
            }
            i++;
            while (i < line.length() && line[i] != ' ') 
            {
                pagid += line[i++];
            }
            i++;

            if (pid == postId && pagid == pageId) {
                string uid = "";
                while (i < line.length()) {
                    if (line[i] != ' ') {
                        uid += line[i];
                    }
                    else {
                        if (uid != "") {
                            likeCount++;
                            uid = "";
                        }
                    }
                    i++;
                }
                if (uid != "") likeCount++;
                break;
            }
        }
        likeFile.close();

        cout << "\nTotal Likes : " << likeCount << "\n";

        char usersliked;
        cout << "Do you want to see who liked this page post? (y/n) : ";
        cin >> usersliked;
        if (usersliked == 'y' || usersliked == 'Y') {
            viewPagePostLikes(postId, pageId);
        }

        char likeChoice;
        cout << "Do you want to like this page post? (y/n): ";
        cin >> likeChoice;
        if (likeChoice == 'y' || likeChoice == 'Y') {
            likePagePost(postId, pageId, userId);
        }

        char addComment;
        cout << "Do you want to comment on this page post? (y/n): ";
        cin >> addComment;
        if (addComment == 'y' || addComment == 'Y') {
            addCommentToPagePost(postId, pageId, userId);
        }
    }
    void likePagePost(const string& postId, const string& pageId, const string& userId) {
        ifstream likeFile("likespage.txt");
        ofstream tempFile("templikespage.txt");
        string line;
        bool postFound = false;
        bool alreadyLiked = false;

        while (getline(likeFile, line)) {
            string pid = "", pagid = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') pid += line[i++];
            i++;
            while (i < line.length() && line[i] != ' ') pagid += line[i++];
            i++;

            if (pid == postId && pagid == pageId) {
                postFound = true;

                string uid = "";
                for (int j = i; j <= line.length(); j++) {
                    if (j == line.length() || line[j] == ' ') {
                        if (uid == userId) {
                            alreadyLiked = true;
                            break;
                        }
                        uid = "";
                    }
                    else {
                        uid += line[j];
                    }
                }

                if (!alreadyLiked) {
                    line += " " + userId;
                }
            }

            tempFile << line << "\n";
        }
        likeFile.close();

        if (!postFound) {
            tempFile << postId << " " << pageId << " " << userId << "\n";
        }

        tempFile.close();

        remove("likespage.txt");
        rename("templikespage.txt", "likespage.txt");

        if (alreadyLiked) {
            cout << "You have already liked this page post.\n";
        }
        else {
            cout << "You liked the page post.\n";
        }
    }
    void viewPagePostLikes(const string& postId, const string& pageId) {
        ifstream likeFile("likespage.txt");
        string line;
        User u("", "");
        bool found = false;

        cout << "\n----Post Liked By----\n";

        while (getline(likeFile, line)) {
            string pid = "", pagid = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') pid += line[i++];
            i++;
            while (i < line.length() && line[i] != ' ') pagid += line[i++];
            i++;

            if (pid == postId && pagid == pageId) {
                string uid = "";
                while (i < line.length()) {
                    if (line[i] != ' ') {
                        uid += line[i];
                    }
                    else {
                        if (uid != "") {
                            string uname = u.getUsernameById(uid);
                            cout << uname << "\n";
                            uid = "";
                            found = true;
                        }
                    }
                    i++;
                }
                if (uid != "") {
                    string uname = u.getUsernameById(uid);
                    cout << uname << "\n";
                    found = true;
                }
                break; 
            }
        }
        likeFile.close();

        if (!found) {
            cout << "No likes yet for this page post.\n";
        }
    }
    void addCommentToPagePost(const string& postId, const string& pageId, const string& userId) {
        string commentText;
        cin.ignore();
        cout << "Enter your comment : ";
        getline(cin, commentText);

        ofstream file("commentspage.txt", ios::app);
        file << postId << " " << pageId << " " << userId << " \"" << commentText << "\"\n";
        file.close();

        cout << "Comment added successfully to the page post\n";
    }
};

int main() {
    int choice;
    User* loggedInUser = nullptr;
    post userhome;

    while (true) {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif

        cout << "\n====================================\n";
        cout << "         Social App Login System     \n";
        cout << "====================================\n";
        cout << "1. Login\n";
        cout << "2. Forget ID\n";
        cout << "3. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        if (choice == 1) {
#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif

            loggedInUser = new User("", "");
            if (loggedInUser->performLogin()) {
                cout << "\nLogin Successful!\n";
                cout << "Welcome : " << loggedInUser->getname() << endl;
            }
            else {
                cout << "\nID not found, Click Forget ID\n";
                delete loggedInUser;
                loggedInUser = nullptr;
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                continue;
            }
        }
        else if (choice == 2) {
#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif

            User tempUser("", "");
            tempUser.forgotid();
            cout << "\n\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            delete loggedInUser;
            break;
        }

        if (loggedInUser != nullptr) {
            int userChoice;
            do {
#ifdef _WIN32
                system("cls");
#else
                system("clear");
#endif

                cout << "\n====================================\n";
                cout << "              Home Menu              \n";
                cout << "====================================\n";
                cout << "1. View Home Page\n";
                cout << "2. View Friends\n";
                cout << "3. View Profile\n";
                cout << "4. View Liked Pages\n";
                cout << "5. Logout\n";
                cout << "Choose option: ";
                cin >> userChoice;

                switch (userChoice) {
                case 1:
#ifdef _WIN32
                    system("cls");
#else
                    system("clear");
#endif
                    userhome.displaypost(loggedInUser);
                    cout << "\nEnter Post ID to view details or leave blank to skip: ";
                    cin.ignore();
                    {
                        string selectedPostId;
                        getline(cin, selectedPostId);
                        if (!selectedPostId.empty()) {
                            userhome.viewPostDetails(selectedPostId, loggedInUser->getid());
                        }
                    }
                    cout << "\nPress Enter to continue...";
                    cin.get();
                    break;

                case 2: {
                    int friendChoice;
                    do {
#ifdef _WIN32
                        system("cls");
#else
                        system("clear");
#endif
                        cout << "\n============== Friends Menu ==============\n";
                        cout << "1. Show All Friends\n";
                        cout << "2. Add Friend by Name\n";
                        cout << "3. Back\n";
                        cout << "Choose option: ";
                        cin >> friendChoice;

                        switch (friendChoice) {
                        case 1:
#ifdef _WIN32
                            system("cls");
#else
                            system("clear");
#endif
                            loggedInUser->displayFriends();
                            break;
                        case 2:
#ifdef _WIN32
                            system("cls");
#else
                            system("clear");
#endif
                            loggedInUser->addFriendByName();
                            break;
                        case 3:
                            break;
                        default:
                            cout << "Invalid option.\n";
                            break;
                        }
                        cout << "\nPress Enter to continue...";
                        cin.ignore();
                        cin.get();
                    } while (friendChoice != 3);
                    break;
                }

                case 3: {
                    int profileChoice;
                    do {
#ifdef _WIN32
                        system("cls");
#else
                        system("clear");
#endif
                        cout << "\n=============== Profile Menu ===============\n";
                        cout << "1. View My Posts\n";
                        cout << "2. Share a Memory\n";
                        cout << "3. Back\n";
                        cout << "Choose option: ";
                        cin >> profileChoice;

                        switch (profileChoice) {
                        case 1:
#ifdef _WIN32
                            system("cls");
#else
                            system("clear");
#endif
                            userhome.displayUserPosts(loggedInUser->getid());
                            break;
                        case 2:
#ifdef _WIN32
                            system("cls");
#else
                            system("clear");
#endif
                            userhome.shareMemory(loggedInUser->getid());
                            break;
                        case 3:
                            break;
                        default:
                            cout << "Invalid option.\n";
                            break;
                        }
                        cout << "\nPress Enter to continue...";
                        cin.ignore();
                        cin.get();
                    } while (profileChoice != 3);
                    break;
                }

                case 4:
#ifdef _WIN32
                    system("cls");
#else
                    system("clear");
#endif
                    loggedInUser->displayLikedPages();
                    cout << "\nEnter Page ID to view posts: ";
                    {
                        string pageId;
                        cin >> pageId;
                        userhome.displayAllPagePosts(pageId);

                        cout << "\nEnter Post ID to view details or leave blank to skip: ";
                        cin.ignore();
                        string selectedPostId;
                        getline(cin, selectedPostId);
                        if (!selectedPostId.empty()) {
                            userhome.viewPagePostDetails(selectedPostId, pageId, loggedInUser->getid());
                        }
                    }
                    cout << "\nPress Enter to continue...";
                    cin.get();
                    break;

                case 5:
                    delete loggedInUser;
                    loggedInUser = nullptr;
                    cout << "Logged out.\n";
                    cout << "\nPress Enter to continue...";
                    cin.ignore();
                    cin.get();
                    break;

                default:
                    cout << "Invalid option.\n";
                    cout << "\nPress Enter to continue...";
                    cin.ignore();
                    cin.get();
                    break;
                }
            } while (loggedInUser != nullptr);
        }
    }
    return 0;
}
