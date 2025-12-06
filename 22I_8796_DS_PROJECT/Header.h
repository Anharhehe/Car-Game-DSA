//M.USMAN GHANI
//22I-8796
//SE-F
//DS-PROJECT
#pragma once
#include<iostream>
#include<sstream>
#include<string>
#include<cstdlib>
#include<chrono>
#include<thread>
#include<ctime>
#include<conio.h>
#include<climits>
#include<fstream>
#include<vector>
using namespace std;
//Forward Declarations
void pauseForSeconds(int seconds);
void setScore(int score, const std::string& name);
void printColorText(const char* text, const char* colorCode);


// Text Colors - ANSI escape codes for text colors

const char* reset = "\033[0m";  // Reset formatting
const char* bold = "\033[1m";   // Bold text
const char* red = "\033[31m";
const char* bright_green = "\033[92m";
const char* green = "\033[32m";
const char* yellow = "\033[33m";
const char* blue = "\033[94m"; 
const char* magenta = "\033[35m";
const char* cyan = "\033[36m";
const char* orange = "\033[38;5;208m";
const char* bg_reset = "\033[49m";  // Reset background
const char* bg_black = "\033[40m";


//Node struct for Queue,Linked List and Graph
struct Node {
    char data;
    int weight;
    Node* next;
    Node* prev;

    Node(char data) : data(data),weight(1), next(nullptr),prev(nullptr) {}
    Node() :data('-'), next(nullptr) {}

};

//Queue Class for Obstacle Placement
class Queue {

public:
    Node* front;
    Node* rear;

    Queue() : front(nullptr), rear(nullptr) {}

    // Function to add an element to the back of the queue
    void enqueue(char data) {
        Node* newNode = new Node(data);
        if (rear == nullptr) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    // Function to remove an element from the front of the queue
    void dequeue() {
        if (front == nullptr) {
            cout << "Queue is empty." << endl;
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
    }   
};

//LinkedList Class For Score Calculations
class LinkedList {
public:
    Node* head;

    LinkedList() {
        head = nullptr;
    }

    // Function to add a node at the end of the list
    void addNodeAtEnd(char value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
    }
};


//Game Class with Graph Implementation and other game attributes
class Game {
public:
    static int Rowindex;//Rows
    static int ColIndex[20];//Columns
    int Health;//Health Variable
    int Score;//Score Variable
    int V;//No of vertexs
    bool running;//Game State
    Node** adjList;//List
    LinkedList Collected_Items;//Linked List for Storing Collected Items
    Queue Obstacles;//Queue For Generating Random Obstacles


public:
    //Constructor for Game Class
    Game(int vertices) : V(vertices),Health(100),Score(0), running(1) {
        adjList = new Node * [V];
        for (int i = 0; i < V; ++i) {
            adjList[i] = nullptr;
        }
    }
    
    // Function to add an edge between two vertexes in a Graph
    void addEdge(int src, int dest, char val = '-') {
        Node* newNodeSrc = new Node(val);
        newNodeSrc->next = adjList[src];
        newNodeSrc->prev = nullptr; // Set prev of the new node to null

        if (adjList[src] != nullptr) {
            adjList[src]->prev = newNodeSrc; // Set prev of the existing node
        }

        adjList[src] = newNodeSrc;

        Node* newNodeDest = new Node(val);
        newNodeDest->next = adjList[dest];
        newNodeDest->prev = nullptr; // Set prev of the new node to null

        if (adjList[dest] != nullptr) {
            adjList[dest]->prev = newNodeDest; // Set prev of the existing node
        }

        adjList[dest] = newNodeDest;
    }
    


    //Movement Functions(Handles Car Movement + Handles Game Logic)
    
    void MoveUp(char mode='M') {
        CalculateScore();
        GameOver();
        
        if (Rowindex - 1 >= 0) {
            int currentColumn = ColIndex[Rowindex]; // Store the current column index

            Node* current = adjList[Rowindex];
            for (size_t i = 0; i < currentColumn; i++) {
                current = current->next; // Move to the previous row at the same column index
            }

            Node* prevRow = adjList[Rowindex - 1]; // Go to the previous row
            for (size_t i = 0; i < ColIndex[Rowindex]; i++) {
                prevRow = prevRow->next;
            }

            if (prevRow->data != 'X') { // Check if the previous row is not an obstacle 'X'
                if (current->data != 'X') { // Check if the upper position is not an obstacle 'X'
                    current->data = '-'; // Clear the previous 'C' position

                    if (prevRow->data == 'T') {
                        Health -= 50;
                    }
                    else if (prevRow->data == 'H') {
                        Health -= 30;
                    }
                    else if (prevRow->data == 'P') {
                        Health -= 10;
                    }
                    else if (prevRow->data == 'B') {
                        Collected_Items.addNodeAtEnd('B');
                        CalculateScore();
                    }
                    else if (prevRow->data == 'J') {
                        Collected_Items.addNodeAtEnd('J');
                        CalculateScore();
                    }
                    else if (prevRow->data == '2') {
                        Collected_Items.addNodeAtEnd('2');
                        CalculateScore();
                    }
                    else if (prevRow->data == '3') {
                        Collected_Items.addNodeAtEnd('3');
                        CalculateScore();
                    }
                    else if (prevRow->data == 'F') {
                        Win(mode);
                    }

                    prevRow->data = 'C'; // Set 'C' in the previous row

                    Rowindex--;
                    ColIndex[Rowindex] = currentColumn; // Update the column index for the new row
                }
            }
        }
    }
    void MoveDown(char mode='M') {
        
        CalculateScore();
        GameOver();
        
        if (Rowindex + 1 < V) {
            int currentColumn = ColIndex[Rowindex]; // Store the current column index

            Node* current = adjList[Rowindex];
            for (size_t i = 0; i < currentColumn; i++) {
                current = current->next; // Move to the previous row at the same column index
            }

            Node* nextRow = adjList[Rowindex + 1]; // Go to the next row
            for (size_t i = 0; i < ColIndex[Rowindex]; i++) {
                nextRow = nextRow->next;
            }

            if (nextRow->data != 'X') { // Check if the next row is not an obstacle 'X'
                if (current->data != 'X') { // Check if the lower position is not an obstacle 'X'
                    current->data = '-'; // Clear the previous 'C' position

                    if (nextRow->data == 'T') {
                        Health -= 50;
                    }
                    else if (nextRow->data == 'H') {
                        Health -= 30;
                    }
                    else if (nextRow->data == 'P') {
                        Health -= 10;
                    }
                    else if (nextRow->data == 'B') {
                        Collected_Items.addNodeAtEnd('B');
                        CalculateScore();
                    }
                    else if (nextRow->data == 'J') {
                        Collected_Items.addNodeAtEnd('J');
                        CalculateScore();
                    }
                    else if (nextRow->data == '2') {
                        Collected_Items.addNodeAtEnd('2');
                        CalculateScore();
                    }
                    else if (nextRow->data == '3') {
                        Collected_Items.addNodeAtEnd('3');
                        CalculateScore();
                    }
                    else if (nextRow->data == 'F') {
                        Win(mode);
                    }

                    nextRow->data = 'C'; // Set 'C' in the next row

                    Rowindex++;
                    ColIndex[Rowindex] = currentColumn; // Update the column index for the new row
                }
            }
        }
    }
    void MoveLeft(char mode='M') {
            CalculateScore();
            GameOver();
        
        if (ColIndex[Rowindex] - 1 >= 0) {
            Node* current = adjList[Rowindex];
            for (size_t i = 0; i < ColIndex[Rowindex]; i++) {
                current = current->next;
            }

            if (current->prev->data == 'X') {
                // Do not move if the previous node is an 'X' obstacle
                return;
            }

            current->data = '-';

            ColIndex[Rowindex]--;

            current = adjList[Rowindex];
            for (size_t i = 0; i < ColIndex[Rowindex]; i++) {
                current = current->next;
            }

            // Handle other cases (e.g., scoring, health)
            HandleMovementResult(current,mode);
        }
    }
    void MoveRight(char mode='M') {
        
            CalculateScore();
            GameOver();
        
        if (ColIndex[Rowindex] + 1 < 20) {
            Node* current = adjList[Rowindex];
            for (size_t i = 0; i < ColIndex[Rowindex]; i++) {
                current = current->next;
            }

            if (current->next != nullptr && current->next->data == 'X') {
                // Do not move if the next node is an 'X' obstacle
                return;
            }

            current->data = '-';

            ColIndex[Rowindex]++;

            current = adjList[Rowindex];
            for (size_t i = 0; i < ColIndex[Rowindex]; i++) {
                current = current->next;
            }

            // Handle other cases (e.g., scoring, health)
            HandleMovementResult(current,mode);
        }
    }
    //Helper Function 
    void HandleMovementResult(Node* current,char mode) {
        if (current->data == 'T') {
            Health -= 50;
        }
        else if (current->data == 'H') {
            Health -= 30;
        }
        else if (current->data == 'P') {
            Health -= 10;
        }
        else if (current->data == 'B') {
            Collected_Items.addNodeAtEnd('B');
            CalculateScore();
        }
        else if (current->data == 'J') {
            Collected_Items.addNodeAtEnd('J');
            CalculateScore();
        }
        else if (current->data == '2') {
            Collected_Items.addNodeAtEnd('2');
            CalculateScore();
        }
        else if (current->data == '3') {
            Collected_Items.addNodeAtEnd('3');
            CalculateScore();
        }
        else if (current->data == 'F') {
            Win(mode);
        }

        current->data = 'C'; // Set 'C' to the new position
    }



    //Set Value of a Graph Vertex
    void SetEdgeValue(int row, int col,char c,int weight=1)
    {
        Node* current = adjList[row];
        for (size_t i = 0; i < col; i++)
        {
            current = current->next;
        }
        current->data = c;
        current->weight = 2;
        

        
    }

    //Function to randomly Place Bonuses and Obstacle using Queue Data Structures
    void GenerateObstaclesWithQueue(char Difficulty,Game& raceCarMap) {
        srand(time(0)); // Seed the random number generator
        int ObstacleRatio;
        for (size_t i = 0; i < 2; i++)
        {
            Obstacles.enqueue('B');
            Obstacles.enqueue('J');
            Obstacles.enqueue('2');
            Obstacles.enqueue('3');

        }
        if (Difficulty=='E')
        {
            ObstacleRatio = 2;
        }
        else if (Difficulty == 'M')
        {
            ObstacleRatio = 4;
        }
        else if (Difficulty == 'H')
        {
            ObstacleRatio = 6;
        }
        else if (Difficulty == 'V')
        {
            ObstacleRatio = 8;
        }
        for (size_t i = 0; i < ObstacleRatio; i++)
        {

            Obstacles.enqueue('T');
            Obstacles.enqueue('H');
            Obstacles.enqueue('P');
        }

        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < 20; ++j) {
                int obstacleChance = rand() % 100; // Generate a random number between 0 and 99

                if (obstacleChance < 10) { // 10% chance of obstacle
                    if (Obstacles.front != nullptr) {
                        SetEdgeValue(i, j, Obstacles.front->data); // Set obstacle in the map
                        Obstacles.dequeue(); // Remove the obstacle from the queue
                    }
                }
            }
        }
        raceCarMap.SetEdgeValue(0, 0, 'C');
        raceCarMap.SetEdgeValue(8, 19, '-');
        raceCarMap.SetEdgeValue(7, 19, '-');
        raceCarMap.SetEdgeValue(9, 18, '-');
        raceCarMap.SetEdgeValue(9, 17, '-');
        raceCarMap.SetEdgeValue(9, 19, 'F');


    }
    
    //Function to Handle GameOver
    void GameOver()
    {
        string name;
        if (Health <=0)
        {
            running = 0;
            system("cls");
            cout << "\n\nGame Over!!!!!\n\n";
            cout << "Your Score : " << Score<<endl<<endl;
            cout << "\nPlease Enter Your Name\n\n";
            cin.ignore();
            getline(cin, name);
            setScore(Score, name);
        }
    }
    
    //Function to Handle Win
    void Win(char mode='M')
    {
        
        running = 0;
        
        string name;
        system("cls");
        cout << "Congratulations!!! You Have Reached Finished Line\n\n";
        
        cout << "Your Score : " << Score<<endl<<endl;
        cout << "Please Input Your Name\n";
        cin.ignore();
        getline(cin, name);

        setScore(Score, name);
        


    }
    
    
   //Function to Handle Score Using Linked List 
    void CalculateScore()
    {
        Node* current = Collected_Items.head;
        while (current != nullptr)
        {
            if (current->data == 'B')
            {
                Score += 10;
            }
            else if (current->data == 'J')
            {
                Score += 100;
            }
            else if (current->data == '2')
            {
                Score *= 2;
            }
            else if (current->data == '3')
            {
                Score *= 3;
            }
            current = current->next;
            Collected_Items.head = nullptr;
        }
    }
    
    
    
    //Function to Print Game Map
    void PrintGameMap() {
        
        printColorText("Score", green);
        cout << ": \n";
        cout << Score<<endl<<endl;
        printColorText("Health", red); cout <<" "<< '\3';
        cout<<": \n" << Health << " %" << endl << endl << endl;
        
        for (int i = 0; i < V; ++i) {
            Node* temp = adjList[i];
            cout << "Lane " << i << ": ";
            while (temp != nullptr) {
                char O = temp->data;
                switch (O)
                {
                case 'C':
                    printColorText(">",bright_green);
                    cout << " ";
                    break;

                case 'T':
                    printColorText("T", red);
                    cout << " ";
                    break;
                case 'H':
                    printColorText("H", orange);
                    cout << " ";
                    break;
                case 'P':
                    printColorText("P", yellow);
                    cout << " ";
                    break;
                case 'B':
                    printColorText("B", green);
                    cout << " ";
                    break;
                case 'J':
                    printColorText("J", blue);
                    cout << " ";
                    break;
                case '2':
                    printColorText("2", cyan);
                    cout << " ";
                    break;
                case '3':
                    printColorText("3", magenta);
                    cout << " ";
                    break;
                default:
                    cout << temp->data << " ";
                    break;
                }
            
                temp = temp->next;
            }
            cout << endl;
        }
        cout << "\n\n\n";
        cout << "OBSTACLES\n\n";
        printColorText("T(Trap)", red);
        cout << "   : -50 Health\n";
        printColorText("H(Hazard)", orange);
        cout << " : -30 Health\n";
        printColorText("P(PotHole)", yellow);
        cout << ": -10 Health\n\n\n";
        cout << "BONUSES\n\n";
        printColorText("B(Regular Bonus)", green);
        cout << ": +10 Points\n";
        printColorText("J(JackPot)", blue);
        cout << "      : +100 Points\n";
        printColorText("2(x2 Score Multiplier)", cyan);
        cout << "\n";
        printColorText("3(x3 Score Multiplier)", magenta);
        cout << "\n\n\n";

        cout << "Press ESC to exit\n";


        
        

    }
    
    //Overload Function to Print Game Map with time
    void PrintGameMap(int time) {
        cout << "Time Remaining: " << time << " seconds" << endl;
        printColorText("Score", green);
        cout << ": \n";
        cout << Score << endl << endl;

        printColorText("Health", red); cout << " " << '\3';
        cout << ": \n" << Health << " %" << endl << endl << endl;

        for (int i = 0; i < V; ++i) {
            Node* temp = adjList[i];
            cout << "Lane " << i << ": ";
            while (temp != nullptr) {
                char O = temp->data;
                switch (O)
                {
                case 'C':

                    printColorText(">", bright_green);
                    cout << " ";
                    break;

                case 'T':
                    printColorText("T", red);
                    cout << " ";
                    break;
                case 'H':
                    printColorText("H", orange);
                    cout << " ";
                    break;
                case 'P':
                    printColorText("P", yellow);
                    cout << " ";
                    break;
                case 'B':
                    printColorText("B", green);
                    cout << " ";
                    break;
                case 'J':
                    printColorText("J", blue);
                    cout << " ";
                    break;
                case '2':
                    printColorText("2", cyan);
                    cout << " ";
                    break;
                case '3':
                    printColorText("3", magenta);
                    cout << " ";
                    break;
                default:
                    cout << temp->data << " ";
                    break;
                }

                temp = temp->next;
            }
            cout << endl;
        }
        cout << "\n\n\n";
        cout << "OBSTACLES\n\n";
        printColorText("T(Trap)", red);
        cout << "   : -50 Health\n";
        printColorText("H(Hazard)", orange);
        cout << " : -30 Health\n";
        printColorText("P(PotHole)", yellow);
        cout << ": -10 Health\n\n\n";
        cout << "BONUSES\n\n";
        printColorText("B(Regular Bonus)", green);
        cout << ": +10 Points\n";
        printColorText("J(JackPot)", blue);
        cout << "      : +100 Points\n";
        printColorText("2(x2 Score Multiplier)", cyan);
        cout << "\n";
        printColorText("3(x3 Score Multiplier)", magenta);
        cout << "\n\n\n";

        cout << "Press ESC to exit\n";


    }

    //Function to Print Game Map
    void PrintGuessMap() {

        printColorText("Score", green);
        cout << ": \n";
        cout << Score << endl << endl;
        printColorText("Health", red); cout << " " << '\3';
        cout << ": \n" << Health << " %" << endl << endl << endl;

        for (int i = 0; i < V; ++i) {
            Node* temp = adjList[i];
            cout << "Lane " << i << ": ";
            while (temp != nullptr) {
                char O = temp->data;
                switch (O)
                {
                case 'C':
                    printColorText(">", bright_green);
                    cout << " ";
                    break;
                case 'F':
                    cout<<"F";
                    cout << " ";
                    break;
                case 'X':
                    printColorText("X", red);
                    cout << " ";
                    break;

                default:
                    cout << "-" << " ";
                    break;
                }

                temp = temp->next;
            }
            cout << endl;
        }
        cout << "\n\n\n";
        cout << "OBSTACLES\n\n";
        printColorText("T(Trap)", red);
        cout << "   : -50 Health\n";
        printColorText("H(Hazard)", orange);
        cout << " : -30 Health\n";
        printColorText("P(PotHole)", yellow);
        cout << ": -10 Health\n\n\n";
        cout << "BONUSES\n\n";
        printColorText("B(Regular Bonus)", green);
        cout << ": +10 Points\n";
        printColorText("J(JackPot)", blue);
        cout << "      : +100 Points\n";
        printColorText("2(x2 Score Multiplier)", cyan);
        cout << "\n";
        printColorText("3(x3 Score Multiplier)", magenta);
        cout << "\n\n\n";
        cout << "Press ESC to exit\n";




    }
    
    //Getter to get Value of a Particular Vertex
    char GetMatrixValue(int row, int col)
    {
        Node* current = adjList[row];
        for (int i = 0; i < col; i++)
        {
            current = current->next;
        }
        return current->data;
    }
    
    //setter to set Value of a Particular Vertex
    void SetMatrixValue(int row, int col,char val)
    {
        Node* current = adjList[row];
        for (int i = 0; i < col; i++)
        {
            current = current->next;
        }
        current->data=val;
    }
    
    //Destructor For Game Class to clear Adjacency List
    ~Game() {
        for (int i = 0; i < V; ++i) {
            Node* temp = adjList[i];
            while (temp != nullptr) {
                Node* prev = temp;
                temp = temp->next;
                delete prev;
            }
        }
        delete[] adjList;
    }
};

//Static Variable Declaration
int Game::Rowindex = 0;
int Game::ColIndex[20] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

//Function to Initialize Adjacency List and make Graph Connections. 
Game SetMap(int numVertices)
{
    Game raceCarMap(numVertices);
    for (int i = 0; i < 10; i++)
    {
        raceCarMap.addEdge(0, i);
        raceCarMap.addEdge(1, i);
        raceCarMap.addEdge(2, i);
        raceCarMap.addEdge(3, i);
        raceCarMap.addEdge(4, i);
        raceCarMap.addEdge(5, i);
        raceCarMap.addEdge(6, i);
        raceCarMap.addEdge(7, i);
        raceCarMap.addEdge(8, i);
        raceCarMap.addEdge(9, i);
    }
    //Blocked Area
    int count = 0;
    while (count < 40) // Generate 20 blocked positions
    {
        int row = rand() % 10;
        int col = rand() % 20;

        // Make sure not to place blocks at (0, 0) and (0, 19)
        if (!((row == 0 && col == 0) || (row == 9 && col == 19) || (row == 9 && col == 18) || (row == 8 && col == 19)))
        {
            raceCarMap.SetEdgeValue(row, col, 'X',2);
            count++;
        }
    }
    
    


    //Start and Finish
    raceCarMap.SetEdgeValue(0, 0, 'C');
    raceCarMap.SetEdgeValue(9, 19, 'F');
    return raceCarMap;
}

//Function to clear and Reset Game Variable.
//Called Before Starting a new Game or switching to another game mode.
void Clear(Game& raceCarMap)
{
    raceCarMap.Score = 0;
    raceCarMap.Health = 100;
    raceCarMap.running = 1;
    for (int i = 0; i < 20; i++)
    {
        raceCarMap.ColIndex[i] = 0;
    }
    raceCarMap.Rowindex = 0;
    for (int i = 0; i < raceCarMap.V; ++i) {
        Node* temp = raceCarMap.adjList[i];
        while (temp != nullptr) {
            Node* prev = temp;
            temp = temp->next;
            delete prev;
        }
    }
    delete[] raceCarMap.adjList;
    raceCarMap.adjList = new Node * [raceCarMap.V];
    for (int i = 0; i < raceCarMap.V; ++i) {
        raceCarMap.adjList[i] = nullptr;
    }
    for (int i = 0; i < 10; i++)
    {
        raceCarMap.addEdge(0, i);
        raceCarMap.addEdge(1, i);
        raceCarMap.addEdge(2, i);
        raceCarMap.addEdge(3, i);
        raceCarMap.addEdge(4, i);
        raceCarMap.addEdge(5, i);
        raceCarMap.addEdge(6, i);
        raceCarMap.addEdge(7, i);
        raceCarMap.addEdge(8, i);
        raceCarMap.addEdge(9, i);
    }
    //Blocked Area
    int count = 0;
    while (count < 30) // Generate 20 blocked positions
    {
        int row = rand() % 10;
        int col = rand() % 20;

        // Make sure not to place blocks at (0, 0) and (0, 19)
        if (!((row == 0 && col == 0) || (row == 9 && col == 19) || (row == 9 && col == 18) || (row == 8 && col == 19)))
        {
            raceCarMap.SetEdgeValue(row, col, 'X');
            count++;
        }
    }




    //Start and Finish
    raceCarMap.SetEdgeValue(0, 0, 'C');
    raceCarMap.SetEdgeValue(9, 19, 'F');
}




//Game Modes




//Manual Mode
void Manual_Mode(Game& raceCarMap)
{
    char keyPressed;
    raceCarMap.PrintGameMap();
    while (true) {
        if (raceCarMap.running==0)
        {
            system("cls");
            break;
        }
        if (_kbhit()) { // Checks if a key has been pressed
            keyPressed = _getch(); // Retrieves the pressed key

            // Call different functions based on the pressed key
            switch (keyPressed) {
            case 'w':
            case 'W':
            case 72:                
                system("cls");
                raceCarMap.MoveUp();
                raceCarMap.PrintGameMap();
                break;
            case 's':
            case 'S':
            case 80:
                system("cls");
                raceCarMap.MoveDown();
                raceCarMap.PrintGameMap();
                break;
            case 'a':
            case 'A':
            case 75:
                system("cls");
                raceCarMap.MoveLeft('M');
                raceCarMap.PrintGameMap();
                break;
            case 'd':
            case 'D':
            case 77:
                system("cls");
                raceCarMap.MoveRight();
                raceCarMap.PrintGameMap();
                break;
            case 27: // 27 corresponds to the ESC key
                system("cls");
                cout << "Game Aborted,No Unsaved Progress.\nPress any key to return to the menu..." << endl;
                _getch(); // Wait for a key press
                system("cls");
                return;
            default:
                cout << "Invalid key pressed!" <<endl;
                break;
            }
        }
    }
}
//Time Mode
void Time_Mode(Game& raceCarMap,int time) {
    char keyPressed;
    raceCarMap.PrintGameMap();

    auto start_time = chrono::steady_clock::now();
    auto end_time = start_time + chrono::seconds(time); // Set end time for one minute

    while (chrono::steady_clock::now() < end_time) {
        auto current_time = chrono::steady_clock::now();
        auto remaining_time = chrono::duration_cast<chrono::seconds>(end_time - current_time).count();


        if (_kbhit()) { // Checks if a key has been pressed
            keyPressed = _getch(); // Retrieves the pressed key

            // Call different functions based on the pressed key
            switch (keyPressed) {
            case 'w':
            case 'W':
            case 72:
                system("cls");
                raceCarMap.MoveUp('T');
                raceCarMap.PrintGameMap(remaining_time);
                break;
            case 's':
            case 'S':
            case 80:    
                system("cls");
                raceCarMap.MoveDown('T');
                raceCarMap.PrintGameMap(remaining_time);
                break;
            case 'a':
            case 'A':
            case 75:
                system("cls");
                raceCarMap.MoveLeft('T');
                raceCarMap.PrintGameMap(remaining_time);
                break;
            case 'd':
            case 'D':
            case 77:
                system("cls");
                raceCarMap.MoveRight('T');
                raceCarMap.PrintGameMap(remaining_time);
                break;
            case 27: // 27 corresponds to the ESC key
                system("cls");
                std::cout << "Manual Mode ended. Press any key to return to the menu..." << std::endl;
                _getch(); // Wait for a key press
                system("cls");
                return;
            default:
                break;
            }
        }

        // Check if the timer has elapsed
        if (chrono::steady_clock::now() >= end_time) {
            cout << "Time's up! 1 minute has elapsed." << endl;
            break;
        }
        if (raceCarMap.running==0)
        {
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(100)); // Optional delay to reduce CPU usage
    }
}
//Automatic Mode
template <typename T>
class CustomQueue {
private:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(value), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;

public:
    CustomQueue() : frontNode(nullptr), rearNode(nullptr) {}

    ~CustomQueue() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(T element) {
        Node* newNode = new Node(element);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        }
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
    }

    T front() const {
        if (!isEmpty()) {
            return frontNode->data;
        }
        else {
            std::cerr << "Queue is empty!" << std::endl;
            return T(); // Return a default value or handle it as you prefer
        }
    }

    void pop() {
        if (!isEmpty()) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
            if (frontNode == nullptr) {
                rearNode = nullptr;
            }
        }
        else {
            std::cerr << "Queue is empty! Cannot pop." << std::endl;
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }
};
void printShortestPath(const int parent[10][20], int row, int col, Game& game) {
    if (row == -1 || col == -1) {
        return;
    }

    printShortestPath(parent, parent[row][col] / 20, parent[row][col] % 20, game);
    system("cls");
    game.SetMatrixValue(row, col, 'C');
    game.PrintGameMap();
    this_thread::sleep_for(chrono::milliseconds(500));  // Add a delay for visualization


}
void Automatic_BFS(Game& game) {
    const int TotalRow = 10;
    const int TotalCol = 20;

    int startRow = 0, startCol = 0;
    int endRow = 9, endCol = 19;

    bool visited[10][20] = { false };
    int distance[10][20] = { INT_MAX };
    int parent[10][20] = { -1 };

    CustomQueue<std::pair<int, int>> q;
    q.push({ startRow, startCol });
    visited[startRow][startCol] = true;
    distance[startRow][startCol] = 0;

    while (!q.isEmpty()) {
        auto current = q.front();
        q.pop();

        int currentRow = current.first;
        int currentCol = current.second;

        // Check if the destination is reached
        if (currentRow == endRow && currentCol == endCol) {
            cout << "Shortest path found!" << endl;
            cout << "Path: ";
            printShortestPath(parent, endRow, endCol, game);
            cout << endl;
            return;
        }

        // Define possible moves (up, down, left, right)
        const int moves[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

        for (int i = 0; i < 4; ++i) {
            int newRow = currentRow + moves[i][0];
            int newCol = currentCol + moves[i][1];

            // Check if the new position is valid
            if (newRow >= 0 && newRow < TotalRow && newCol >= 0 && newCol < TotalCol &&
                game.GetMatrixValue(newRow, newCol) != 'X' && !visited[newRow][newCol]) {
                q.push({ newRow, newCol });
                visited[newRow][newCol] = true;
                distance[newRow][newCol] = distance[currentRow][currentCol] + 1;
                parent[newRow][newCol] = currentRow * 20 + currentCol;
            }
        }
    }

    cout << "No path found!" << endl;
}
//Guess Mode
void Guess_Mode(Game& raceCarMap)
{
    char keyPressed;
    raceCarMap.PrintGuessMap();
    while (true) {
        if (raceCarMap.running == 0)
        {
            system("cls");
            break;
        }
        if (_kbhit()) { // Checks if a key has been pressed
            keyPressed = _getch(); // Retrieves the pressed key

            // Call different functions based on the pressed key
            switch (keyPressed) {
            case 'w':
            case 'W':
            case 72:
                system("cls");
                raceCarMap.MoveUp();
                raceCarMap.PrintGuessMap();
                break;
            case 's':
            case 'S':
            case 80:
                system("cls");
                raceCarMap.MoveDown();
                raceCarMap.PrintGuessMap();
                break;
            case 'a':
            case 'A':
            case 75:
                system("cls");
                raceCarMap.MoveLeft('M');
                raceCarMap.PrintGuessMap();
                break;
            case 'd':
            case 'D':
            case 77:
                system("cls");
                raceCarMap.MoveRight();
                raceCarMap.PrintGuessMap();
                break;
            case 27: // 27 corresponds to the ESC key
                system("cls");
                cout << "Game Aborted,No Unsaved Progress.\nPress any key to return to the menu..." << endl;
                _getch(); // Wait for a key press
                system("cls");
                return;
            default:
                cout << "Invalid key pressed!" << endl;
                break;
            }
        }
    }
}




//Functions For File Handling

// Define a structure to hold score and name
struct ScoreEntry {
    int score;
    string name;
};
// Function to set the top 5 scores
void setScore(int score, const string& name) {
    fstream leaderboardFile("Leaderboards.txt", ios::in | ios::out | ios::app);

    if (!leaderboardFile) {
        std::cerr << "Error opening Leaderboards.txt" << std::endl;
        return;
    }

    // Read existing scores from the file
    vector<ScoreEntry> scores;
    ScoreEntry entry;
    while (leaderboardFile >> entry.score >> entry.name) {
        scores.push_back(entry);
    }

    // Add the new score and name to the vector
    scores.push_back({ score, name });

    // Keep only the top 5 scores
    while (scores.size() > 5) {
        int minIndex = 0;
        for (int i = 1; i < scores.size(); ++i) {
            if (scores[i].score < scores[minIndex].score) {
                minIndex = i;
            }
        }
        scores.erase(scores.begin() + minIndex);
    }

    // Write the scores back to the file
    leaderboardFile.close();
    leaderboardFile.open("Leaderboards.txt", ios::out | ios::trunc);

    for (const auto& entry : scores) {
        leaderboardFile << entry.score << " " << entry.name << "\n";
    }
}

// Function to sort scores in descending order
void sortScores(vector<ScoreEntry>& scores) {
    for (size_t i = 0; i < scores.size() - 1; ++i) {
        for (size_t j = 0; j < scores.size() - i - 1; ++j) {
            if (scores[j].score < scores[j + 1].score) {
                // Swap if the current score is less than the next score
                swap(scores[j], scores[j + 1]);
            }
        }
    }
}

// Function to get and print the top 5 scores in descending order 
void getScore() {
    ifstream leaderboardFile("Leaderboards.txt");

    if (!leaderboardFile) {
        std::cerr << "Error opening Leaderboards.txt" << std::endl;
        return;
    }

    vector<ScoreEntry> scores;
    ScoreEntry entry;

    // Read all scores from the file
    while (leaderboardFile >> entry.score >> entry.name) {
        scores.push_back(entry);
    }

    leaderboardFile.close();

    // Sort scores in descending order using the implemented sort function
    sortScores(scores);

    cout << "Leaderboards:\n\n\n";

    // Print the top 5 scores
    int rank = 1;
    for (const auto& score : scores) {
        if (rank <= 5) {
            cout << rank << ". " << score.name << ": " << score.score << "\n";
            ++rank;
        }
        else {
            break; // Stop after printing the top 5 scores
        }
    }
}




//General Helper Functions

//Verifies negatives and strings
void Verify(int& value) {
    string in;
    while (true) {
        cin >> in;

        stringstream SS(in);
        if (SS >> value && SS.eof() && value >= 0) {
            break;
        }
        else {
            cout << "Please try again. Enter a positive number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
//Pause System for a N number of seconds
void pauseForSeconds(int seconds) {
    this_thread::sleep_for(chrono::seconds(seconds));
}




//Printing Functions


//Function to print colored string
void printColorText(const char* text, const char* colorCode) {
    cout << colorCode << text << reset;
}

// Function to print a letter with specified text and background color
void printLetter(const char* letter, const char* textColor, const char* bgColor) {
    cout << bgColor << textColor << bold << letter << reset << bg_reset << endl;
}

// Functions to print individual letters with specified text and background color
void printS(const char* bgColor, const char* color) {
    printLetter(" SSSS ", color, bgColor);
    printLetter("S     ", color, bgColor);
    printLetter(" SSSS ", color, bgColor);
    printLetter("     S", color, bgColor);
    printLetter(" SSSS ", color, bgColor);
    cout << endl;

}
void printP(const char* bgColor, const char* color) {
    printLetter("PPPP  ", color, bgColor);
    printLetter("P   P ", color, bgColor);
    printLetter("PPPP  ", color, bgColor);
    printLetter("P     ", color, bgColor);
    printLetter("P     ", color, bgColor);
    cout << endl;

}
void printE(const char* bgColor, const char* color) {
    printLetter("EEEEE ", color, bgColor);
    printLetter("E     ", color, bgColor);
    printLetter("EEEEE ", color, bgColor);
    printLetter("E     ", color, bgColor);
    printLetter("EEEEE ", color, bgColor);
    cout << endl;

}
void printD(const char* bgColor, const char* color) {
    printLetter("DDDD  ", color, bgColor);
    printLetter("D   D ", color, bgColor);
    printLetter("D   D ", color, bgColor);
    printLetter("D   D ", color, bgColor);
    printLetter("DDDD  ", color, bgColor);
    cout << endl;

}
void printO(const char* bgColor, const char* color) {
    printLetter(" OOO  ", color, bgColor);
    printLetter("O   O ", color, bgColor);
    printLetter("O   O ", color, bgColor);
    printLetter("O   O ", color, bgColor);
    printLetter(" OOO  ", color, bgColor);
    cout << endl;

}
void printY(const char* bgColor, const char* color) {
    printLetter(" Y   Y ", color, bgColor);
    printLetter("  Y Y  ", color, bgColor);
    printLetter("   Y   ", color, bgColor);
    printLetter("   Y   ", color, bgColor);
    printLetter("   Y   ", color, bgColor);

    cout << endl;

}

//Function to Print Game Name
void PrintSpeedOdyssey() {
    printS(bg_black, bright_green);
    pauseForSeconds(1);
    printP(bg_black, bright_green);
    pauseForSeconds(1);
    printE(bg_black, bright_green);
    pauseForSeconds(1);
    printE(bg_black, bright_green);
    pauseForSeconds(1);
    printD(bg_black, bright_green);
    pauseForSeconds(1);
    for (size_t i = 0; i < 5; i++) {
        cout << endl;
    }
    printO(bg_black, blue);
    pauseForSeconds(1);
    printD(bg_black, blue);
    pauseForSeconds(1);
    printY(bg_black, blue);
    pauseForSeconds(1);
    printS(bg_black, blue);
    pauseForSeconds(1);
    printS(bg_black, blue);
    pauseForSeconds(1);
    printE(bg_black, blue);
    pauseForSeconds(1);
    printY(bg_black, blue);
    pauseForSeconds(1);

    // Clear the console (for demonstration purposes)
    system("cls");
}

