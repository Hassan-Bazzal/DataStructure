#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cstdio>

using namespace std;


struct related_Pages {
    int R_ID;
    string URL;
    string title;
    related_Pages* next;
};

struct Page {
    int P_ID;
    string URL;
    string title;
    time_t visitedAt;
    Page* prev, * next;
    related_Pages* rP_head;
};

struct pages_History {
    Page* head, * tail;
};

struct bookMarkNode {
    Page* page;
    bool favorite;
    int visitCount;
    time_t lastVisited;
    bookMarkNode* prev, * next;
};

struct bookMarkList {
    bookMarkNode* head, * tail;
};

void incrementBookmarkVisit(bookMarkList& bookmarks, Page* page);


time_t parseDateTime(const string& dateTimeStr) {
    if (dateTimeStr == "N/A" || dateTimeStr.empty()) return 0;

    struct tm tm {};

    if (sscanf_s(dateTimeStr.c_str(), "%d/%d/%d %d:%d",
        &tm.tm_mday, &tm.tm_mon, &tm.tm_year, &tm.tm_hour, &tm.tm_min) != 5) {
        return 0;
    }

    tm.tm_mon -= 1;
    tm.tm_year -= 1900;
    tm.tm_sec = 0;
    tm.tm_isdst = -1;

#if defined(_MSC_VER)

    time_t t = _mkgmtime(&tm);
#else

    time_t t = timegm(&tm);
#endif

    return t;
}
time_t fixLocalOffset(time_t t) {
    return t + 2 * 3600;
}

void addPage(pages_History& history, int id, string url, string title, string datetime) {
    Page* newPage = new Page{ id, url, title, parseDateTime(datetime), nullptr, nullptr, nullptr };
    if (!history.head) history.head = history.tail = newPage;
    else {
        history.tail->next = newPage;
        newPage->prev = history.tail;
        history.tail = newPage;
    }
}
void addNewRelatedPage(Page* page, string url, string title) {
    int id = (page->rP_head) ? page->rP_head->R_ID + 1 : 500 + page->P_ID;
    related_Pages* r = new related_Pages{ id, url, title, nullptr };
    if (!page->rP_head) page->rP_head = r;
    else {
        related_Pages* cur = page->rP_head;
        while (cur->next) cur = cur->next;
        cur->next = r;
    }
}

void addRelatedPage(Page* page, int id, string url, string title) {
    related_Pages* r = new related_Pages{ id, url, title, nullptr };
    if (!page->rP_head) page->rP_head = r;
    else {
        related_Pages* cur = page->rP_head;
        while (cur->next) cur = cur->next;
        cur->next = r;
    }
}
time_t getCurrentTime() {
    return time(nullptr);
}
void addBookmark(bookMarkList& bmlist, Page* page, bool fav, int count, string datetime) {
    bookMarkNode* bm = new bookMarkNode{ page, fav, count, parseDateTime(datetime), nullptr, nullptr };
    if (!bmlist.head) bmlist.head = bmlist.tail = bm;
    else {
        bmlist.tail->next = bm;
        bm->prev = bmlist.tail;
        bmlist.tail = bm;
    }
}
void addNewBookmark(bookMarkList& bmlist, Page* page, bool fav, int count) {
    bookMarkNode* bm = new bookMarkNode{ page, fav, count,fixLocalOffset(time(nullptr)), nullptr, nullptr };
    if (!bmlist.head) bmlist.head = bmlist.tail = bm;
    else {
        bmlist.tail->next = bm;
        bm->prev = bmlist.tail;
        bmlist.tail = bm;
    }
}
Page* openPage(pages_History& history, Page* newPage, int numRelated) {

    if (!history.head) {
        history.head = history.tail = newPage;
    }
    else if (history.tail) {
        history.tail->next = newPage;
        newPage->prev = history.tail;
        history.tail = newPage;
    }
    for (int i = 0; i < numRelated; i++) {
        string rURL, rTitle;
        cout << "Enter related page #" << (i + 1) << " URL: ";
        getline(cin, rURL);
        cout << "Enter related page #" << (i + 1) << " Title: ";
        getline(cin, rTitle);

        addNewRelatedPage(newPage, rURL, rTitle);
    }


    return newPage;

}
void deleteBookmarkByTitle(bookMarkList& bookmarks, const string& title) {
    if (!bookmarks.head) {
        cout << "No bookmarks available.\n";
        return;
    }

    bookMarkNode* current = bookmarks.head;

    while (current != nullptr) {
        if (current->page->title == title) {


            if (bookmarks.head == bookmarks.tail) {
                delete bookmarks.head;
                bookmarks.head = bookmarks.tail = nullptr;
            }

            else if (current == bookmarks.head) {
                bookmarks.head = current->next;
                bookmarks.head->prev = nullptr;
                delete current;
            }

            else if (current == bookmarks.tail) {
                bookmarks.tail = current->prev;
                bookmarks.tail->next = nullptr;
                delete current;
            }

            else {
                current->prev->next = current->next;
                current->next->prev = current->prev;
                delete current;
            }

            cout << "Bookmark \"" << title << "\" deleted successfully.\n";
            return;
        }

        current = current->next;
    }

    cout << "Bookmark with title \"" << title << "\" not found.\n";
}



void parseInputFile(pages_History& history, bookMarkList& bookmarks) {
    string filename = "C:/Users/pc/Desktop/DataStructProject/DataStructureProject-HassanBazzal-HoudaHousseini/DataStructureProject-HassanBazzal-HoudaHousseini/input.txt";
    ifstream file(filename);
    if (!file) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }

    string line;
    Page* currentPage = nullptr;

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);

        if (line[0] == '-') {
            int id;
            string url, title, datetime;
            char comma;
            ss.ignore(1, '-');
            ss >> id >> comma;
            getline(ss, url, ',');
            getline(ss, title, ',');
            getline(ss, datetime);


            url.erase(0, url.find_first_not_of(" "));
            title.erase(0, title.find_first_not_of(" "));
            datetime.erase(0, datetime.find_first_not_of(" "));

            addPage(history, id, url, title, datetime);
            currentPage = history.tail;
        }

        else if (line[0] == '*') {
            int id;
            string url, title;
            char comma;
            ss.ignore(1, '*');
            ss >> id >> comma;
            getline(ss, url, ',');
            getline(ss, title);

            url.erase(0, url.find_first_not_of(" "));
            title.erase(0, title.find_first_not_of(" "));

            if (currentPage) addRelatedPage(currentPage, id, url, title);
        }

        else if (line[0] == '#') {
            string favStr, datetime;
            int visits;
            char comma;
            ss.ignore(1, '#');
            getline(ss, favStr, ',');
            ss >> visits >> comma;
            getline(ss, datetime);

            bool fav = (favStr.find("yes") != string::npos);
            datetime.erase(0, datetime.find_first_not_of(" "));

            if (currentPage) addBookmark(bookmarks, currentPage, fav, visits, datetime);
        }
    }

    file.close();
    cout << " File parsed successfully.\n";
}
void deleteBookmarkForPage(bookMarkList& bookmarks, Page* pageToDelete) {
    bookMarkNode* current = bookmarks.head;

    while (current != nullptr) {
        if (current->page == pageToDelete) {
            bookMarkNode* nextNode = current->next;

            if (current == bookmarks.head && current == bookmarks.tail) {
                bookmarks.head = bookmarks.tail = nullptr;
            }
            else if (current == bookmarks.head) {
                bookmarks.head = current->next;
                bookmarks.head->prev = nullptr;
            }
            else if (current == bookmarks.tail) {
                bookmarks.tail = current->prev;
                bookmarks.tail->next = nullptr;
            }
            else {
                current->prev->next = current->next;
                current->next->prev = current->prev;
            }

            delete current;
            current = nextNode;
        }
        else {
            current = current->next;
        }
    }
}


void openBookmark(bookMarkList& bookmarks) {
    if (!bookmarks.head) {
        cout << "No bookmarks available.\n";
        return;
    }

    cin.ignore();
    string keyword;
    cout << "Enter bookmark URL or Title to open: ";
    getline(cin, keyword);

    bookMarkNode* current = bookmarks.head;

    while (current != nullptr) {
        if (current->page->URL == keyword || current->page->title == keyword) {

            cout << "\nOpening bookmark...\n";
            cout << "Title: " << current->page->title << endl;
            cout << "URL: " << current->page->URL << endl;


            current->visitCount++;
            current->lastVisited = time(nullptr);

            cout << "Visit Count Updated: " << current->visitCount << endl;
            return;
        }
        current = current->next;
    }

    cout << "Bookmark not found.\n";
}


bookMarkList getMostRecentBookmarks(bookMarkList& bookmarks, int n) {
    bookMarkList recent;
    recent.head = recent.tail = nullptr;

    for (bookMarkNode* b = bookmarks.head; b != nullptr; b = b->next) {

        bookMarkNode* newNode = new bookMarkNode{
            b->page, b->favorite, b->visitCount, b->lastVisited, nullptr, nullptr
        };


        if (!recent.head) {
            recent.head = recent.tail = newNode;
        }
        else if (newNode->lastVisited >= recent.head->lastVisited) {

            newNode->next = recent.head;
            recent.head->prev = newNode;
            recent.head = newNode;
        }
        else {

            bookMarkNode* cur = recent.head;
            while (cur->next && cur->next->lastVisited > newNode->lastVisited)
                cur = cur->next;

            newNode->next = cur->next;
            if (cur->next)
                cur->next->prev = newNode;
            else
                recent.tail = newNode;
            newNode->prev = cur;
            cur->next = newNode;
        }


        int count = 0;
        bookMarkNode* tmp = recent.head;
        while (tmp) {
            count++;
            if (count > n) {

                bookMarkNode* toDelete = recent.tail;
                recent.tail = recent.tail->prev;
                recent.tail->next = nullptr;
                delete toDelete;
                break;
            }
            tmp = tmp->next;
        }
    }

    return recent;
}
void removeLeastVisitedBookmark(bookMarkList& bookmarks) {
    if (!bookmarks.head) {
        cout << "No bookmarks to remove.\n";
        return;
    }


    bookMarkNode* current = bookmarks.head;
    bookMarkNode* leastVisited = bookmarks.head;

    while (current != nullptr) {
        if (current->visitCount < leastVisited->visitCount)
            leastVisited = current;
        current = current->next;
    }

    cout << "Removing least visited bookmark: "
        << leastVisited->page->title
        << " (Visits: " << leastVisited->visitCount << ")\n";


    if (bookmarks.head == bookmarks.tail) {
        delete bookmarks.head;
        bookmarks.head = bookmarks.tail = nullptr;
        return;
    }

    if (leastVisited == bookmarks.head) {
        bookmarks.head = bookmarks.head->next;
        delete bookmarks.head->prev;
        bookmarks.head->prev = nullptr;
        return;
    }

    if (leastVisited == bookmarks.tail) {
        bookmarks.tail = bookmarks.tail->prev;
        delete bookmarks.tail->next;
        bookmarks.tail->next = nullptr;
        return;
    }


    leastVisited->prev->next = leastVisited->next;
    leastVisited->next->prev = leastVisited->prev;
    delete leastVisited;
}
related_Pages* getMostRelatedPage(const pages_History& history) {
    if (!history.head) return nullptr;


    related_Pages* tempHead = nullptr;
    related_Pages* tempTail = nullptr;

    for (Page* p = history.head; p != nullptr; p = p->next) {
        for (related_Pages* r = p->rP_head; r != nullptr; r = r->next) {


            related_Pages* copy = new related_Pages{
                r->R_ID,
                r->URL,
                r->title,
                nullptr
            };

            if (!tempHead) {
                tempHead = tempTail = copy;
            }
            else {
                tempTail->next = copy;
                tempTail = copy;
            }
        }
    }

    if (!tempHead) return nullptr;


    related_Pages* mostRelated = nullptr;
    int maxCount = 0;

    for (related_Pages* outer = tempHead; outer != nullptr; outer = outer->next) {
        int count = 0;


        for (related_Pages* inner = tempHead; inner != nullptr; inner = inner->next) {
            if (outer->URL == inner->URL)
                count++;
        }

        if (count > maxCount) {
            maxCount = count;
            mostRelated = outer;
        }
    }


    related_Pages* result = nullptr;
    if (mostRelated) {
        result = new related_Pages{
            mostRelated->R_ID,
            mostRelated->URL,
            mostRelated->title,
            nullptr
        };
    }


    related_Pages* cur = tempHead;
    while (cur) {
        related_Pages* next = cur->next;
        delete cur;
        cur = next;
    }

    return result;
}

void deleteRelatedPages(Page* page) {
    if (!page || !page->rP_head) return;

    related_Pages* current = page->rP_head;
    while (current != nullptr) {
        related_Pages* next = current->next;
        delete current;
        current = next;
    }

    page->rP_head = nullptr;
}
void deletePage(pages_History& history, bookMarkList& bookmarks, Page* targetPage) {
    if (!targetPage) return;

    bookMarkNode* currentNode;
    for (currentNode = bookmarks.head; currentNode != NULL; ) {
        if (currentNode->page == targetPage) {
            if (bookmarks.head == bookmarks.tail) {
                delete bookmarks.head;
                bookmarks.head = NULL;
                bookmarks.tail = NULL;
                currentNode = NULL;
            }
            else if (currentNode == bookmarks.head) {
                bookmarks.head = bookmarks.head->next;
                delete bookmarks.head->prev;
                bookmarks.head->prev = NULL;
                currentNode = bookmarks.head;
            }
            else if (currentNode == bookmarks.tail) {
                bookmarks.tail = bookmarks.tail->prev;
                delete bookmarks.tail->next;
                bookmarks.tail->next = NULL;

                currentNode = NULL;
            }
            else {
                bookMarkNode* afterNode = currentNode->next;
                currentNode->prev->next = currentNode->next;
                currentNode->next->prev = currentNode->prev;
                delete currentNode;
                currentNode = afterNode;
            }
        }
        else {
            currentNode = currentNode->next;
        }
    }
    Page* currentPage;
    for (currentPage = history.head; currentPage != NULL; currentPage = currentPage->next) {
        if (currentPage == targetPage)	break;
    }
    if (currentPage == NULL) {
        cout << "Could not find the page to be deleted" << endl;
        return;
    }
    if (history.head == history.tail) {
        deleteRelatedPages(history.head);
        delete history.head;
        history.head = NULL;
        history.tail = NULL;
        return;
    }

    if (currentPage == history.head) {
        history.head = history.head->next;
        deleteRelatedPages(currentPage);
        delete history.head->prev;
        history.head->prev = NULL;
        return;
    }

    if (currentPage == history.tail) {
        deleteRelatedPages(currentPage);
        history.tail = history.tail->prev;

        delete history.tail->next;
        history.tail->next = NULL;
        return;

    }

    currentPage->prev->next = currentPage->next;
    currentPage->next->prev = currentPage->prev;
    deleteRelatedPages(currentPage);
    delete currentPage;
    return;

}
void deletePagesOlderThan(pages_History& history, bookMarkList& bookmarks, time_t date) {
    Page* current = history.head;

    while (current != nullptr) {
        Page* next = current->next;

        if (current->visitedAt < date) {

            deletePage(history, bookmarks, current);
        }

        current = next;
    }
}

string formatDateTime(time_t t) {
    if (t == 0) return "N/A";

    struct tm timeinfo {};
#if defined(_MSC_VER)
    gmtime_s(&timeinfo, &t);
#else
    struct tm* tmp = gmtime(&t);
    if (!tmp) return "Invalid time";
    timeinfo = *tmp;
#endif

    char buffer[32];
    if (strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M", &timeinfo) == 0) {
        return "Invalid time";
    }
    return string(buffer);
}



void displayData(pages_History& history, bookMarkList& bookmarks) {
    cout << "\n=== Pages History ===\n";
    for (Page* p = history.head; p; p = p->next) {
        cout << "[" << p->P_ID << "] " << p->title << " (" << p->URL << ")\n";
        cout << "   Visited At: " << formatDateTime(p->visitedAt) << "\n";
        for (related_Pages* r = p->rP_head; r; r = r->next)
            cout << "      -> Related: " << r->title << " (" << r->URL << ")\n";
    }

    cout << "\n=== Bookmarks ===\n";
    for (bookMarkNode* b = bookmarks.head; b; b = b->next) {
        cout << "- " << b->page->title
            << " (" << b->page->URL << ") | Favorite: "
            << (b->favorite ? "Yes" : "No")
            << " | Visits: " << b->visitCount
            << " | Last Visited: " << formatDateTime(b->lastVisited)
            << endl;
    }
}
Page* searchPageByURL(pages_History& history, const string& substring) {
    if (!history.head) {
        cout << "History is empty.\n";
        return nullptr;
    }

    Page* found = nullptr;
    for (Page* p = history.head; p != nullptr; p = p->next) {
        if (p->URL.find(substring) != string::npos) {
            cout << " Found Page by URL: [" << p->P_ID << "] "
                << p->title << " (" << p->URL << ")\n";
            found = p;
        }
    }

    if (!found)
        cout << " No pages found with URL containing \"" << substring << "\".\n";

    return found;
}
void incrementBookmarkVisit(bookMarkList& bookmarks, Page* page) {
    if (!page) return;

    bookMarkNode* current = bookmarks.head;
    while (current != nullptr) {
        if (current->page == page) {
            current->visitCount++;
            current->lastVisited = fixLocalOffset(time(nullptr));
            return;
        }
        current = current->next;
    }
}

Page* searchPageByTitle(pages_History& history, const string& substring) {
    if (!history.head) {
        cout << "History is empty.\n";
        return nullptr;
    }

    Page* found = nullptr;
    for (Page* p = history.head; p != nullptr; p = p->next) {
        if (p->title==substring) {
            cout << " Found Page by Title: [" << p->P_ID << "] "
                << p->title << " (" << p->URL << ")\n";
            found = p;
        }
    }

    if (!found)
        cout << " No pages found with Title containing \"" << substring << "\".\n";

    return found;
}
void displayBookmarks(const bookMarkList& bookmarks) {
    if (!bookmarks.head) {
        cout << "No bookmarks available.\n";
        return;
    }

    cout << "\n=== Bookmarks ===\n";

    for (bookMarkNode* b = bookmarks.head; b != nullptr; b = b->next) {
        cout << "- " << b->page->title
            << " (" << b->page->URL << ")"
            << " | Favorite: " << (b->favorite ? "Yes" : "No")
            << " | Visits: " << b->visitCount
            << " | Last Visited: " << formatDateTime(b->lastVisited)
            << endl;
    }
}



void writeToFile(pages_History& history, bookMarkList& bookmarks) {
    string filename = "C:/Users/pc/Desktop/DataStructProject/DataStructureProject-HassanBazzal-HoudaHousseini/DataStructureProject-HassanBazzal-HoudaHousseini/output.txt";
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Could not open file for writing: " << filename << endl;
        return;
    }


    for (Page* p = history.head; p != nullptr; p = p->next) {

        outFile << "-" << p->P_ID << ", "
            << p->URL << ", "
            << p->title << ", "
            << formatDateTime(p->visitedAt) << "\n";


        for (related_Pages* r = p->rP_head; r != nullptr; r = r->next) {
            outFile << "*" << r->R_ID << ", "
                << r->URL << ", "
                << r->title << "\n";
        }


        for (bookMarkNode* b = bookmarks.head; b != nullptr; b = b->next) {
            if (b->page == p) {
                outFile << "#" << (b->favorite ? "yes" : "no") << ", "
                    << b->visitCount << ", "
                    << formatDateTime(b->lastVisited) << "\n";
            }
        }
    }

    outFile.close();
    cout << "Data successfully written to " << filename << endl;
}
Page* goBack(Page* currentPage, bookMarkList& bookmarks) {
    if (!currentPage) {
        cout << "No current page to go back from.\n";
        return nullptr;
    }

    if (!currentPage->prev) {
        cout << "Already at the oldest page in history.\n";
        return currentPage;
    }

    currentPage = currentPage->prev;
    cout << "Went back to: [" << currentPage->P_ID << "] "
        << currentPage->title << " (" << currentPage->URL << ")\n";


    incrementBookmarkVisit(bookmarks, currentPage);

    return currentPage;
}

Page* goForward(Page* currentPage, bookMarkList& bookmarks) {
    if (!currentPage) {
        cout << "No current page to go forward from.\n";
        return nullptr;
    }

    if (!currentPage->next) {
        cout << "Already at the newest page in history.\n";
        return currentPage;
    }

    currentPage = currentPage->next;
    cout << "Went forward to: [" << currentPage->P_ID << "] "
        << currentPage->title << " (" << currentPage->URL << ")\n";


    incrementBookmarkVisit(bookmarks, currentPage);

    return currentPage;
}
bool isBookmarked(const bookMarkList& bookmarks, Page* page) {
    for (bookMarkNode* b = bookmarks.head; b; b = b->next) {
        if (b->page == page) return true;
    }
    return false;
}
void toggleFavorite(bookMarkList& bookmarks) {
    if (!bookmarks.head) {
        cout << "No bookmarks available.\n";
        return;
    }

    cin.ignore();
    string keyword;
    cout << "Enter bookmark URL or Title to toggle favorite: ";
    getline(cin, keyword);

    bookMarkNode* current = bookmarks.head;
    while (current != nullptr) {
        if (current->page->URL == keyword || current->page->title == keyword) {


            current->favorite = !current->favorite;

            cout << "\nBookmark updated:\n";
            cout << "- " << current->page->title
                << " (" << current->page->URL << ")\n";
            cout << "Favorite: " << (current->favorite ? "YES" : "NO") << endl;

            return;
        }
        current = current->next;
    }

    cout << "Bookmark not found.\n";
}
void displayFavoriteBookmarks(const bookMarkList& bookmarks) {
    if (!bookmarks.head) {
        cout << "No bookmarks available.\n";
        return;
    }

    cout << "\n=== Favorite Bookmarks ===\n";

    bool foundAny = false;

    for (bookMarkNode* b = bookmarks.head; b != nullptr; b = b->next) {
        if (b->favorite) {
            foundAny = true;

            cout << "- " << b->page->title
                << " (" << b->page->URL << ")"
                << " | Visits: " << b->visitCount
                << " | Last Visited: " << formatDateTime(b->lastVisited)
                << endl;
        }
    }

    if (!foundAny)
        cout << "No favorite bookmarks found.\n";
}
void freeBookmarkList(bookMarkList& list) {
    bookMarkNode* current = list.head;
    while (current != nullptr) {
        bookMarkNode* next = current->next;
        delete current;
        current = next;
    }
    list.head = list.tail = nullptr;
}
void clearHistory(pages_History& history, bookMarkList& bookmarks) {
    Page* current = history.head;

    while (current != nullptr) {
        Page* next = current->next;
        deletePage(history, bookmarks, current);
        current = next;
    }

    history.head = history.tail = nullptr;
    cout << "All browsing history has been cleared.\n";
}


int main() {
    pages_History history{ nullptr, nullptr };
    bookMarkList bookmarks{ nullptr, nullptr };

    parseInputFile(history, bookmarks);
    displayData(history, bookmarks);

    Page* currentPage = history.tail;


    int choice = -1;

    cout << "==============================" << endl;
    cout << "  Simple Browser Simulation   " << endl;
    cout << "==============================" << endl;

    do {
        cout << "\nCurrent page: ";
        if (currentPage)
            cout << "[" << currentPage->P_ID << "] "
            << currentPage->title << " (" << currentPage->URL << ")\n";
        else
            cout << "None\n";

        cout << "\n------ MENU ------" << endl;
        cout << "1. Open a new page" << endl;
        cout << "2. Remove old pages (older than a date)" << endl;
        cout << "3. Show most related page" << endl;
        cout << "4. Delete a page" << endl;
        cout << "5. Show most recent bookmarks" << endl;
        cout << "6. Search pages by substring" << endl;
        cout << "7. Remove least visited bookmark" << endl;
        cout << "8. Display all pages" << endl;
        cout << "9. Display all bookmarks" << endl;
        cout << "10. Go back" << endl;
        cout << "11. Go forward" << endl;
        cout << "12. Toggle favorite on a bookmark" << endl;
        cout << "13. Show favorite bookmarks" << endl;
        cout << "14. Clear browsing history" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number between 0 and 14.\n";
            choice = -1;
            continue;
        }
        switch (choice) {
        case 1: {
            int id, numRel;
            string url, title;

            cin.ignore();
            cout << "Enter URL: ";
            getline(cin, url);

            cout << "Enter Title: ";
            getline(cin, title);


            id = history.tail ? history.tail->P_ID + 1 : 100;
            time_t now = fixLocalOffset(time(nullptr));

            Page* newPage = new Page{ id, url, title, now, nullptr, nullptr, nullptr };

            do {
                cout << "Enter number of related pages: ";
                cin >> numRel;
                if (cin.fail() || numRel < 0) {
                    cout << " Invalid input. Please enter a non-negative integer.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    numRel = -1;
                }
                else {
                    cin.ignore(10000, '\n');
                }
            } while (numRel < 0);

            openPage(history, newPage, numRel);
            incrementBookmarkVisit(bookmarks, newPage);
            cout << " Page added successfully.\n";

            char addToBM;
            cout << "Do you want to add this page to bookmarks? (y/n): ";
            cin >> addToBM;

            if (addToBM == 'y' || addToBM == 'Y') {
                bool fav = false;
                int visits = 1;



                if (!isBookmarked(bookmarks, newPage)) {
                    addNewBookmark(bookmarks, newPage, fav, visits);
                    cout << " Page added to bookmarks.\n";
                }
                else {
                    cout << "This page is already bookmarked.\n";
                }
            }

            currentPage = newPage;
            break;
        }


        case 2: {
            string dt;
            cout << "Enter cutoff date and time (DD/MM/YYYY HH:MM): ";
            cin.ignore();
            getline(cin, dt);

            time_t cutoff = parseDateTime(dt);


            int before = 0;
            for (Page* p = history.head; p; p = p->next)
                before++;


            deletePagesOlderThan(history, bookmarks, cutoff);


            int after = 0;
            for (Page* p = history.head; p; p = p->next)
                after++;

            if (before == after) {
                cout << "No pages older than the given date were found.\n";
            }
            else if (after == 0) {
                cout << "All pages older than the given date were deleted.\n";
                currentPage = nullptr;
            }
            else {
                cout << (before - after) << " page(s) deleted.\n";


                bool stillExists = false;
                for (Page* p = history.head; p; p = p->next) {
                    if (p == currentPage) {
                        stillExists = true;
                        break;
                    }
                }


                if (!stillExists) {
                    currentPage = history.head;
                }
            }

            break;
        }



        case 3: {
            related_Pages* r = getMostRelatedPage(history);
            if (r) {
                cout << "Most related page:\n";
                cout << "   ID: " << r->R_ID << "\n";
                cout << "   Title: " << r->title << "\n";
                cout << "   URL: " << r->URL << "\n";
                delete r;
            }
            else {
                cout << "No related pages found.\n";
            }
            break;
        }


        case 4: {
            int ch;
            Page* targetPage = nullptr;
            do {
                cout << "Delete by:\n1. Page title\n2. URL\nEnter choice: ";
                cin >> ch;
                switch (ch) {
                case 1: {
                    string title;
                    cin.ignore();
                    cout << "Enter Page Title to delete: ";
                    getline(cin, title);
                    targetPage = searchPageByTitle(history, title);
                    break;
                }
                case 2: {
                    string url;
                    cin.ignore();
                    cout << "Enter Page URL to delete: ";
                    getline(cin, url);
                    targetPage = searchPageByURL(history, url);
                    break;
                }
                }
            } while (ch != 1 && ch != 2);
            if (targetPage) {

                Page* next = targetPage->next;
                Page* prev = targetPage->prev;

                deletePage(history, bookmarks, targetPage);


                if (currentPage == targetPage) {
                    if (next) currentPage = next;
                    else if (prev) currentPage = prev;
                    else currentPage = nullptr;
                }
            }

            cout << " Page deleted .\n";
            break;

        }

        case 5: {
            int n;
            cout << "How many recent bookmarks to show? ";
            cin >> n;

            if (n <= 0) {
                cout << "Please enter a positive number.\n";
                break;
            }

            bookMarkList recent = getMostRecentBookmarks(bookmarks, n);

            cout << "\n=== Most Recent Bookmarks ===\n";
            displayBookmarks(recent);


            freeBookmarkList(recent);

            break;
        }


        case 6: {
            string keyword;
            cin.ignore();
            cout << "Enter substring to search: ";
            getline(cin, keyword);

            Page* found = searchPageByURL(history, keyword);

            if (found) {
                cout << "Opening page...\n";
                if (isBookmarked(bookmarks, found))
                    incrementBookmarkVisit(bookmarks, found);
                currentPage = found;
            }
            break;
        }

        case 7:
            removeLeastVisitedBookmark(bookmarks);
            cout << " Least visited bookmark removed.\n";
            break;

        case 8:
            cout << "\n--- Pages in History ---\n";
            displayData(history, bookmarks);
            break;

        case 9: {
            cout << "\n--- Bookmarks ---\n";
            displayBookmarks(bookmarks);

            char choice;
            cout << "\nd. Delete bookmark by title\n";
            cout << "o. Open bookmark\n";
            cout << "Enter choice (d/o/anything else to cancel): ";
            cin >> choice;

            if (choice == 'd' || choice == 'D') {
                cin.ignore();
                string title;
                cout << "Enter bookmark title to delete: ";
                getline(cin, title);
                deleteBookmarkByTitle(bookmarks, title);
            }
            else if (choice == 'o' || choice == 'O') {
                openBookmark(bookmarks);
            }

            break;
        }
        case 10: {
            currentPage = goBack(currentPage, bookmarks);
            break;
        }
        case 11: {
            currentPage = goForward(currentPage, bookmarks);
            break;
        }
        case 12: {
            toggleFavorite(bookmarks);
            break;
        }
        case 13:
            displayFavoriteBookmarks(bookmarks);
            break;
        case 14:
            clearHistory(history, bookmarks);
            cout << " Browsing history cleared.\n";
            currentPage = nullptr;
            break;

        case 0:
            cout << "Exiting program...\n";
            break;

        default:
            cout << " Invalid choice, try again.\n";
        }

    } while (choice != 0);
    writeToFile(history, bookmarks);
    return 0;
}
