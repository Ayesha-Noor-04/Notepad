//---- AYESHA NOOR
//     23I-0736
//    A 03

#include <iostream>
#include <Windows.h>
#include <fstream>
#include<conio.h>               //used only for getch 
using namespace std;

void gotoxy(int x, int y)
{
    COORD c = { (short)x, (short)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

//---------------- custom string functions (to be used on char ptrs) 
class customString
{
public:
    // to copy
    void customStrCpy(char* dest, const char* src)
    {
        if (src == nullptr || dest == nullptr) {
            return; // Return if either pointer is null
        }

        while (*src != '\0')
        {
            *dest = *src;
            dest++;
            src++;
        }
        *dest = '\0';
    }

    // finding length
    int customStrLen(const char* str)
    {
        if (str == nullptr)  
            return 0;

        int length = 0;
        while (*str)
        {
            length++;
            str++;
        }

        return length;
    }

    // for inputting
    void customStrInput(char* str)
    {
        char c;
        int index = 0;
        while ((c = getchar()) != '\n' && c != EOF)
        {
            str[index++] = c;
        }
        str[index] = '\0';
    }

    // cpmaparing
    bool customStrCmp(const char* str1, const char* str2)
    {
        while (*str1 && *str2)
        {
            if (*str1 != *str2)
            {
                return false;
            }
            str1++;
            str2++;
        }
        return (*str1 == '\0' && *str2 == '\0');
    }

    void custom_strncpy(char* dest, const char* src, size_t num) {
        size_t i = 0;

        // Copy up to num characters or until we reach the null terminator in the source string
        while (i < num && src[i] != '\0') {
            dest[i] = src[i];
            i++;
        }

        // If the source string is shorter than num, pad the destination with null characters
        while (i < num) {
            dest[i] = '\0';
            i++;
        }
    }
};
customString customStringobj;

//-------------------- node class for each character of the notepad
class Node
{
public:
    char val;
    Node* next;
    Node* prev;
    Node* up;
    Node* down;

    Node(char v)
    {
        this->val = v;
        this->up = nullptr;
        this->down = nullptr;
        this->next = nullptr;
        this->prev = nullptr;
    }

    /*~Node()
    {
        delete next;
        delete prev;
        delete up;
        delete down;
    }*/
};

// each node in the chilli milli tree has following attributes
class CMNode 
{
public:
    char word[50];            //word
    int wordLength;            
    CMNode** nextWords;        
    int* nextWordCounts;      //freq of next words
    int nextCount;             // how many are linked to it rn
    int capacity;          // dyanmic capacity

    CMNode(const char* wordInput) 
    {
        wordLength = 0;
        while (wordInput[wordLength] != '\0')
        {
            word[wordLength] = wordInput[wordLength];
            wordLength++;
        }
        word[wordLength] = '\0';

        //initializing
        capacity = 2;
        nextWords = new CMNode * [capacity];
        nextWordCounts = new int[capacity];
        nextCount = 0;
    }

    void addNextWord(CMNode* nextWordNode) 
    {
        // already exisiting -> link. else new node
        for (int i = 0; i < nextCount; ++i)
        {
            if (areWordsEqual(nextWords[i]->word, nextWordNode->word)) 
            {
                nextWordCounts[i]++;
                return;
            }
        }

        if (nextCount == capacity)      //increasing dynamic cap incase full
        {
            capacity *= 2;
            CMNode** newNextWords = new CMNode * [capacity];
            int* newNextWordCounts = new int[capacity];

            for (int i = 0; i < nextCount; ++i)
            {
                newNextWords[i] = nextWords[i];
                newNextWordCounts[i] = nextWordCounts[i];
            }

            delete[] nextWords;
            delete[] nextWordCounts;
            nextWords = newNextWords;
            nextWordCounts = newNextWordCounts;
        }

        nextWords[nextCount] = nextWordNode;
        nextWordCounts[nextCount] = 1;
        nextCount++;
    }

    ~CMNode() 
    {
        delete[] nextWords;
        delete[] nextWordCounts;
    }

    bool areWordsEqual(const char* word1, const char* word2)
    {
        int index = 0;
        while (word1[index] != '\0' && word2[index] != '\0') 
        {
            if (word1[index] != word2[index])
            {
                return false;
            }
            index++;
        }
        return word1[index] == word2[index];
    }
};

class CMTree
{
public:
    CMNode* root;

    CMTree()
    {
        root = new CMNode("");  
    }

    void insertSequence(const char* wordSequence)
    {
        CMNode* currentNode = root;
        char currentWord[50];
        int wordIndex = 0;
        int sequenceIndex = 0;

        while (wordSequence[sequenceIndex] != '\0') 
        {
            if (wordSequence[sequenceIndex] != ' ')
            {
                currentWord[wordIndex++] = wordSequence[sequenceIndex];
            }

            else
            {
                currentWord[wordIndex] = '\0';    //terminating the word
                CMNode* nextNode = findOrCreateNode(currentNode, currentWord);
                currentNode = nextNode;
                wordIndex = 0; 
            }
            sequenceIndex++;
        }

        if (wordIndex > 0)
        {
            currentWord[wordIndex] = '\0';
            findOrCreateNode(currentNode, currentWord);
        }
    }

    CMNode* findOrCreateNode(CMNode* currentNode, const char* word)
    {
        for (int i = 0; i < currentNode->nextCount; ++i)
        {
            if (currentNode->areWordsEqual(currentNode->nextWords[i]->word, word))
            {
                return currentNode->nextWords[i];
            }
        }

        CMNode* newNode = new CMNode(word);
        currentNode->addNextWord(newNode);
        return newNode;
    }

    const char* suggestNextWord(const char* currentWord)
    {
        CMNode* currentNode = findNode(root, currentWord);
        if (currentNode == nullptr || currentNode->nextCount == 0)
        {
            return "No suggestion available";
        }

        int maxIndex = 0;
        for (int i = 1; i < currentNode->nextCount; ++i) 
        {
            if (currentNode->nextWordCounts[i] > currentNode->nextWordCounts[maxIndex]) 
            {
                maxIndex = i;
            }
        }
        return currentNode->nextWords[maxIndex]->word;
    }

    ~CMTree()
    {
        deleteTree(root);
    }

private:
    CMNode* findNode(CMNode* currentNode, const char* word)
    {
        if (currentNode == nullptr)
        {
            return nullptr;
        }
 
        if (currentNode->areWordsEqual(currentNode->word, word))
        {
            return currentNode;
        }

        for (int i = 0; i < currentNode->nextCount; ++i)
        {
            CMNode* foundNode = findNode(currentNode->nextWords[i], word);
            if (foundNode != nullptr)
            {
                return foundNode;
            }
        }

        return nullptr;
    }

    void deleteTree(CMNode* node) 
    {
        if (node == nullptr) 
            return;
        for (int i = 0; i < node->nextCount; ++i) 
        {
            deleteTree(node->nextWords[i]);
        }
        delete node;
    }
};

int y = 3;
bool save = false;
char array[10];


// Function to get the length of a string
//int getLength(const char* str) {
//    int length = 0;
//    while (str[length] != '\0') {
//        length++;
//    }
//    return length;
//}
//
//// Function to copy one string to another
//void copyString(char* dest, const char* src) {
//    int i = 0;
//    while (src[i] != '\0') {
//        dest[i] = src[i];
//        i++;
//    }
//    dest[i] = '\0';  // Null-terminate the copied string
//}
//
//// Function to concatenate two strings
//void concatString(char* dest, const char* src) {
//    int destLen = getLength(dest);
//    int i = 0;
//    while (src[i] != '\0') {
//        dest[destLen + i] = src[i];
//        i++;
//    }
//    dest[destLen + i] = '\0';  // Null-terminate the concatenated string
//}

void splitWords(const char* str, char words[][100], int& wordCount)     //based on space, split
{
    int start = 0;
    wordCount = 0;
    int len = customStringobj.customStrLen(str);

    for (int i = 0; i <= len; i++)
    {
        if (str[i] == ' ' || str[i] == '\0')
        {
            if (i > start) 
            {
                int wordLen = i - start;
                for (int j = 0; j < wordLen; j++) 
                {
                    words[wordCount][j] = str[start + j];
                }
                words[wordCount][wordLen] = '\0';
                wordCount++;
            }
            start = i + 1;
        }
    }
}


struct trienode 
{
    trienode* children[26];  
    bool isEndOfWord;        
    int lineNumbers[100];    
    int lineCount;          

    trienode()
    {
        this->isEndOfWord = 0;
        this->lineCount = 0;
        for (int i = 0; i < 26; i++) 
        {
            this->children[i] = nullptr;  
        }
    }
};

class trietree
{
private:
    trienode* root;
    char* suggestions[100]; 
    int suggestionCount;
    int y = 3;            

    int getCharIndex(char ch) 
    {
        if (ch >= 'A' && ch <= 'Z')
        {
            ch = ch + ('a' - 'A');              // to lowercase since caseinsensitive
        }

        if (ch >= 'a' && ch <= 'z') 
        {
            return ch - 'a';      
        }
        return -1;
    }

    void collectWordsAndStoreSuggestions(trienode* node, char* buffer, int depth) 
    {
        if (node->isEndOfWord)
        {
            buffer[depth] = '\0';
            if (suggestionCount < 100)
            { 
                suggestions[suggestionCount] = new char[depth + 1];
                customStringobj.customStrCpy(suggestions[suggestionCount], buffer);
                suggestionCount++;
            }
        }

        for (int i = 0; i < 26; i++)
        {
            if (node->children[i] != nullptr) 
            {
                buffer[depth] = 'a' + i;
                collectWordsAndStoreSuggestions(node->children[i], buffer, depth + 1);
            }
        }
    }

    void collectWordsAndPrintLineNumbers(trienode* node, string prefix)
    {
        if (node->isEndOfWord) 
        {
            gotoxy(80, y++);
            cout << "Word: " << prefix << " found in lines: ";
            for (int i = 0; i < node->lineCount; i++) 
            {
                cout << node->lineNumbers[i] << " ";
            }
            cout << endl;
        }

        for (int i = 0; i < 26; i++) 
        {
            if (node->children[i] != nullptr)
            {
                collectWordsAndPrintLineNumbers(node->children[i], prefix + char('a' + i));
            }
        }
    }

public:
    trietree() 
    {
        this->suggestionCount = 0;
        root = new trienode();
    }

    void insert(char word[], int lineNumber)
    {
        trienode* node = root;
        int length = customStringobj.customStrLen(word);

        for (int i = 0; i < length; i++) 
        {
            int index = getCharIndex(word[i]);
            if (index < 0 || index >= 26)     //skipping if non alpha
            {
                continue;
            }

            if (node->children[index] == nullptr) 
            {
                node->children[index] = new trienode();
            }

            node = node->children[index];
        }

        node->isEndOfWord = true;
        bool found = false;
        for (int i = 0; i < node->lineCount; i++)
        {
            if (node->lineNumbers[i] == lineNumber)
            {
                found = true;
                break;
            }
        }

        if (!found && node->lineCount < 100)
        {
            node->lineNumbers[node->lineCount++] = lineNumber;
        }
    }

    char* suggest(char word[])
    {
        trienode* node = root;
        int length = customStringobj.customStrLen(word);

        for (int i = 0; i < length; i++) 
        {
            int index = getCharIndex(word[i]);
            if (index < 0 || node->children[index] == nullptr)
            {
                cout << "No suggestions found for '" << word << "'." << endl;
                return suggestions[i];
            }
            node = node->children[index];
        }

        suggestionCount = 0;
        char buffer[50];
        customStringobj.customStrCpy(buffer, word);
        collectWordsAndStoreSuggestions(node, buffer, length);

        cout << "Suggestions '" << word << "':" << endl;
        for (int i = 0; i < suggestionCount; i++)
        {
            cout << suggestions[i] << endl;
            delete[] suggestions[i]; 
        }
        int choice = 0;


        cout << "which one u want to insert ? (0 if none) " << endl;
        cin >> choice; 
        if (choice != 0 && choice>=1 && choice <suggestionCount)
        {
            return suggestions[choice];
        }
    }

    void search()
    {
        trienode* node = root;

        gotoxy(80, 1);
        cout << "enter the string you want to search: ";
        gotoxy(80, 2);

        char input[50];
        cin >> input;
        int length = strlen(input);

        for (int i = 0; i < length; i++)
        {
            int index = getCharIndex(input[i]);
            if (node->children[index] == nullptr) 
            {
                cout << " not found '" << input << "'." << endl;
                return;
            }
            node = node->children[index];
        }

        char buffer[50];
        customStringobj.customStrCpy(buffer, input);
        collectWordsAndPrintLineNumbers(node, input);

        cout << "Press any key to return to the notepad..." << endl;
        _getch();
    }

    void displayAllWords(trienode* node, string prefix)
    {
        if (node->isEndOfWord)
        {
            cout << prefix << endl;
        }

        for (int i = 0; i < 26; i++) 
        {
            if (node->children[i] != nullptr) {

                displayAllWords(node->children[i], prefix + char('a' + i));
            }
        }
    }

    void displayAllWords() 
    {
        displayAllWords(root, "");
    }
};


int displayMenu()
{
    int choice;
    cout << "Menu:\n1. Create New File\n2. Load Existing File\n3. Save Current File\n4. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;
    return choice;
}

//--------------------------------------- setting boundaries of the notepad
const int leftborder = 1;
const int rightborder = 80;
const int upperborder = 1;
const int lowerborder = 19;

struct StackNode            //node for top of stack
{
    char* word;
    StackNode* next;
};

//----------------------- stack for undo and redo
class SStack
{
private:
    StackNode* top;
    int size;

public:
    SStack()
    {
        this->top = nullptr;
        this->size = 0;
    }

    ~SStack()
    {
        while (top != nullptr)
        {
            StackNode* temp = top;
            top = top->next;
            delete[] temp->word;
            delete temp;
        }
    }

    // pop function for the top word
    char* pop()
    {
        if (!top)
            return nullptr;

        StackNode* temp = top;
        char* word = temp->word;
        top = top->next;
        delete temp;
        size--;
        return word;
    }

    // push a new word into the stacks
    void push(const char* word)
    {
        //if already 5 words, pop the last one, shift all and then push the new one
        if (size == 5)
        {
            StackNode* current = top;
            StackNode* prev = nullptr;

            // traversing to the 2nd last node
            while (current->next != nullptr)
            {
                prev = current;
                current = current->next;
            }

            delete[] current->word;  // pop the last node
            delete current;

            if (prev)
            {
                prev->next = nullptr;
            }
            size--;  // decrement size after deleting last word
        }

        // pushign the new word on the top
        StackNode* newNode = new StackNode;
        newNode->word = new char[customStringobj.customStrLen(word) + 1];
        customStringobj.customStrCpy(newNode->word, word);
        newNode->next = top;
        top = newNode;
        size++;
    }

    // get the number of words in the stack
    int getSize() const
    {
        return size;
    }

    //display words of the stack
    void print() const
    {
        StackNode* temp = top;
        while (temp)
        {
            cout << temp->word << " ";
            temp = temp->next;
        }
        cout << endl;
    }

};
int lineCount = 0; // track of the current line
int linenum = 1;

// -------------------- main notepad class
class Notepad
{
public:
    Node* head;
    Node* cursor;
    Node* currentLineHead;
    int currentX, currentY;
    SStack undoStack;
    SStack redoStack;
    char* currentWord;  // Pointer to dynamically allocate the word
    int wordIndex;
    trietree trietreeobj;
   // Suggestion suggestionObj;
    bool isSearchActive = 0;
public:
    Notepad()
    {
        head = nullptr;
        cursor = nullptr;
        currentLineHead = nullptr;
        currentX = leftborder;
        currentY = upperborder;
        wordIndex = 0;

        currentWord = new char[100];  // dynamically allocate space for currentWord

        Node* firstNode = new Node(' ');
        head = firstNode;
        cursor = firstNode;
        currentLineHead = firstNode;
    }

    ~Notepad()
    {
        delete[] currentWord;  //free memory
    }

    void insertCharacter(char c)
    {
        // return if at the last line, space is already full
        if (currentY == lowerborder && currentX >= rightborder - 1)
        {
            return;
        }


        if (c >= 'A' && c <= 'Z')
        {
            c += 'a' - 'A';
        }

        // create a new node for the character
        Node* newNode = new Node(c);

        if (!cursor)
        {
            cursor = newNode;
            currentLineHead = newNode;
            head = newNode;
        }

        else
        {
            if (cursor->next)
            {
                newNode->next = cursor->next;
                cursor->next->prev = newNode;
            }
            newNode->prev = cursor;
            cursor->next = newNode;
            cursor = newNode;
        }

        currentX++;

        // copy the word being typed for undo redo stack
        currentWord[wordIndex++] = c;
        currentWord[wordIndex] = '\0';

        renderDocument(save, ::array);
        gotoxy(currentX, currentY);
    }

    void completeWord()
    {


        if (wordIndex > 0)
        {
            cout << currentWord;
            trietreeobj.insert(currentWord, ::linenum);
            undoStack.push(currentWord);  //push into stack
            wordIndex = 0;  // clear current word after pushing for the new word
        }
    }

    void deleteLastWord() {
        char* word = undoStack.pop();  // Get the last word from the undo stack
        if (word != nullptr) {
            int wordLen = customStringobj.customStrLen(word);
            for (int i = 0; i < wordLen; ++i) {
                if (cursor && cursor->prev) {
                    Node* toDelete = cursor;
                    cursor = cursor->prev;
                    if (toDelete->prev) {
                        cursor->next = toDelete->next;
                        if (toDelete->next) {
                            toDelete->next->prev = cursor;
                        }
                    }
                    else {
                        cursor->next = nullptr;  // Edge case when deleting the first character
                    }
                    delete toDelete;
                    currentX--;
                }
            }
            redoStack.push(word);  // Push the deleted word to the redo stack
        }
        renderDocument(save, ::array);
        gotoxy(currentX, currentY);
    }

    void redo() {
        char* word = redoStack.pop();
        if (word != nullptr) {
            for (int i = 0; i < customStringobj.customStrLen(word); ++i) {
                insertCharacter(word[i]);
            }
            undoStack.push(word);
        }
    }

    void renderDocument(bool b, char array[]) {
        system("cls");
        displayNotepad(array);
        gotoxy(currentX, currentY);
    }

    bool canFitWordOnLine(Node* temp, int remainingSpace) {
        int wordLen = 0;
        Node* current = temp;

        // Count the length of the current word (until a space or newline)
        while (current != nullptr && current->val != ' ' && current->val != '#') {
            wordLen++;
            current = current->next;
        }

        // If the word length exceeds the remaining space, it can't fit
       //::linenum++;
        return wordLen <= remainingSpace;
    }


    void displayNotepad(const char* searchWord)
    {
        ::lineCount = 0;
        cout << "|";
        for (int i = 1; i < rightborder - 2; ++i)
        {
            cout << "-";
        }
        cout << "|    Search" << endl;

        Node* temp = head;
        int lineLen = 0;
    bool isSearchActive = strlen(searchWord) > 0; // Check if there's a search word
        //bool isSearchActive = 1; // Check if there's a search word

        int searchLen = strlen(searchWord); // Length of search word for prefix comparison

        while (temp != nullptr)
        {
            if (lineLen == 0)
            {
                cout << "|"; // Left border of each line
            }

            if (temp->val == '#') // Newline
            {
                // Fill the remaining space of the line with spaces
                for (int i = lineLen; i < rightborder - 3; ++i)
                {
                    cout << " ";
                }
                cout << "|" << endl;
                lineLen = 0;
                lineCount++;
            }
            else if (temp->val == ' ') // Space character
            {
                cout << " ";
                lineLen++;
            }
            else
            {
                // Prepare to read the current word
                char currentWord[100]; // Assume max word length of 100
                int wordLen = 0;
                Node* wordStart = temp;

                // Extract the word character by character
                while (temp != nullptr && temp->val != ' ' && temp->val != '#')
                {
                    if (wordLen < 99)  // Avoid overflow
                    {
                        currentWord[wordLen++] = temp->val;
                    }
                    temp = temp->next;
                }
                currentWord[wordLen] = '\0'; // Null-terminate the word

                // Check if the current word contains the search word as a prefix
                if (isSearchActive && strncmp(currentWord, searchWord, searchLen) == 0)
                {
                    // Highlight only the matching part (prefix)
                    cout << "\033[1;31m"; // Start color for prefix
                    for (int i = 0; i < searchLen; ++i)
                    {
                        cout << currentWord[i];
                    }
                    cout << "\033[0m"; // Reset color for the rest of the word

                    // Print the rest of the word normally
                    for (int i = searchLen; i < wordLen; ++i)
                    {
                        cout << currentWord[i];
                    }
                }
                else
                {
                    cout << currentWord; // Print the whole word normally if no match
                }

                lineLen += wordLen;
                continue; // Skip advancing temp to avoid double increment
            }

            temp = temp->next;

            // Stop if line count exceeds lower boundary
            if (lineCount > lowerborder)
            {
                break;
            }
        }

        // Fill remaining line space if needed
        if (lineLen > 0 && lineLen < rightborder - 3)
        {
            for (int i = lineLen; i < rightborder - 3; ++i) {
                cout << " ";
            }
            cout << "|" << endl;
        }

        // Fill remaining lines up to lower boundary
        while (lineCount <= lowerborder)
        {
            cout << "|";
            for (int i = 0; i < rightborder - 3; ++i)
            {
                cout << " ";
            }
            cout << "|" << endl;
            lineCount++;
        }

        cout << "--------------------------------------------------------------------------------" << endl;
        //cout << endl << endl << "Suggestion" << endl;
        //cout << "line num " << ::linenum;
        //cout << "TRIE   ";
        //cout << "Suggestions: ";
        //for (int i = 0; i < 5; ++i) {
        //    const char* suggestion = suggestionObj.getSuggestion(i); // Call getSuggestion with index
        //    if (suggestion) {
        //        cout << suggestion << " ";
        //    }
        //}
        //cout << endl;
        // trieobj.displayAllWords(); 
    }

    // ANSI escape code reset: "\033[0m"
    // 


    void handleSuggestions(char* prefix) {
        //suggestionObj.generateSuggestions(head, prefix);
        renderDocument(false, ::array);  // Redraw the document with suggestions at bottom
    }

    void insertSuggestion(int index) {
   //     const char* suggestion = suggestionObj.getSuggestion(index);
      //  if (suggestion) {
          //  for (int i = 0; suggestion[i] != '\0'; i++) {
             //   insertCharacter(suggestion[i]);
        //    }
      //  }
        wordIndex = 0;  // Reset word for a new input
    }
    void moveCursorHorizontally(char direction)
    {
        if (direction == 'l' && cursor->prev)
        {
            cursor = cursor->prev;
            currentX--;
        }

        else if (direction == 'r' && cursor->next && cursor->next->val != '#')
        {
            cursor = cursor->next;
            currentX++;
        }
        renderDocument(::save, ::array);
        gotoxy(currentX, currentY);
    }

    void moveCursorVertically(char direction)
    {
        // Move up or down by one line
        int x = 0;
        int linecount = 0;
        if (direction == 'U' || direction == 'u')  // Moving up
        {
            // Move to the beginning of the current line
            while (cursor && cursor->val != '#')
            {
                cursor = cursor->prev;
            }

            if (cursor && cursor->prev)
            {
                cursor = cursor->prev;  // Move to the end of the previous line
                x = 0;

                // Move to the beginning of the previous line
                while (cursor && cursor->val != '#')
                {
                    cursor = cursor->prev;
                    x++;
                }

                // Move to the corresponding X position (or as close as possible)
                while (cursor && cursor->next && x--)
                {
                    cursor = cursor->next;
                }

                currentY -= 1;  // Move cursor up on screen
            }
        }

        else if (direction == 'D' || direction == 'd')  // Moving down
        {
            // Move to the end of the current line
            while (cursor && cursor->val != '#')
            {
                cursor = cursor->next;
            }

            if (cursor && cursor->next)
            {
                cursor = cursor->next;  // Move to the start of the next line
                x = 0;

                // Move to the beginning of the next line
                while (cursor && cursor->val != '#')
                {
                    cursor = cursor->next;
                    x++;
                }

                // Move to the corresponding X position (or as close as possible)
                while (cursor && cursor->prev && x--)
                {
                    cursor = cursor->prev;
                }

                currentY += 1;  // Move cursor down on screen
            }
        }

        // Render the document with the updated cursor position
        renderDocument(::save, ::array);
        gotoxy(currentX, currentY);  // Move cursor to new position
    }

    // length of a line 
    int getLineLength(Node* node)
    {
        int length = 0;
        Node* temp = node;
        while (temp != nullptr && temp->val != '#')
        {
            length++;
            temp = temp->next;
        }
        return length;
    }

    void insertNewLine()
    {
        Node* newLineMarker = new Node('#');

        if (cursor)
        {
            if (cursor->next)
            {
                newLineMarker->next = cursor->next;
                cursor->next->prev = newLineMarker;
            }
            newLineMarker->prev = cursor;
            cursor->next = newLineMarker;
            cursor = newLineMarker;
        }
        moveToNextLine();
        renderDocument(::save, ::array);
        gotoxy(currentX, currentY);
    }

    void moveToNextLine()
    {
        if (currentY < lowerborder)
        {
            currentX = leftborder;
            currentY++;
        }
        ::linenum++;
        gotoxy(currentX, currentY);
    }

    void appendChar(char c)
    {
        Node* newNode = new Node(' ');
        newNode->val = c;
        newNode->next = nullptr;

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node* temp = head;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }

    void backspace()
    {
        if (cursor && cursor->prev)
        {
            Node* toDelete = cursor;
            cursor = cursor->prev;

            if (toDelete->val == '#')
            {
                cursor->next = toDelete->next;
                if (toDelete->next)
                {
                    toDelete->next->prev = cursor;
                }
                delete toDelete;
            }

            else
            {
                cursor->next = toDelete->next;
                if (toDelete->next)
                {
                    toDelete->next->prev = cursor;
                }
                delete toDelete;
                currentX--;
            }
        }
        renderDocument(::save, ::array);
        gotoxy(currentX, currentY);
    }

};
// to check if a key is pressed
bool IfKeyPressed(int key)
{
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}
char currentWord[50];        // array to hold the current word
int wordIndex = 0;          // the position in currentWord

void validateInput(Notepad& notepad, trietree& trieobj, CMTree& cmobj)
{
    if (notepad.currentY == lowerborder && notepad.currentX >= rightborder - 1)
    {
        return;
    }

    //  for capital
    for (char c = 'A'; c <= 'Z'; c++) 
    {
        if (IfKeyPressed(c))
        {
            if (wordIndex < 49)
            { 

                currentWord[wordIndex++] = c;  

            }
            notepad.insertCharacter(c);
            return;
        }
    }

    for (char c = 'a'; c <= 'z'; c++)
    {
        if (IfKeyPressed(c))
        {
            if (wordIndex < 49)
            {
                currentWord[wordIndex++] = c;  
            }
            notepad.insertCharacter(c);
            return;
        }
    }

    if (IfKeyPressed(' ')) 
    
    {
        if (wordIndex > 0)
        {
            currentWord[wordIndex] = '\0'; 
            wordIndex = 0;
        }

        cmobj.insertSequence(currentWord);
        trieobj.insert(currentWord, ::linenum); 
        notepad.insertCharacter(' '); 
    }

    if (IfKeyPressed(VK_SHIFT) && IfKeyPressed('8'))
    {
        if (wordIndex > 0)
        {
            currentWord[wordIndex] = '\0';
            wordIndex = 0;
        }
        gotoxy(0, 24);

        const char* suggestedWord = trieobj.suggest(currentWord);
        int suggestedWordLen = customStringobj.customStrLen(suggestedWord);

        char* tbinserted = new char[suggestedWordLen + 1];
        customStringobj.customStrCpy(tbinserted, suggestedWord);

        int currentWordLen = customStringobj.customStrLen(currentWord);
        int tbinsertedLen = customStringobj.customStrLen(tbinserted);
        int lengthdiff = tbinsertedLen - currentWordLen;

        if (lengthdiff > 0)
        {

            for (int i = currentWordLen; i < tbinsertedLen; i++)
            {
                char c = tbinserted[i];

                if (c >= 'A' && c <= 'Z')
                {
                    c = tolower(c);
                }


                notepad.insertCharacter(c);
            }
        }

        notepad.renderDocument(0, tbinserted);

        trieobj.insert(tbinserted, ::linenum);
        gotoxy(notepad.currentX, notepad.currentY);

        delete[] tbinserted;
    }


    //  for backspace
    if (IfKeyPressed(VK_BACK))
    {
        notepad.backspace();
    }

    if (IfKeyPressed(VK_RETURN))
    {
        notepad.insertNewLine();
    }
}

void detectArrowKeys(Notepad& notepad)
{
    if (IfKeyPressed(VK_LEFT))
    {
        notepad.moveCursorHorizontally('l');
    }

    if (IfKeyPressed(VK_RIGHT))
    {
        notepad.moveCursorHorizontally('r');
    }

    if (IfKeyPressed(VK_UP))
    {
        notepad.moveCursorVertically('u');
        ::linenum--;
    }

    if (IfKeyPressed(VK_DOWN))
    {
        notepad.moveCursorVertically('d');
        ::linenum++;
    }
}

//---------------- for file handling
class fileHandling
{
public:
    // new file 
    void createNewFile(char* currentFileName)
    {
        cout << "Enter file name: ";
        cin >> currentFileName;
        ofstream newFile(currentFileName, ios::out);
        if (newFile.is_open()) {
            cout << "New file '" << currentFileName << "' created successfully." << endl;
            newFile.close();
        }
        else {
            cout << "Error creating file!" << endl;
        }
    }

    // load 
    void loadExistingFile(Notepad& notepad, char* currentFileName)
    {
        cout << "Enter the file name to load: ";
        cin >> currentFileName;
        ifstream inputFile(currentFileName);

        if (inputFile.is_open())
        {
            char c;
            //notepad.clearNotepad();  
            while (inputFile.get(c))
            {
                if (c == '\n')
                {
                    notepad.insertNewLine();  //  lines
                }

                else
                {
                    notepad.insertCharacter(c);
                }
            }

            inputFile.close();
            //cout << "File '" << currentFileName << "' loaded successfully." << endl;
        }

        else
        {
            cout << "File not found. Creating a new file." << endl;
            createNewFile(currentFileName);
        }
    }

    // save
    void saveCurrentFile(Notepad& notepad, char* currentFileName)
    {
        if (strlen(currentFileName) == 0)
        {
            cout << "Enter file name to save as: ";
            cin >> currentFileName;
        }

        ofstream outFile(currentFileName, ios::out);
        if (outFile.is_open())
        {
            Node* temp = notepad.head;
            while (temp != nullptr)
            {
                outFile << temp->val;
                temp = temp->next;
            }

            outFile.close();
            cout << "File '" << currentFileName << "' saved successfully." << endl;
        }

        else
        {
            cout << "Error saving file!" << endl;
        }

    }

};
fileHandling fileHandlingobj;

int main()
{
    Notepad notepad;
    char* currentFileName = new char[256];
    currentFileName[0] = '\0';

    int choice;
    bool exitProgram = true;
    char wordformed[50];
    int indwf = 0;

    trietree trieobj;
    bool save = false;
    bool suggestionMode = false;
    char currentWord[100];  // For storing the word being typed
    int wordIndex = 0;

    char suggestedword[10];
    int sindex = 0;

    CMTree cmobj;
     //  suggestionObj.ptr = notepad.head;

    while (exitProgram)
    {
        while (!save) 
        {
            if (IfKeyPressed(VK_ESCAPE))
            {
                fileHandlingobj.saveCurrentFile(notepad, currentFileName);
                break;
            }

            if (IfKeyPressed(VK_BACK))
            {
                notepad.backspace();
                if (wordIndex > 0) 
                {
                    wordIndex--;  // Decrease word index when backspace is pressed
                }
            }

            if (IfKeyPressed(VK_RETURN))
            {
                notepad.insertNewLine();
                wordIndex = 0;  // Reset word index after entering a new line
            }

            if (IfKeyPressed(VK_CONTROL) && (IfKeyPressed('z') || IfKeyPressed('Z'))) 
            {
                cout << "Undo ";
                notepad.deleteLastWord();
            }

            if (IfKeyPressed(VK_CONTROL) && (IfKeyPressed('y') || IfKeyPressed('Y'))) 
            {
                cout << "Redo";
                notepad.redo();
            }

            if (IfKeyPressed('1'))
            {
                save = true;
                notepad.isSearchActive = 1;
                trieobj.search();
                notepad.displayNotepad(::array);
               // notepad.isSearchActive = 0;
                save = 0;
                gotoxy(notepad.currentX, notepad.currentY);
            }

            for (char c = 'a'; c <= 'z'; c++) 
            {
                if (IfKeyPressed(c))
                {
                    if (sindex < 49) 
                    { 
                        suggestedword[sindex++] = c; 
                    }
                    break;
                }
            }

            // Check if space key is pressed
            if (IfKeyPressed(' ')) 
            {
                if (sindex > 0)
                { 
                    suggestedword[sindex] = '\0'; 
                    sindex = 0; 
                }
            }

            validateInput(notepad, trieobj,cmobj);

        }

    }

    delete[] currentFileName; 
   return 0;
}